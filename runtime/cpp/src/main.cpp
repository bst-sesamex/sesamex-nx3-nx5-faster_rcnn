#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include "bsnn_model_load.h"
#include "faster_rcnn_post.h"

namespace {

class MonotonicTimer {
public:
    MonotonicTimer() { reset(); }
    void reset() { start_ = std::chrono::steady_clock::now(); }
    double elapsed_ms() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(now - start_).count();
    }
private:
    std::chrono::steady_clock::time_point start_;
};

struct Stats {
    double mean = 0.0;
    double median = 0.0;
    double min_v = 0.0;
    double max_v = 0.0;
};

Stats compute_stats(std::vector<double> v) {
    Stats s;
    if (v.empty()) return s;
    std::sort(v.begin(), v.end());
    s.min_v = v.front();
    s.max_v = v.back();
    s.mean = std::accumulate(v.begin(), v.end(), 0.0) / static_cast<double>(v.size());
    size_t mid = v.size() / 2;
    s.median = (v.size() % 2 == 1) ? v[mid] : 0.5 * (v[mid - 1] + v[mid]);
    return s;
}

void print_usage(const char* prog) {
    std::cerr << "Usage: " << prog << " --m1 <stage1_dir_or_meta> --m2 <stage2_dir_or_meta> -i <image>\n"
              << "Options:\n"
              << "  --m1 <path>         Stage 1 BSNN model dir or .meta file\n"
              << "  --m2 <path>         Stage 2 BSNN model dir or .meta file\n"
              << "  -i, --input <img >  Input BGR image path\n"
              << "  -o, --output <img>  Output visualization image path\n"
              << "  --eval-dir <dir>    Batch-evaluate all .jpg images in dir (COCO format)\n"
              << "  --dump-json <path>  Write COCO detection JSON for --eval-dir\n"
              << "  -k, --topk <int>    Max RPN proposals for Stage 2 (default: 100)\n"
              << "  -s, --score <flt>   Score threshold for postprocess (default: 0.05)\n"
              << "  --vis-thresh <flt>  Visualization score threshold (default: 0.50)\n"
              << "  -w, --warmup <int>  Warmup iterations (default: 5)\n"
              << "  -n, --runs <int>    Timed iterations (default: 20)\n"
              << "  -q, --quiet         Suppress per-tensor logs\n"
              << "  -v, --verbose       Print per-iteration timings\n";
}

}  // namespace

int main(int argc, char** argv) {
    std::string m1_path;
    std::string m2_path;
    std::string in_image_path;
    std::string out_image_path;
    std::string eval_dir_path;
    std::string dump_json_path;
    int topk_props = 100;
    float score_thresh = 0.05f;
    float vis_thresh = 0.50f;
    int warmup_runs = 5;
    int num_runs = 20;
    bool quiet = false;
    bool verbose = false;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto need = [&](const std::string& flag) -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "Missing value for " << flag << std::endl;
                std::exit(1);
            }
            return argv[++i];
        };
        if (a == "--m1") m1_path = need(a);
        else if (a == "--m2") m2_path = need(a);
        else if (a == "-i" || a == "--input") in_image_path = need(a);
        else if (a == "-o" || a == "--output") out_image_path = need(a);
        else if (a == "--eval-dir") eval_dir_path = need(a);
        else if (a == "--dump-json") dump_json_path = need(a);
        else if (a == "-k" || a == "--topk") topk_props = std::atoi(need(a).c_str());
        else if (a == "-s" || a == "--score") score_thresh = std::atof(need(a).c_str());
        else if (a == "--vis-thresh") vis_thresh = std::atof(need(a).c_str());
        else if (a == "-w" || a == "--warmup") warmup_runs = std::atoi(need(a).c_str());
        else if (a == "-n" || a == "--runs") num_runs = std::atoi(need(a).c_str());
        else if (a == "-q" || a == "--quiet") quiet = true;
        else if (a == "-v" || a == "--verbose") verbose = true;
        else if (a == "-h" || a == "--help") {
            print_usage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown option: " << a << std::endl;
            print_usage(argv[0]);
            return 1;
        }
    }

    if (m1_path.empty() || m2_path.empty() || (in_image_path.empty() && eval_dir_path.empty())) {
        print_usage(argv[0]);
        return 1;
    }

    BsnnModel stage1(m1_path, quiet);
    if (!stage1.IsReady()) return 1;
    BsnnModel stage2(m2_path, quiet);
    if (!stage2.IsReady()) return 1;

    cv::Mat orig_img;
    if (!in_image_path.empty()) {
        orig_img = cv::imread(in_image_path);
        if (orig_img.empty()) {
            std::cerr << "Error: Failed to read image: " << in_image_path << std::endl;
            return 1;
        }
    }

    // Auto-detect Faster R-CNN architecture family from Stage 1 outputs
    FasterRCNNFamily family = FasterRCNNFamily::FPN;
    std::vector<const bsnn_tensor_attr*> feat_attrs, logits_attrs, deltas_attrs;
    std::vector<const void*> feat_ptrs, logits_ptrs, deltas_ptrs;

    auto bind_s1 = [&](const std::string& name,
                       std::vector<const bsnn_tensor_attr*>& va,
                       std::vector<const void*>& vp) -> bool {
        int idx = stage1.FindOutputByName(name);
        if (idx < 0) {
            std::cerr << "Error: Stage 1 missing output tensor: " << name << std::endl;
            return false;
        }
        va.push_back(&stage1.OutputAttrs()[idx]);
        vp.push_back(stage1.OutputData(idx));
        return true;
    };

    if (stage1.OutputAttrs().size() >= 14) {
        family = FasterRCNNFamily::FPN;
        for (const char* n : {"p2", "p3", "p4", "p5"}) {
            if (!bind_s1(n, feat_attrs, feat_ptrs)) return 1;
        }
        for (const char* n : {"rpn_logits_p2", "rpn_logits_p3", "rpn_logits_p4",
                              "rpn_logits_p5", "rpn_logits_p6"}) {
            if (!bind_s1(n, logits_attrs, logits_ptrs)) return 1;
        }
        for (const char* n : {"rpn_deltas_p2", "rpn_deltas_p3", "rpn_deltas_p4",
                              "rpn_deltas_p5", "rpn_deltas_p6"}) {
            if (!bind_s1(n, deltas_attrs, deltas_ptrs)) return 1;
        }
    } else if (stage1.FindOutputByName("res4") >= 0) {
        family = FasterRCNNFamily::C4;
        if (!bind_s1("res4", feat_attrs, feat_ptrs) ||
            !bind_s1("rpn_logits", logits_attrs, logits_ptrs) ||
            !bind_s1("rpn_deltas", deltas_attrs, deltas_ptrs)) {
            return 1;
        }
    } else if (stage1.FindOutputByName("res5") >= 0) {
        family = FasterRCNNFamily::DC5;
        if (!bind_s1("res5", feat_attrs, feat_ptrs) ||
            !bind_s1("rpn_logits", logits_attrs, logits_ptrs) ||
            !bind_s1("rpn_deltas", deltas_attrs, deltas_ptrs)) {
            return 1;
        }
    } else {
        std::cerr << "Error: Cannot identify Faster R-CNN family from Stage 1 outputs." << std::endl;
        return 1;
    }

    int cls_idx = stage2.FindOutputByName("cls_score");
    int box_idx = stage2.FindOutputByName("bbox_pred");
    if (cls_idx < 0 || box_idx < 0) {
        std::cerr << "Error: Stage 2 missing cls_score or bbox_pred outputs." << std::endl;
        return 1;
    }
    const bsnn_tensor_attr& s1_in_attr = stage1.InputAttrs()[0];
    const bsnn_tensor_attr& s2_in_attr = stage2.InputAttrs()[0];
    const bsnn_tensor_attr& cls_attr = stage2.OutputAttrs()[cls_idx];
    const bsnn_tensor_attr& box_attr = stage2.OutputAttrs()[box_idx];

    const int model_w = static_cast<int>(s1_in_attr.dims[0]);
    const int model_h = static_cast<int>(s1_in_attr.dims[1]);
    const int roi_grid = (family == FasterRCNNFamily::FPN)
                             ? static_cast<int>(s2_in_attr.dims[1])
                             : 1;
    if (family == FasterRCNNFamily::FPN) {
        topk_props = std::min(topk_props, roi_grid * roi_grid);
    }

    struct RunTiming {
        double prep_ms = 0.0;
        double s1_npu_ms = 0.0;
        double bridge_ms = 0.0;
        double s2_npu_ms = 0.0;
        double post_ms = 0.0;
        double npu_total_ms = 0.0;
        double e2e_ms = 0.0;
        int num_props = 0;
    };

    auto execute_on_img = [&](const cv::Mat& cur_img, RunTiming& rt, std::vector<Detection>& dets) -> bool {
        MonotonicTimer t;
        cv::Mat canvas_bgr;
        LetterboxInfo lb;

        // 1. Preprocess + WHD BGR pack
        t.reset();
        preprocess_letterbox_bgr(cur_img, canvas_bgr, model_w, model_h, lb);
        if (!pack_bgr_whd_to_bsnn(canvas_bgr, s1_in_attr, stage1.InputData(0))) {
            return false;
        }
        rt.prep_ms = t.elapsed_ms();

        // 2. Stage 1 NPU
        t.reset();
        if (!stage1.RunPrepared()) return false;
        rt.s1_npu_ms = t.elapsed_ms();

        // 3. RPN decode + NMS + ROIAlignV2 + Stage 2 NPU
        t.reset();
        std::vector<Box> proposals;
        decode_rpn_proposals(family, logits_attrs, logits_ptrs, deltas_attrs, deltas_ptrs,
                             lb.valid_w, lb.valid_h, topk_props, proposals);
        rt.num_props = static_cast<int>(proposals.size());

        std::vector<float> cls_logits;
        std::vector<float> bbox_deltas;

        if (family == FasterRCNNFamily::FPN) {
            std::vector<const bsnn_tensor_attr*> s2_attrs;
            std::vector<void*> s2_bufs;
            const size_t n_in = stage2.InputAttrs().size();
            s2_attrs.reserve(n_in);
            s2_bufs.reserve(n_in);
            for (size_t k = 0; k < n_in; ++k) {
                s2_attrs.push_back(&stage2.InputAttrs()[k]);
                s2_bufs.push_back(stage2.InputData(static_cast<int>(k)));
            }
            roi_align_pack_fpn_dwh_chunks(feat_attrs, feat_ptrs, proposals, roi_grid,
                                          s2_attrs, s2_bufs);
            rt.bridge_ms = t.elapsed_ms();

            t.reset();
            if (!stage2.RunPrepared()) return false;
            rt.s2_npu_ms = t.elapsed_ms();

            t.reset();
            extract_stage2_grid_outputs(cls_attr, stage2.OutputData(cls_idx),
                                        box_attr, stage2.OutputData(box_idx),
                                        rt.num_props, roi_grid, cls_logits, bbox_deltas);
        } else {
            // C4 (14x14) and DC5 (7x7): run Stage 2 per valid proposal
            const int pool_size = (family == FasterRCNNFamily::C4) ? 14 : 7;
            rt.bridge_ms = t.elapsed_ms();
            rt.s2_npu_ms = 0.0;
            cls_logits.resize(static_cast<size_t>(rt.num_props) * 81);
            bbox_deltas.resize(static_cast<size_t>(rt.num_props) * 320);

            for (int i = 0; i < rt.num_props; ++i) {
                t.reset();
                roi_align_single_dwh(*feat_attrs[0], feat_ptrs[0], proposals[i], pool_size,
                                     s2_in_attr, stage2.InputData(0));
                rt.bridge_ms += t.elapsed_ms();

                t.reset();
                if (!stage2.RunPrepared()) return false;
                rt.s2_npu_ms += t.elapsed_ms();

                t.reset();
                extract_stage2_single_output(cls_attr, stage2.OutputData(cls_idx),
                                             box_attr, stage2.OutputData(box_idx),
                                             i, cls_logits, bbox_deltas);
                rt.post_ms += t.elapsed_ms();
            }
            t.reset();
        }

        // 4. Fast R-CNN Softmax + bbox decode + per-class NMS
        fast_rcnn_postprocess(cls_logits, bbox_deltas, proposals, lb,
                              score_thresh, 0.5f, 100, dets);
        rt.post_ms += t.elapsed_ms();

        rt.npu_total_ms = rt.s1_npu_ms + rt.s2_npu_ms;
        rt.e2e_ms = rt.prep_ms + rt.s1_npu_ms + rt.bridge_ms + rt.s2_npu_ms + rt.post_ms;
        return true;
    };

    // Batch COCO evaluation mode (--eval-dir)
    if (!eval_dir_path.empty()) {
        DIR* dir = opendir(eval_dir_path.c_str());
        if (!dir) {
            std::cerr << "Error: Cannot open eval-dir: " << eval_dir_path << std::endl;
            return 1;
        }
        std::vector<std::string> files;
        while (dirent* ent = readdir(dir)) {
            std::string fn(ent->d_name);
            if (fn.size() > 4 && fn.substr(fn.size() - 4) == ".jpg") {
                files.push_back(fn);
            }
        }
        closedir(dir);
        std::sort(files.begin(), files.end());

        std::ofstream ofs;
        if (!dump_json_path.empty()) {
            ofs.open(dump_json_path);
            if (!ofs) {
                std::cerr << "Error: Cannot open dump-json: " << dump_json_path << std::endl;
                return 1;
            }
            ofs << "[\n";
        }
        bool first_det = true;
        int total_dets = 0;
        MonotonicTimer total_t;
        for (size_t idx = 0; idx < files.size(); ++idx) {
            const std::string& fn = files[idx];
            cv::Mat img = cv::imread(eval_dir_path + "/" + fn);
            if (img.empty()) continue;
            int img_id = std::atoi(fn.substr(0, fn.size() - 4).c_str());
            RunTiming rt;
            std::vector<Detection> dets;
            if (!execute_on_img(img, rt, dets)) {
                std::cerr << "Error: Inference failed on " << fn << std::endl;
                return 1;
            }
            for (const auto& d : dets) {
                if (ofs.is_open()) {
                    if (!first_det) ofs << ",\n";
                    first_det = false;
                    char buf[256];
                    std::snprintf(buf, sizeof(buf),
                                  "{\"image_id\":%d,\"category_id\":%d,\"bbox\":[%.2f,%.2f,%.2f,%.2f],\"score\":%.5f}",
                                  img_id, kCoco80To91[d.class_id],
                                  d.x1, d.y1, std::max(0.0f, d.x2 - d.x1), std::max(0.0f, d.y2 - d.y1),
                                  d.score);
                    ofs << buf;
                }
                ++total_dets;
            }
        }
        if (ofs.is_open()) {
            ofs << "\n]\n";
            ofs.close();
        }
        std::printf("EVAL_SUMMARY images=%zu dets=%d elapsed_s=%.2f\nSUCCESS\n",
                    files.size(), total_dets, total_t.elapsed_ms() / 1000.0);
        return 0;
    }

    auto execute_once = [&](RunTiming& rt, std::vector<Detection>& dets) -> bool {
        return execute_on_img(orig_img, rt, dets);
    };

    std::vector<Detection> last_dets;
    for (int w = 0; w < warmup_runs; ++w) {
        RunTiming dummy;
        if (!execute_once(dummy, last_dets)) {
            std::cerr << "Error: Warmup run " << (w + 1) << " failed." << std::endl;
            return 1;
        }
    }

    std::vector<double> v_prep, v_s1, v_br, v_s2, v_post, v_npu, v_e2e;
    int last_props = 0;
    for (int r = 0; r < num_runs; ++r) {
        RunTiming rt;
        if (!execute_once(rt, last_dets)) {
            std::cerr << "Error: Timed run " << (r + 1) << " failed." << std::endl;
            return 1;
        }
        v_prep.push_back(rt.prep_ms);
        v_s1.push_back(rt.s1_npu_ms);
        v_br.push_back(rt.bridge_ms);
        v_s2.push_back(rt.s2_npu_ms);
        v_post.push_back(rt.post_ms);
        v_npu.push_back(rt.npu_total_ms);
        v_e2e.push_back(rt.e2e_ms);
        last_props = rt.num_props;
        if (verbose) {
            std::printf("[Run %d/%d] prep=%.2f s1=%.2f bridge=%.2f s2=%.2f post=%.2f | npu=%.2f e2e=%.2f ms (props=%d)\n",
                        r + 1, num_runs, rt.prep_ms, rt.s1_npu_ms, rt.bridge_ms,
                        rt.s2_npu_ms, rt.post_ms, rt.npu_total_ms, rt.e2e_ms, rt.num_props);
        }
    }

    int vis_count = 0;
    for (const auto& d : last_dets) {
        if (d.score >= vis_thresh) ++vis_count;
    }

    if (!quiet) {
        std::cout << "-> Detections (score >= " << vis_thresh << "): " << vis_count
                  << " (total >= " << score_thresh << ": " << last_dets.size() << ")" << std::endl;
        int shown = 0;
        for (const auto& d : last_dets) {
            if (d.score < vis_thresh || shown >= 15) break;
            std::printf("   [%d] %-14s %.3f [%.1f, %.1f, %.1f, %.1f]\n",
                        shown, kCocoClasses[d.class_id], d.score, d.x1, d.y1, d.x2, d.y2);
            ++shown;
        }
    }

    if (!out_image_path.empty()) {
        cv::Mat vis = orig_img.clone();
        draw_detections(vis, last_dets, vis_thresh);
        cv::imwrite(out_image_path, vis);
        if (!quiet) std::cout << "-> Saved visualization to: " << out_image_path << std::endl;
    }

    Stats st_prep = compute_stats(v_prep);
    Stats st_s1 = compute_stats(v_s1);
    Stats st_br = compute_stats(v_br);
    Stats st_s2 = compute_stats(v_s2);
    Stats st_post = compute_stats(v_post);
    Stats st_npu = compute_stats(v_npu);
    Stats st_e2e = compute_stats(v_e2e);

    std::printf("BENCH_SUMMARY warmup=%d runs=%d props=%d dets_050=%d "
                "prep_ms=%.3f s1_med_ms=%.3f bridge_ms=%.3f s2_med_ms=%.3f post_ms=%.3f "
                "npu_mean_ms=%.3f npu_med_ms=%.3f npu_fps_med=%.2f "
                "e2e_mean_ms=%.3f e2e_med_ms=%.3f e2e_fps_med=%.2f\n",
                warmup_runs, num_runs, last_props, vis_count,
                st_prep.median, st_s1.median, st_br.median, st_s2.median, st_post.median,
                st_npu.mean, st_npu.median, st_npu.median > 0.0 ? 1000.0 / st_npu.median : 0.0,
                st_e2e.mean, st_e2e.median, st_e2e.median > 0.0 ? 1000.0 / st_e2e.median : 0.0);
    std::printf("SUCCESS\n");
    return 0;
}
