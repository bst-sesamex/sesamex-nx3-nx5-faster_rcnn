#ifndef FASTER_RCNN_POST_H_
#define FASTER_RCNN_POST_H_

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "bsnn.h"

enum class FasterRCNNFamily {
    FPN,
    C4,
    DC5,
};

struct Box {
    float x1 = 0.0f;
    float y1 = 0.0f;
    float x2 = 0.0f;
    float y2 = 0.0f;
    float score = 0.0f;
};

struct Detection {
    float x1 = 0.0f;
    float y1 = 0.0f;
    float x2 = 0.0f;
    float y2 = 0.0f;
    float score = 0.0f;
    int class_id = 0;
};

struct LetterboxInfo {
    float scale = 1.0f;
    int valid_w = 0;
    int valid_h = 0;
};

extern const char* const kCocoClasses[80];
extern const int kCoco80To91[80];

// Aspect-ratio-preserving resize (max side = target_size), top-left pad with BGR (104,116,124)
void preprocess_letterbox_bgr(const cv::Mat& src_bgr, cv::Mat& dst_bgr,
                              int target_w, int target_h, LetterboxInfo& info);

// Pack 640x640 uint8 BGR HWC cv::Mat into WHD planar BGR BSNN input buffer
bool pack_bgr_whd_to_bsnn(const cv::Mat& bgr_img, const bsnn_tensor_attr& in_attr, void* dst_buf);

// Decode RPN logits & deltas from Stage 1 BSNN outputs -> top post_nms_topk proposals
void decode_rpn_proposals(FasterRCNNFamily family,
                          const std::vector<const bsnn_tensor_attr*>& logits_attrs,
                          const std::vector<const void*>& logits_ptrs,
                          const std::vector<const bsnn_tensor_attr*>& deltas_attrs,
                          const std::vector<const void*>& deltas_ptrs,
                          int valid_w, int valid_h,
                          int post_nms_topk,
                          std::vector<Box>& proposals);

// Fused DWH-to-DWH ROIAlignV2 + quantization directly into Stage 2 BSNN input buffer(s).
// Supports single-input (1, 12544, G, G) on C1200 and multi-chunk inputs (e.g., 4 x (1, 3136, G, G)) on A1000.
void roi_align_pack_fpn_dwh_chunks(const std::vector<const bsnn_tensor_attr*>& feat_attrs,
                                   const std::vector<const void*>& feat_ptrs,
                                   const std::vector<Box>& proposals,
                                   int roi_grid,
                                   const std::vector<const bsnn_tensor_attr*>& s2_in_attrs,
                                   const std::vector<void*>& s2_in_bufs);

void roi_align_pack_fpn_dwh(const std::vector<const bsnn_tensor_attr*>& feat_attrs,
                            const std::vector<const void*>& feat_ptrs,
                            const std::vector<Box>& proposals,
                            int roi_grid,
                            const bsnn_tensor_attr& s2_in_attr,
                            void* s2_in_buf);

// For C4 (pool_size=14) and DC5 (pool_size=7): fills single proposal into Stage 2 BSNN input buffer
void roi_align_single_dwh(const bsnn_tensor_attr& feat_attr,
                          const void* feat_ptr,
                          const Box& proposal,
                          int pool_size,
                          const bsnn_tensor_attr& s2_in_attr,
                          void* s2_in_buf);

// Extract (N, 81) cls_logits and (N, 320) bbox_deltas from FPN grid Stage 2 outputs
void extract_stage2_grid_outputs(const bsnn_tensor_attr& cls_attr, const void* cls_ptr,
                                 const bsnn_tensor_attr& box_attr, const void* box_ptr,
                                 int num_props, int roi_grid,
                                 std::vector<float>& cls_logits,
                                 std::vector<float>& bbox_deltas);

// Extract single RoI (81) and (320) from C4/DC5 Stage 2 outputs into row roi_idx
void extract_stage2_single_output(const bsnn_tensor_attr& cls_attr, const void* cls_ptr,
                                  const bsnn_tensor_attr& box_attr, const void* box_ptr,
                                  int roi_idx,
                                  std::vector<float>& cls_logits,
                                  std::vector<float>& bbox_deltas);

// Fast R-CNN Softmax + class-specific box decode + per-class NMS
void fast_rcnn_postprocess(const std::vector<float>& cls_logits,
                           const std::vector<float>& bbox_deltas,
                           const std::vector<Box>& proposals,
                           const LetterboxInfo& lb,
                           float score_thresh,
                           float nms_thresh,
                           int topk_per_image,
                           std::vector<Detection>& detections);

// Draw detection boxes on BGR image (only boxes with score >= vis_thresh)
void draw_detections(cv::Mat& img_bgr, const std::vector<Detection>& dets, float vis_thresh);

#endif  // FASTER_RCNN_POST_H_
