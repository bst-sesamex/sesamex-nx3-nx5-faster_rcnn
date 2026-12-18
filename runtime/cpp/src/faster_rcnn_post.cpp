#include "faster_rcnn_post.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <numeric>
#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#endif

const char* const kCocoClasses[80] = {
    "person", "bicycle", "car", "motorcycle", "airplane", "bus", "train", "truck", "boat",
    "traffic light", "fire hydrant", "stop sign", "parking meter", "bench", "bird", "cat",
    "dog", "horse", "sheep", "cow", "elephant", "bear", "zebra", "giraffe", "backpack",
    "umbrella", "handbag", "tie", "suitcase", "frisbee", "skis", "snowboard", "sports ball",
    "kite", "baseball bat", "baseball glove", "skateboard", "surfboard", "tennis racket",
    "bottle", "wine glass", "cup", "fork", "knife", "spoon", "bowl", "banana", "apple",
    "sandwich", "orange", "broccoli", "carrot", "hot dog", "pizza", "donut", "cake", "chair",
    "couch", "potted plant", "bed", "dining table", "toilet", "tv", "laptop", "mouse",
    "remote", "keyboard", "cell phone", "microwave", "oven", "toaster", "sink",
    "refrigerator", "book", "clock", "vase", "scissors", "teddy bear", "hair drier",
    "toothbrush",
};

const int kCoco80To91[80] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 18, 19, 20, 21,
    22, 23, 24, 25, 27, 28, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44,
    46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65,
    67, 70, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 84, 85, 86, 87, 88, 89, 90,
};

namespace {

constexpr float kScaleClamp = 4.135166556742356f;  // log(1000.0 / 16.0)

inline float get_scale(const bsnn_tensor_attr& attr, int ch) {
    if (attr.quant == nullptr || attr.quant->channel_count <= 0) {
        return 1.0f;
    }
    int idx = (ch >= 0 && ch < attr.quant->channel_count) ? ch : 0;
    return attr.quant->quant_infos[idx].scale;
}

inline bool is_per_tensor_scale(const bsnn_tensor_attr& attr) {
    return (attr.quant == nullptr || attr.quant->channel_count <= 1);
}

inline float read_raw_elem(const void* base, bsnn_tensor_dtype dtype, size_t idx) {
    switch (dtype) {
        case BSNN_TENSOR_INT8:
            return static_cast<float>(static_cast<const int8_t*>(base)[idx]);
        case BSNN_TENSOR_INT16:
            return static_cast<float>(static_cast<const int16_t*>(base)[idx]);
        case BSNN_TENSOR_UINT8:
            return static_cast<float>(static_cast<const uint8_t*>(base)[idx]);
        case BSNN_TENSOR_UINT16:
            return static_cast<float>(static_cast<const uint16_t*>(base)[idx]);
        case BSNN_TENSOR_FP32:
            return static_cast<const float*>(base)[idx];
        default:
            return static_cast<float>(static_cast<const int8_t*>(base)[idx]);
    }
}

inline int8_t clamp_i8(float v) {
    int q = static_cast<int>(std::floor(v + 0.5f));
    if (q < -128) return -128;
    if (q > 127) return 127;
    return static_cast<int8_t>(q);
}

inline uint8_t clamp_u8(float v) {
    int q = static_cast<int>(std::floor(v + 0.5f));
    if (q < 0) return 0;
    if (q > 255) return 255;
    return static_cast<uint8_t>(q);
}

inline int16_t clamp_i16(float v) {
    int q = static_cast<int>(std::floor(v + 0.5f));
    if (q < -32768) return -32768;
    if (q > 32767) return 32767;
    return static_cast<int16_t>(q);
}

inline uint16_t clamp_u16(float v) {
    int q = static_cast<int>(std::floor(v + 0.5f));
    if (q < 0) return 0;
    if (q > 65535) return 65535;
    return static_cast<uint16_t>(q);
}

inline float box_iou(const Box& a, const Box& b) {
    float xx1 = std::max(a.x1, b.x1);
    float yy1 = std::max(a.y1, b.y1);
    float xx2 = std::min(a.x2, b.x2);
    float yy2 = std::min(a.y2, b.y2);
    float iw = std::max(0.0f, xx2 - xx1);
    float ih = std::max(0.0f, yy2 - yy1);
    float inter = iw * ih;
    if (inter <= 0.0f) return 0.0f;
    float area_a = std::max(0.0f, a.x2 - a.x1) * std::max(0.0f, a.y2 - a.y1);
    float area_b = std::max(0.0f, b.x2 - b.x1) * std::max(0.0f, b.y2 - b.y1);
    return inter / std::max(area_a + area_b - inter, 1e-12f);
}

void nms_boxes_sorted(const std::vector<Box>& in_boxes, float iou_thresh,
                      std::vector<Box>& out_boxes, int max_keep = -1) {
    std::vector<uint8_t> suppressed(in_boxes.size(), 0);
    for (size_t i = 0; i < in_boxes.size(); ++i) {
        if (suppressed[i]) continue;
        out_boxes.push_back(in_boxes[i]);
        if (max_keep > 0 && static_cast<int>(out_boxes.size()) >= max_keep) break;
        for (size_t j = i + 1; j < in_boxes.size(); ++j) {
            if (!suppressed[j] && box_iou(in_boxes[i], in_boxes[j]) > iou_thresh) {
                suppressed[j] = 1;
            }
        }
    }
}

void generate_cell_anchors(const std::vector<float>& sizes,
                           std::vector<std::array<float, 4>>& anchors) {
    const float ars[3] = {0.5f, 1.0f, 2.0f};
    anchors.clear();
    for (float s : sizes) {
        float area = s * s;
        for (float ar : ars) {
            float w = std::sqrt(area / ar);
            float h = ar * w;
            anchors.push_back({-0.5f * w, -0.5f * h, 0.5f * w, 0.5f * h});
        }
    }
}

inline Box apply_delta_one(float ax1, float ay1, float ax2, float ay2,
                           float dx, float dy, float dw, float dh,
                           float wx, float wy, float ww, float wh) {
    float bw = ax2 - ax1;
    float bh = ay2 - ay1;
    float cx = ax1 + 0.5f * bw;
    float cy = ay1 + 0.5f * bh;

    float ddx = dx / wx;
    float ddy = dy / wy;
    float ddw = std::min(dw / ww, kScaleClamp);
    float ddh = std::min(dh / wh, kScaleClamp);

    float pcx = ddx * bw + cx;
    float pcy = ddy * bh + cy;
    float pw = std::exp(ddw) * bw;
    float ph = std::exp(ddh) * bh;

    Box b;
    b.x1 = pcx - 0.5f * pw;
    b.y1 = pcy - 0.5f * ph;
    b.x2 = pcx + 0.5f * pw;
    b.y2 = pcy + 0.5f * ph;
    return b;
}

inline float read_raw_elem(const void* base, bsnn_tensor_dtype dtype, size_t idx);
#if defined(__ARM_NEON) || defined(__aarch64__)
inline void neon_accum_bilinear_i8(const int8_t* p1, const int8_t* p2, const int8_t* p3, const int8_t* p4,
                                   float w1, float w2, float w3, float w4, float* acc, int C) {
    const float32x4_t vw1 = vdupq_n_f32(w1), vw2 = vdupq_n_f32(w2);
    const float32x4_t vw3 = vdupq_n_f32(w3), vw4 = vdupq_n_f32(w4);
    int c = 0;
    for (; c + 16 <= C; c += 16) {
        int8x16_t b1 = vld1q_s8(p1 + c), b2 = vld1q_s8(p2 + c);
        int8x16_t b3 = vld1q_s8(p3 + c), b4 = vld1q_s8(p4 + c);
        int16x8_t q1l = vmovl_s8(vget_low_s8(b1)),  q1h = vmovl_high_s8(b1);
        int16x8_t q2l = vmovl_s8(vget_low_s8(b2)),  q2h = vmovl_high_s8(b2);
        int16x8_t q3l = vmovl_s8(vget_low_s8(b3)),  q3h = vmovl_high_s8(b3);
        int16x8_t q4l = vmovl_s8(vget_low_s8(b4)),  q4h = vmovl_high_s8(b4);
        float32x4_t a0 = vfmaq_f32(vld1q_f32(acc + c + 0), vcvtq_f32_s32(vmovl_s16(vget_low_s16(q1l))), vw1);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q2l))), vw2);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q3l))), vw3);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q4l))), vw4);
        vst1q_f32(acc + c + 0, a0);
        float32x4_t a1 = vfmaq_f32(vld1q_f32(acc + c + 4), vcvtq_f32_s32(vmovl_high_s16(q1l)), vw1);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_high_s16(q2l)), vw2);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_high_s16(q3l)), vw3);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_high_s16(q4l)), vw4);
        vst1q_f32(acc + c + 4, a1);
        float32x4_t a2 = vfmaq_f32(vld1q_f32(acc + c + 8), vcvtq_f32_s32(vmovl_s16(vget_low_s16(q1h))), vw1);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q2h))), vw2);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q3h))), vw3);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(q4h))), vw4);
        vst1q_f32(acc + c + 8, a2);
        float32x4_t a3 = vfmaq_f32(vld1q_f32(acc + c + 12), vcvtq_f32_s32(vmovl_high_s16(q1h)), vw1);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_high_s16(q2h)), vw2);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_high_s16(q3h)), vw3);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_high_s16(q4h)), vw4);
        vst1q_f32(acc + c + 12, a3);
    }
    for (; c < C; ++c) acc[c] += w1 * p1[c] + w2 * p2[c] + w3 * p3[c] + w4 * p4[c];
}

inline void neon_accum_bilinear_u8(const uint8_t* p1, const uint8_t* p2, const uint8_t* p3, const uint8_t* p4,
                                   float w1, float w2, float w3, float w4, float* acc, int C) {
    const float32x4_t vw1 = vdupq_n_f32(w1), vw2 = vdupq_n_f32(w2);
    const float32x4_t vw3 = vdupq_n_f32(w3), vw4 = vdupq_n_f32(w4);
    int c = 0;
    for (; c + 8 <= C; c += 8) {
        uint16x8_t q1 = vmovl_u8(vld1_u8(p1 + c)), q2 = vmovl_u8(vld1_u8(p2 + c));
        uint16x8_t q3 = vmovl_u8(vld1_u8(p3 + c)), q4 = vmovl_u8(vld1_u8(p4 + c));
        float32x4_t a0 = vld1q_f32(acc + c);
        a0 = vfmaq_f32(a0, vcvtq_f32_u32(vmovl_u16(vget_low_u16(q1))), vw1);
        a0 = vfmaq_f32(a0, vcvtq_f32_u32(vmovl_u16(vget_low_u16(q2))), vw2);
        a0 = vfmaq_f32(a0, vcvtq_f32_u32(vmovl_u16(vget_low_u16(q3))), vw3);
        a0 = vfmaq_f32(a0, vcvtq_f32_u32(vmovl_u16(vget_low_u16(q4))), vw4);
        vst1q_f32(acc + c, a0);
        float32x4_t a1 = vld1q_f32(acc + c + 4);
        a1 = vfmaq_f32(a1, vcvtq_f32_u32(vmovl_u16(vget_high_u16(q1))), vw1);
        a1 = vfmaq_f32(a1, vcvtq_f32_u32(vmovl_u16(vget_high_u16(q2))), vw2);
        a1 = vfmaq_f32(a1, vcvtq_f32_u32(vmovl_u16(vget_high_u16(q3))), vw3);
        a1 = vfmaq_f32(a1, vcvtq_f32_u32(vmovl_u16(vget_high_u16(q4))), vw4);
        vst1q_f32(acc + c + 4, a1);
    }
    for (; c < C; ++c) acc[c] += w1 * p1[c] + w2 * p2[c] + w3 * p3[c] + w4 * p4[c];
}

inline void neon_accum_bilinear_i16(const int16_t* p1, const int16_t* p2, const int16_t* p3, const int16_t* p4,
                                    float w1, float w2, float w3, float w4, float* acc, int C) {
    const float32x4_t vw1 = vdupq_n_f32(w1), vw2 = vdupq_n_f32(w2);
    const float32x4_t vw3 = vdupq_n_f32(w3), vw4 = vdupq_n_f32(w4);
    int c = 0;
    for (; c + 4 <= C; c += 4) {
        float32x4_t a = vld1q_f32(acc + c);
        a = vfmaq_f32(a, vcvtq_f32_s32(vmovl_s16(vld1_s16(p1 + c))), vw1);
        a = vfmaq_f32(a, vcvtq_f32_s32(vmovl_s16(vld1_s16(p2 + c))), vw2);
        a = vfmaq_f32(a, vcvtq_f32_s32(vmovl_s16(vld1_s16(p3 + c))), vw3);
        a = vfmaq_f32(a, vcvtq_f32_s32(vmovl_s16(vld1_s16(p4 + c))), vw4);
        vst1q_f32(acc + c, a);
    }
    for (; c < C; ++c) acc[c] += w1 * p1[c] + w2 * p2[c] + w3 * p3[c] + w4 * p4[c];
}
#endif

inline void accum_bilinear_dwh(const void* src_ptr, bsnn_tensor_dtype dtype,
                               size_t o1, size_t o2, size_t o3, size_t o4,
                               float w1, float w2, float w3, float w4,
                               float* acc, int C) {
    if (dtype == BSNN_TENSOR_INT8) {
        const int8_t* p = static_cast<const int8_t*>(src_ptr);
#if defined(__ARM_NEON) || defined(__aarch64__)
        neon_accum_bilinear_i8(p + o1, p + o2, p + o3, p + o4, w1, w2, w3, w4, acc, C);
#else
        for (int c = 0; c < C; ++c)
            acc[c] += w1 * p[o1 + c] + w2 * p[o2 + c] + w3 * p[o3 + c] + w4 * p[o4 + c];
#endif
    } else if (dtype == BSNN_TENSOR_UINT8) {
        const uint8_t* p = static_cast<const uint8_t*>(src_ptr);
#if defined(__ARM_NEON) || defined(__aarch64__)
        neon_accum_bilinear_u8(p + o1, p + o2, p + o3, p + o4, w1, w2, w3, w4, acc, C);
#else
        for (int c = 0; c < C; ++c)
            acc[c] += w1 * p[o1 + c] + w2 * p[o2 + c] + w3 * p[o3 + c] + w4 * p[o4 + c];
#endif
    } else if (dtype == BSNN_TENSOR_INT16) {
        const int16_t* p = static_cast<const int16_t*>(src_ptr);
#if defined(__ARM_NEON) || defined(__aarch64__)
        neon_accum_bilinear_i16(p + o1, p + o2, p + o3, p + o4, w1, w2, w3, w4, acc, C);
#else
        for (int c = 0; c < C; ++c)
            acc[c] += w1 * p[o1 + c] + w2 * p[o2 + c] + w3 * p[o3 + c] + w4 * p[o4 + c];
#endif
    } else {
        for (int c = 0; c < C; ++c) {
            acc[c] += w1 * read_raw_elem(src_ptr, dtype, o1 + c)
                    + w2 * read_raw_elem(src_ptr, dtype, o2 + c)
                    + w3 * read_raw_elem(src_ptr, dtype, o3 + c)
                    + w4 * read_raw_elem(src_ptr, dtype, o4 + c);
        }
    }
}

// Fast fused ROIAlignV2 from DWH src tensor -> DWH dst pixel tile
void roi_align_v2_dwh_to_dwh(const bsnn_tensor_attr& src_attr, const void* src_ptr,
                             const Box& box, float spatial_scale, int out_size,
                             const bsnn_tensor_attr& dst_attr, void* dst_ptr,
                             int dst_offset_y, int dst_offset_x) {
    const int C = static_cast<int>(src_attr.dims[0]);
    const int W = static_cast<int>(src_attr.dims[1]);
    const int H = static_cast<int>(src_attr.dims[2]);
    const int src_pitch = std::max(C, static_cast<int>(src_attr.pitches[0]));

    const int dst_W = static_cast<int>(dst_attr.dims[1]);
    const int dst_pitch = std::max(C, static_cast<int>(dst_attr.pitches[0]));

    const float roi_start_w = box.x1 * spatial_scale - 0.5f;
    const float roi_start_h = box.y1 * spatial_scale - 0.5f;
    const float roi_end_w = box.x2 * spatial_scale - 0.5f;
    const float roi_end_h = box.y2 * spatial_scale - 0.5f;

    const float roi_width = roi_end_w - roi_start_w;
    const float roi_height = roi_end_h - roi_start_h;
    const float bin_h = roi_height / static_cast<float>(out_size);
    const float bin_w = roi_width / static_cast<float>(out_size);

    const int grid_h = std::max(1, static_cast<int>(std::ceil(roi_height / static_cast<float>(out_size))));
    const int grid_w = std::max(1, static_cast<int>(std::ceil(roi_width / static_cast<float>(out_size))));
    const float inv_count = 1.0f / static_cast<float>(grid_h * grid_w);

    const bool src_per_tensor = is_per_tensor_scale(src_attr);
    const float src_scale0 = get_scale(src_attr, 0);
    const float dst_scale0 = get_scale(dst_attr, 0);
    const float inv_dst_scale0 = (dst_scale0 > 0.0f) ? (1.0f / dst_scale0) : 1.0f;

    // Precompute per-channel fused multiplier if needed
    std::vector<float> ch_mul;
    float uniform_mul = src_scale0 * inv_dst_scale0 * inv_count;
    const bool uniform_scale = src_per_tensor && is_per_tensor_scale(dst_attr);
    if (!uniform_scale) {
        ch_mul.resize(C);
        for (int c = 0; c < C; ++c) {
            float ds = get_scale(dst_attr, c);
            ch_mul[c] = get_scale(src_attr, c) * (ds > 0.0f ? 1.0f / ds : 1.0f) * inv_count;
        }
    }

    std::vector<float> acc(C, 0.0f);

    for (int ph = 0; ph < out_size; ++ph) {
        for (int pw = 0; pw < out_size; ++pw) {
            std::fill(acc.begin(), acc.end(), 0.0f);

            for (int iy = 0; iy < grid_h; ++iy) {
                float y = roi_start_h + ph * bin_h + (iy + 0.5f) * (bin_h / static_cast<float>(grid_h));
                if (y < -1.0f || y > static_cast<float>(H)) continue;
                float yc = std::min(std::max(y, 0.0f), static_cast<float>(H - 1));
                int y_low = static_cast<int>(std::floor(yc));
                int y_high = std::min(y_low + 1, H - 1);
                float ly = yc - static_cast<float>(y_low);
                float hy = 1.0f - ly;

                for (int ix = 0; ix < grid_w; ++ix) {
                    float x = roi_start_w + pw * bin_w + (ix + 0.5f) * (bin_w / static_cast<float>(grid_w));
                    if (x < -1.0f || x > static_cast<float>(W)) continue;
                    float xc = std::min(std::max(x, 0.0f), static_cast<float>(W - 1));
                    int x_low = static_cast<int>(std::floor(xc));
                    int x_high = std::min(x_low + 1, W - 1);
                    float lx = xc - static_cast<float>(x_low);
                    float hx = 1.0f - lx;

                    const float w1 = hy * hx;
                    const float w2 = hy * lx;
                    const float w3 = ly * hx;
                    const float w4 = ly * lx;

                    const size_t off1 = (static_cast<size_t>(y_low) * W + x_low) * src_pitch;
                    const size_t off2 = (static_cast<size_t>(y_low) * W + x_high) * src_pitch;
                    const size_t off3 = (static_cast<size_t>(y_high) * W + x_low) * src_pitch;
                    const size_t off4 = (static_cast<size_t>(y_high) * W + x_high) * src_pitch;

                    accum_bilinear_dwh(src_ptr, src_attr.dtype, off1, off2, off3, off4, w1, w2, w3, w4, acc.data(), C);
                }
            }

            const size_t dst_off =
                (static_cast<size_t>(dst_offset_y + ph) * dst_W + (dst_offset_x + pw)) * dst_pitch;
            if (dst_attr.dtype == BSNN_TENSOR_INT8) {
                int8_t* d = static_cast<int8_t*>(dst_ptr) + dst_off;
                int c = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                const float32x4_t vmin = vdupq_n_f32(-128.0f), vmax = vdupq_n_f32(127.0f), vhalf = vdupq_n_f32(0.5f);
                for (; c + 8 <= C; c += 8) {
                    float32x4_t m0 = uniform_scale ? vdupq_n_f32(uniform_mul) : vld1q_f32(&ch_mul[c]);
                    float32x4_t m1 = uniform_scale ? vdupq_n_f32(uniform_mul) : vld1q_f32(&ch_mul[c + 4]);
                    float32x4_t s0 = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_f32(vld1q_f32(&acc[c]), m0)));
                    float32x4_t s1 = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_f32(vld1q_f32(&acc[c + 4]), m1)));
                    int32x4_t q0 = vcvtmq_s32_f32(vaddq_f32(s0, vhalf));
                    int32x4_t q1 = vcvtmq_s32_f32(vaddq_f32(s1, vhalf));
                    vst1_s8(d + c, vqmovn_s16(vcombine_s16(vqmovn_s32(q0), vqmovn_s32(q1))));
                }
#endif
                for (; c < C; ++c) d[c] = clamp_i8(acc[c] * (uniform_scale ? uniform_mul : ch_mul[c]));
            } else if (dst_attr.dtype == BSNN_TENSOR_UINT8) {
                uint8_t* d = static_cast<uint8_t*>(dst_ptr) + dst_off;
                int c = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                const float32x4_t vmin = vdupq_n_f32(0.0f), vmax = vdupq_n_f32(255.0f), vhalf = vdupq_n_f32(0.5f);
                for (; c + 8 <= C; c += 8) {
                    float32x4_t m0 = uniform_scale ? vdupq_n_f32(uniform_mul) : vld1q_f32(&ch_mul[c]);
                    float32x4_t m1 = uniform_scale ? vdupq_n_f32(uniform_mul) : vld1q_f32(&ch_mul[c + 4]);
                    float32x4_t s0 = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_f32(vld1q_f32(&acc[c]), m0)));
                    float32x4_t s1 = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_f32(vld1q_f32(&acc[c + 4]), m1)));
                    uint32x4_t q0 = vreinterpretq_u32_s32(vcvtmq_s32_f32(vaddq_f32(s0, vhalf)));
                    uint32x4_t q1 = vreinterpretq_u32_s32(vcvtmq_s32_f32(vaddq_f32(s1, vhalf)));
                    vst1_u8(d + c, vqmovn_u16(vcombine_u16(vqmovn_u32(q0), vqmovn_u32(q1))));
                }
#endif
                for (; c < C; ++c) d[c] = clamp_u8(acc[c] * (uniform_scale ? uniform_mul : ch_mul[c]));
            } else if (dst_attr.dtype == BSNN_TENSOR_INT16) {
                int16_t* d = static_cast<int16_t*>(dst_ptr) + dst_off;
                int c = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                const float32x4_t vmin = vdupq_n_f32(-32768.0f), vmax = vdupq_n_f32(32767.0f), vhalf = vdupq_n_f32(0.5f);
                for (; c + 4 <= C; c += 4) {
                    float32x4_t m0 = uniform_scale ? vdupq_n_f32(uniform_mul) : vld1q_f32(&ch_mul[c]);
                    float32x4_t s0 = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_f32(vld1q_f32(&acc[c]), m0)));
                    int32x4_t q0 = vcvtmq_s32_f32(vaddq_f32(s0, vhalf));
                    vst1_s16(d + c, vqmovn_s32(q0));
                }
#endif
                for (; c < C; ++c) d[c] = clamp_i16(acc[c] * (uniform_scale ? uniform_mul : ch_mul[c]));
            } else if (dst_attr.dtype == BSNN_TENSOR_UINT16) {
                uint16_t* d = static_cast<uint16_t*>(dst_ptr) + dst_off;
                if (uniform_scale) {
                    for (int c = 0; c < C; ++c) {
                        d[c] = clamp_u16(acc[c] * uniform_mul);
                    }
                } else {
                    for (int c = 0; c < C; ++c) {
                        d[c] = clamp_u16(acc[c] * ch_mul[c]);
                    }
                }
            } else if (dst_attr.dtype == BSNN_TENSOR_FP32) {
                float* d = static_cast<float*>(dst_ptr) + dst_off;
                for (int c = 0; c < C; ++c) {
                    d[c] = acc[c] * get_scale(src_attr, c) * inv_count;
                }
            }
        }
    }
}

}  // namespace

void preprocess_letterbox_bgr(const cv::Mat& src_bgr, cv::Mat& dst_bgr,
                              int target_w, int target_h, LetterboxInfo& info) {
    const int orig_h = src_bgr.rows;
    const int orig_w = src_bgr.cols;
    info.scale = static_cast<float>(std::min(target_w, target_h)) /
                 static_cast<float>(std::max(orig_h, orig_w));
    info.valid_w = static_cast<int>(std::lround(orig_w * info.scale));
    info.valid_h = static_cast<int>(std::lround(orig_h * info.scale));

    cv::Mat resized;
    cv::resize(src_bgr, resized, cv::Size(info.valid_w, info.valid_h), 0.0, 0.0, cv::INTER_LINEAR);

    dst_bgr.create(target_h, target_w, CV_8UC3);
    dst_bgr.setTo(cv::Scalar(104, 116, 124));
    resized.copyTo(dst_bgr(cv::Rect(0, 0, info.valid_w, info.valid_h)));
}

bool pack_bgr_whd_to_bsnn(const cv::Mat& bgr_img, const bsnn_tensor_attr& in_attr, void* dst_buf) {
    if (bgr_img.empty() || dst_buf == nullptr) return false;
    const int w = static_cast<int>(in_attr.dims[0]);
    const int h = static_cast<int>(in_attr.dims[1]);
    const int c = static_cast<int>(in_attr.dims[2]);
    if (c != 3 || bgr_img.cols != w || bgr_img.rows != h || bgr_img.channels() != 3) {
        std::cerr << "pack_bgr_whd_to_bsnn: shape mismatch img=(" << bgr_img.cols << "x"
                  << bgr_img.rows << "x" << bgr_img.channels() << ") attr=(" << w << "x" << h
                  << "x" << c << ")" << std::endl;
        return false;
    }

    const int pitch_w = std::max(w, static_cast<int>(in_attr.pitches[0]));
    const int pitch_h = std::max(h, static_cast<int>(in_attr.pitches[1]));
    const size_t required_bytes = static_cast<size_t>(c) * pitch_h * pitch_w;
    if (required_bytes > in_attr.size) {
        std::cerr << "pack_bgr_whd_to_bsnn: required " << required_bytes
                  << " > attr.size " << in_attr.size << std::endl;
        return false;
    }

    cv::Mat cont = bgr_img.isContinuous() ? bgr_img : bgr_img.clone();
    const uint8_t* src = cont.data;
    uint8_t* dst = static_cast<uint8_t*>(dst_buf);
    uint8_t* plane0 = dst;
    uint8_t* plane1 = dst + static_cast<size_t>(pitch_h) * pitch_w;
    uint8_t* plane2 = dst + static_cast<size_t>(2) * pitch_h * pitch_w;

    for (int y = 0; y < h; ++y) {
        const uint8_t* row_src = src + static_cast<size_t>(y) * w * 3;
        uint8_t* r0 = plane0 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r1 = plane1 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r2 = plane2 + static_cast<size_t>(y) * pitch_w;
        int x = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
        for (; x + 16 <= w; x += 16) {
            uint8x16x3_t v = vld3q_u8(row_src + 3 * x);
            vst1q_u8(r0 + x, v.val[0]);
            vst1q_u8(r1 + x, v.val[1]);
            vst1q_u8(r2 + x, v.val[2]);
        }
#endif
        for (; x < w; ++x) {
            r0[x] = row_src[3 * x + 0];
            r1[x] = row_src[3 * x + 1];
            r2[x] = row_src[3 * x + 2];
        }
    }
    return true;
}

void decode_rpn_proposals(FasterRCNNFamily family,
                          const std::vector<const bsnn_tensor_attr*>& logits_attrs,
                          const std::vector<const void*>& logits_ptrs,
                          const std::vector<const bsnn_tensor_attr*>& deltas_attrs,
                          const std::vector<const void*>& deltas_ptrs,
                          int valid_w, int valid_h,
                          int post_nms_topk,
                          std::vector<Box>& proposals) {
    proposals.clear();
    std::vector<int> strides;
    std::vector<std::vector<float>> sizes_per_lvl;
    int pre_nms_topk = 1000;
    if (family == FasterRCNNFamily::FPN) {
        strides = {4, 8, 16, 32, 64};
        sizes_per_lvl = {{32.0f}, {64.0f}, {128.0f}, {256.0f}, {512.0f}};
        pre_nms_topk = 1000;
    } else {
        strides = {16};
        sizes_per_lvl = {{32.0f, 64.0f, 128.0f, 256.0f, 512.0f}};
        pre_nms_topk = 6000;
    }

    std::vector<Box> all_kept;
    all_kept.reserve(post_nms_topk * 4);

    for (size_t lvl = 0; lvl < logits_attrs.size(); ++lvl) {
        const bsnn_tensor_attr& la = *logits_attrs[lvl];
        const bsnn_tensor_attr& da = *deltas_attrs[lvl];
        const void* lp = logits_ptrs[lvl];
        const void* dp = deltas_ptrs[lvl];

        const bool l_whd = (la.dorder == BSNN_TENSOR_NCHW);
        const bool d_whd = (da.dorder == BSNN_TENSOR_NCHW);
        const int A = l_whd ? static_cast<int>(la.dims[2]) : static_cast<int>(la.dims[0]);
        const int gw = l_whd ? static_cast<int>(la.dims[0]) : static_cast<int>(la.dims[1]);
        const int gh = l_whd ? static_cast<int>(la.dims[1]) : static_cast<int>(la.dims[2]);
        const int l_pitch0 = std::max(static_cast<int>(la.dims[0]), static_cast<int>(la.pitches[0]));
        const int l_pitch1 = std::max(static_cast<int>(la.dims[1]), static_cast<int>(la.pitches[1]));
        const int d_pitch0 = std::max(static_cast<int>(da.dims[0]), static_cast<int>(da.pitches[0]));
        const int d_pitch1 = std::max(static_cast<int>(da.dims[1]), static_cast<int>(da.pitches[1]));
        const int stride = strides[lvl];

        auto read_l = [&](int c, int y, int x) -> float {
            size_t off = l_whd
                             ? ((static_cast<size_t>(c) * l_pitch1 + y) * l_pitch0 + x)
                             : ((static_cast<size_t>(y) * gw + x) * l_pitch0 + c);
            return read_raw_elem(lp, la.dtype, off);
        };
        auto read_d = [&](int c, int y, int x) -> float {
            size_t off = d_whd
                             ? ((static_cast<size_t>(c) * d_pitch1 + y) * d_pitch0 + x)
                             : ((static_cast<size_t>(y) * gw + x) * d_pitch0 + c);
            return read_raw_elem(dp, da.dtype, off);
        };

        std::vector<std::array<float, 4>> cell_anchors;
        generate_cell_anchors(sizes_per_lvl[lvl], cell_anchors);

        const int total = gh * gw * A;
        struct CandIdx {
            float score;
            int y;
            int x;
            int a;
        };
        std::vector<CandIdx> cands;
        cands.reserve(total);

        std::vector<float> l_scales(A);
        for (int a = 0; a < A; ++a) l_scales[a] = get_scale(la, a);

        if (!l_whd && la.dtype == BSNN_TENSOR_INT8) {
            const int8_t* lp8 = static_cast<const int8_t*>(lp);
            for (int y = 0; y < gh; ++y) {
                for (int x = 0; x < gw; ++x) {
                    const int8_t* p = lp8 + (static_cast<size_t>(y) * gw + x) * l_pitch0;
                    for (int a = 0; a < A; ++a) {
                        cands.push_back({static_cast<float>(p[a]) * l_scales[a], y, x, a});
                    }
                }
            }
        } else {
            for (int y = 0; y < gh; ++y) {
                for (int x = 0; x < gw; ++x) {
                    for (int a = 0; a < A; ++a) {
                        float sc = read_l(a, y, x) * l_scales[a];
                        cands.push_back({sc, y, x, a});
                    }
                }
            }
        }

        const int k_pre = std::min(pre_nms_topk, static_cast<int>(cands.size()));
        if (k_pre < static_cast<int>(cands.size())) {
            std::nth_element(cands.begin(), cands.begin() + k_pre, cands.end(),
                             [](const CandIdx& u, const CandIdx& v) { return u.score > v.score; });
            cands.resize(k_pre);
        }
        std::sort(cands.begin(), cands.end(),
                  [](const CandIdx& u, const CandIdx& v) { return u.score > v.score; });

        std::vector<float> d_scales(4 * A);
        for (int c = 0; c < 4 * A; ++c) d_scales[c] = get_scale(da, c);

        std::vector<Box> lvl_boxes;
        lvl_boxes.reserve(k_pre);
        const float fw = static_cast<float>(valid_w);
        const float fh = static_cast<float>(valid_h);

        for (const auto& ci : cands) {
            float dx = read_d(ci.a * 4 + 0, ci.y, ci.x) * d_scales[ci.a * 4 + 0];
            float dy = read_d(ci.a * 4 + 1, ci.y, ci.x) * d_scales[ci.a * 4 + 1];
            float dw = read_d(ci.a * 4 + 2, ci.y, ci.x) * d_scales[ci.a * 4 + 2];
            float dh = read_d(ci.a * 4 + 3, ci.y, ci.x) * d_scales[ci.a * 4 + 3];

            const auto& ca = cell_anchors[ci.a];
            float sx = static_cast<float>(ci.x * stride);
            float sy = static_cast<float>(ci.y * stride);
            Box b = apply_delta_one(ca[0] + sx, ca[1] + sy, ca[2] + sx, ca[3] + sy,
                                    dx, dy, dw, dh, 1.0f, 1.0f, 1.0f, 1.0f);
            b.x1 = std::min(std::max(b.x1, 0.0f), fw);
            b.x2 = std::min(std::max(b.x2, 0.0f), fw);
            b.y1 = std::min(std::max(b.y1, 0.0f), fh);
            b.y2 = std::min(std::max(b.y2, 0.0f), fh);
            if ((b.x2 - b.x1) > 0.0f && (b.y2 - b.y1) > 0.0f) {
                b.score = ci.score;
                lvl_boxes.push_back(b);
            }
        }

        std::vector<Box> lvl_kept;
        nms_boxes_sorted(lvl_boxes, 0.7f, lvl_kept, post_nms_topk);
        all_kept.insert(all_kept.end(), lvl_kept.begin(), lvl_kept.end());
    }

    std::sort(all_kept.begin(), all_kept.end(),
              [](const Box& u, const Box& v) { return u.score > v.score; });
    if (static_cast<int>(all_kept.size()) > post_nms_topk) {
        all_kept.resize(post_nms_topk);
    }
    proposals.swap(all_kept);
}

void roi_align_pack_fpn_dwh_chunks(const std::vector<const bsnn_tensor_attr*>& feat_attrs,
                                   const std::vector<const void*>& feat_ptrs,
                                   const std::vector<Box>& proposals,
                                   int roi_grid,
                                   const std::vector<const bsnn_tensor_attr*>& s2_in_attrs,
                                   const std::vector<void*>& s2_in_bufs) {
    const int num_chunks = static_cast<int>(s2_in_attrs.size());
    for (int k = 0; k < num_chunks; ++k) {
        std::memset(s2_in_bufs[k], 0, s2_in_attrs[k]->size);
    }
    const int k_max = roi_grid * roi_grid;
    const int n_use = std::min(static_cast<int>(proposals.size()), k_max);
    const float scales[4] = {0.25f, 0.125f, 0.0625f, 0.03125f};

    constexpr int C = 256;
    constexpr int P = 7;
    const int c_per_chunk = C / num_chunks;
    std::vector<int> dst_W(num_chunks), dst_pitch(num_chunks);
    std::vector<float> inv_dst_scale(num_chunks);
    for (int k = 0; k < num_chunks; ++k) {
        const int dC = static_cast<int>(s2_in_attrs[k]->dims[0]);
        dst_W[k] = static_cast<int>(s2_in_attrs[k]->dims[1]);
        dst_pitch[k] = std::max(dC, static_cast<int>(s2_in_attrs[k]->pitches[0]));
        const float ds = get_scale(*s2_in_attrs[k], 0);
        inv_dst_scale[k] = (ds > 0.0f) ? (1.0f / ds) : 1.0f;
    }

    std::vector<float> acc(C, 0.0f);

    for (int i = 0; i < n_use; ++i) {
        const Box& b = proposals[i];
        float area = std::sqrt(std::max(0.0f, b.x2 - b.x1) * std::max(0.0f, b.y2 - b.y1));
        int lvl = static_cast<int>(std::floor(4.0f + std::log2(area / 224.0f + 1e-8f)));
        lvl = std::min(std::max(lvl, 2), 5) - 2;

        const bsnn_tensor_attr& src_attr = *feat_attrs[lvl];
        const void* src_ptr = feat_ptrs[lvl];
        const int W = static_cast<int>(src_attr.dims[1]);
        const int H = static_cast<int>(src_attr.dims[2]);
        const int src_pitch = std::max(C, static_cast<int>(src_attr.pitches[0]));
        const float spatial_scale = scales[lvl];

        const float roi_start_w = b.x1 * spatial_scale - 0.5f;
        const float roi_start_h = b.y1 * spatial_scale - 0.5f;
        const float roi_end_w = b.x2 * spatial_scale - 0.5f;
        const float roi_end_h = b.y2 * spatial_scale - 0.5f;
        const float roi_width = roi_end_w - roi_start_w;
        const float roi_height = roi_end_h - roi_start_h;
        const float bin_h = roi_height / static_cast<float>(P);
        const float bin_w = roi_width / static_cast<float>(P);
        const int grid_h = std::max(1, static_cast<int>(std::ceil(roi_height / static_cast<float>(P))));
        const int grid_w = std::max(1, static_cast<int>(std::ceil(roi_width / static_cast<float>(P))));
        const float inv_count = 1.0f / static_cast<float>(grid_h * grid_w);
        const float base_mul = get_scale(src_attr, 0) * inv_count;

        const int gy = i / roi_grid;
        const int gx = i % roi_grid;

        for (int ph = 0; ph < P; ++ph) {
            for (int pw = 0; pw < P; ++pw) {
                std::fill(acc.begin(), acc.end(), 0.0f);
                for (int iy = 0; iy < grid_h; ++iy) {
                    float y = roi_start_h + ph * bin_h + (iy + 0.5f) * (bin_h / static_cast<float>(grid_h));
                    if (y < -1.0f || y > static_cast<float>(H)) continue;
                    float yc = std::min(std::max(y, 0.0f), static_cast<float>(H - 1));
                    int y_low = static_cast<int>(std::floor(yc));
                    int y_high = std::min(y_low + 1, H - 1);
                    float ly = yc - static_cast<float>(y_low);
                    float hy = 1.0f - ly;

                    for (int ix = 0; ix < grid_w; ++ix) {
                        float x = roi_start_w + pw * bin_w + (ix + 0.5f) * (bin_w / static_cast<float>(grid_w));
                        if (x < -1.0f || x > static_cast<float>(W)) continue;
                        float xc = std::min(std::max(x, 0.0f), static_cast<float>(W - 1));
                        int x_low = static_cast<int>(std::floor(xc));
                        int x_high = std::min(x_low + 1, W - 1);
                        float lx = xc - static_cast<float>(x_low);
                        float hx = 1.0f - lx;

                        const float w1 = hy * hx, w2 = hy * lx, w3 = ly * hx, w4 = ly * lx;
                        const size_t o1 = (static_cast<size_t>(y_low) * W + x_low) * src_pitch;
                        const size_t o2 = (static_cast<size_t>(y_low) * W + x_high) * src_pitch;
                        const size_t o3 = (static_cast<size_t>(y_high) * W + x_low) * src_pitch;
                        const size_t o4 = (static_cast<size_t>(y_high) * W + x_high) * src_pitch;

                        accum_bilinear_dwh(src_ptr, src_attr.dtype, o1, o2, o3, o4, w1, w2, w3, w4, acc.data(), C);
                    }
                }

                // Channel flattening matches PyTorch Flatten of (C=256, P=7, P=7):
                // flat_ch = c * 49 + ph * 7 + pw; split evenly across num_chunks input tensors.
                const int sp_idx = ph * P + pw;
                for (int k = 0; k < num_chunks; ++k) {
                    const size_t dst_pixel_off = (static_cast<size_t>(gy) * dst_W[k] + gx) * dst_pitch[k];
                    const float mul = base_mul * inv_dst_scale[k];
                    const int c0 = k * c_per_chunk;
                    const auto dtype = s2_in_attrs[k]->dtype;
                    if (dtype == BSNN_TENSOR_INT8) {
                        int8_t* d = static_cast<int8_t*>(s2_in_bufs[k]) + dst_pixel_off + sp_idx;
                        int lc = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                        const float32x4_t vmin = vdupq_n_f32(-128.0f), vmax = vdupq_n_f32(127.0f), vhalf = vdupq_n_f32(0.5f);
                        for (; lc + 4 <= c_per_chunk; lc += 4) {
                            float32x4_t s = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_n_f32(vld1q_f32(&acc[c0 + lc]), mul)));
                            int32x4_t q = vcvtmq_s32_f32(vaddq_f32(s, vhalf));
                            int32_t vq[4];
                            vst1q_s32(vq, q);
                            d[(lc + 0) * 49] = static_cast<int8_t>(vq[0]);
                            d[(lc + 1) * 49] = static_cast<int8_t>(vq[1]);
                            d[(lc + 2) * 49] = static_cast<int8_t>(vq[2]);
                            d[(lc + 3) * 49] = static_cast<int8_t>(vq[3]);
                        }
#endif
                        for (; lc < c_per_chunk; ++lc) {
                            d[lc * 49] = clamp_i8(acc[c0 + lc] * mul);
                        }
                    } else if (dtype == BSNN_TENSOR_UINT8) {
                        uint8_t* d = static_cast<uint8_t*>(s2_in_bufs[k]) + dst_pixel_off + sp_idx;
                        int lc = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                        const float32x4_t vmin = vdupq_n_f32(0.0f), vmax = vdupq_n_f32(255.0f), vhalf = vdupq_n_f32(0.5f);
                        for (; lc + 4 <= c_per_chunk; lc += 4) {
                            float32x4_t s = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_n_f32(vld1q_f32(&acc[c0 + lc]), mul)));
                            uint32x4_t q = vreinterpretq_u32_s32(vcvtmq_s32_f32(vaddq_f32(s, vhalf)));
                            uint32_t vq[4];
                            vst1q_u32(vq, q);
                            d[(lc + 0) * 49] = static_cast<uint8_t>(vq[0]);
                            d[(lc + 1) * 49] = static_cast<uint8_t>(vq[1]);
                            d[(lc + 2) * 49] = static_cast<uint8_t>(vq[2]);
                            d[(lc + 3) * 49] = static_cast<uint8_t>(vq[3]);
                        }
#endif
                        for (; lc < c_per_chunk; ++lc) {
                            d[lc * 49] = clamp_u8(acc[c0 + lc] * mul);
                        }
                    } else if (dtype == BSNN_TENSOR_INT16) {
                        int16_t* d = static_cast<int16_t*>(s2_in_bufs[k]) + dst_pixel_off + sp_idx;
                        int lc = 0;
#if defined(__ARM_NEON) || defined(__aarch64__)
                        const float32x4_t vmin = vdupq_n_f32(-32768.0f), vmax = vdupq_n_f32(32767.0f), vhalf = vdupq_n_f32(0.5f);
                        for (; lc + 4 <= c_per_chunk; lc += 4) {
                            float32x4_t s = vminq_f32(vmax, vmaxq_f32(vmin, vmulq_n_f32(vld1q_f32(&acc[c0 + lc]), mul)));
                            int32x4_t q = vcvtmq_s32_f32(vaddq_f32(s, vhalf));
                            int32_t vq[4];
                            vst1q_s32(vq, q);
                            d[(lc + 0) * 49] = static_cast<int16_t>(vq[0]);
                            d[(lc + 1) * 49] = static_cast<int16_t>(vq[1]);
                            d[(lc + 2) * 49] = static_cast<int16_t>(vq[2]);
                            d[(lc + 3) * 49] = static_cast<int16_t>(vq[3]);
                        }
#endif
                        for (; lc < c_per_chunk; ++lc) {
                            d[lc * 49] = clamp_i16(acc[c0 + lc] * mul);
                        }
                    }
                }
            }
        }
    }
}

void roi_align_pack_fpn_dwh(const std::vector<const bsnn_tensor_attr*>& feat_attrs,
                            const std::vector<const void*>& feat_ptrs,
                            const std::vector<Box>& proposals,
                            int roi_grid,
                            const bsnn_tensor_attr& s2_in_attr,
                            void* s2_in_buf) {
    roi_align_pack_fpn_dwh_chunks(feat_attrs, feat_ptrs, proposals, roi_grid,
                                  {&s2_in_attr}, {s2_in_buf});
}

void roi_align_single_dwh(const bsnn_tensor_attr& feat_attr,
                          const void* feat_ptr,
                          const Box& proposal,
                          int pool_size,
                          const bsnn_tensor_attr& s2_in_attr,
                          void* s2_in_buf) {
    std::memset(s2_in_buf, 0, s2_in_attr.size);
    roi_align_v2_dwh_to_dwh(feat_attr, feat_ptr, proposal, 0.0625f, pool_size,
                            s2_in_attr, s2_in_buf, 0, 0);
}

void extract_stage2_grid_outputs(const bsnn_tensor_attr& cls_attr, const void* cls_ptr,
                                 const bsnn_tensor_attr& box_attr, const void* box_ptr,
                                 int num_props, int roi_grid,
                                 std::vector<float>& cls_logits,
                                 std::vector<float>& bbox_deltas) {
    const int cls_c = 81;
    const int box_c = 320;
    const int cls_pitch = std::max(cls_c, static_cast<int>(cls_attr.pitches[0]));
    const int box_pitch = std::max(box_c, static_cast<int>(box_attr.pitches[0]));
    const int gw = static_cast<int>(cls_attr.dims[1]);

    cls_logits.resize(static_cast<size_t>(num_props) * cls_c);
    bbox_deltas.resize(static_cast<size_t>(num_props) * box_c);

    std::vector<float> c_scales(cls_c), b_scales(box_c);
    for (int c = 0; c < cls_c; ++c) c_scales[c] = get_scale(cls_attr, c);
    for (int c = 0; c < box_c; ++c) b_scales[c] = get_scale(box_attr, c);

    for (int i = 0; i < num_props; ++i) {
        int gy = i / roi_grid;
        int gx = i % roi_grid;
        const size_t c_off = (static_cast<size_t>(gy) * gw + gx) * cls_pitch;
        const size_t b_off = (static_cast<size_t>(gy) * gw + gx) * box_pitch;
        float* cd = cls_logits.data() + static_cast<size_t>(i) * cls_c;
        float* bd = bbox_deltas.data() + static_cast<size_t>(i) * box_c;
        for (int c = 0; c < cls_c; ++c) {
            cd[c] = read_raw_elem(cls_ptr, cls_attr.dtype, c_off + c) * c_scales[c];
        }
        for (int c = 0; c < box_c; ++c) {
            bd[c] = read_raw_elem(box_ptr, box_attr.dtype, b_off + c) * b_scales[c];
        }
    }
}

void extract_stage2_single_output(const bsnn_tensor_attr& cls_attr, const void* cls_ptr,
                                  const bsnn_tensor_attr& box_attr, const void* box_ptr,
                                  int roi_idx,
                                  std::vector<float>& cls_logits,
                                  std::vector<float>& bbox_deltas) {
    const int cls_c = 81;
    const int box_c = 320;
    float* cd = cls_logits.data() + static_cast<size_t>(roi_idx) * cls_c;
    float* bd = bbox_deltas.data() + static_cast<size_t>(roi_idx) * box_c;
    for (int c = 0; c < cls_c; ++c) {
        cd[c] = read_raw_elem(cls_ptr, cls_attr.dtype, c) * get_scale(cls_attr, c);
    }
    for (int c = 0; c < box_c; ++c) {
        bd[c] = read_raw_elem(box_ptr, box_attr.dtype, c) * get_scale(box_attr, c);
    }
}

void fast_rcnn_postprocess(const std::vector<float>& cls_logits,
                           const std::vector<float>& bbox_deltas,
                           const std::vector<Box>& proposals,
                           const LetterboxInfo& lb,
                           float score_thresh,
                           float nms_thresh,
                           int topk_per_image,
                           std::vector<Detection>& detections) {
    detections.clear();
    const int n_props = static_cast<int>(proposals.size());
    if (n_props == 0) return;

    std::vector<std::vector<Box>> per_class(80);
    const float fw = static_cast<float>(lb.valid_w);
    const float fh = static_cast<float>(lb.valid_h);

    for (int i = 0; i < n_props; ++i) {
        const float* lg = cls_logits.data() + static_cast<size_t>(i) * 81;
        float max_l = lg[0];
        for (int c = 1; c < 81; ++c) {
            if (lg[c] > max_l) max_l = lg[c];
        }
        float sum_e = 0.0f;
        float probs[81];
        for (int c = 0; c < 81; ++c) {
            probs[c] = std::exp(lg[c] - max_l);
            sum_e += probs[c];
        }
        const float inv_s = 1.0f / sum_e;
        const float* dl = bbox_deltas.data() + static_cast<size_t>(i) * 320;
        const Box& prop = proposals[i];

        for (int c = 0; c < 80; ++c) {
            float p = probs[c] * inv_s;
            if (p <= score_thresh) continue;
            Box b = apply_delta_one(prop.x1, prop.y1, prop.x2, prop.y2,
                                    dl[4 * c + 0], dl[4 * c + 1], dl[4 * c + 2], dl[4 * c + 3],
                                    10.0f, 10.0f, 5.0f, 5.0f);
            b.x1 = std::min(std::max(b.x1, 0.0f), fw);
            b.x2 = std::min(std::max(b.x2, 0.0f), fw);
            b.y1 = std::min(std::max(b.y1, 0.0f), fh);
            b.y2 = std::min(std::max(b.y2, 0.0f), fh);
            b.score = p;
            per_class[c].push_back(b);
        }
    }

    const float inv_scale = 1.0f / lb.scale;
    for (int c = 0; c < 80; ++c) {
        if (per_class[c].empty()) continue;
        std::sort(per_class[c].begin(), per_class[c].end(),
                  [](const Box& u, const Box& v) { return u.score > v.score; });
        std::vector<Box> kept;
        nms_boxes_sorted(per_class[c], nms_thresh, kept);
        for (const auto& b : kept) {
            Detection d;
            d.x1 = b.x1 * inv_scale;
            d.y1 = b.y1 * inv_scale;
            d.x2 = b.x2 * inv_scale;
            d.y2 = b.y2 * inv_scale;
            d.score = b.score;
            d.class_id = c;
            detections.push_back(d);
        }
    }

    std::sort(detections.begin(), detections.end(),
              [](const Detection& u, const Detection& v) { return u.score > v.score; });
    if (topk_per_image > 0 && static_cast<int>(detections.size()) > topk_per_image) {
        detections.resize(topk_per_image);
    }
}

void draw_detections(cv::Mat& img_bgr, const std::vector<Detection>& dets, float vis_thresh) {
    for (const auto& d : dets) {
        if (d.score < vis_thresh) continue;
        int x1 = static_cast<int>(std::lround(d.x1));
        int y1 = static_cast<int>(std::lround(d.y1));
        int x2 = static_cast<int>(std::lround(d.x2));
        int y2 = static_cast<int>(std::lround(d.y2));
        cv::Scalar color((d.class_id * 67) % 255, (d.class_id * 131 + 80) % 255,
                         (d.class_id * 197 + 160) % 255);
        cv::rectangle(img_bgr, cv::Point(x1, y1), cv::Point(x2, y2), color, 2);

        char label[96];
        std::snprintf(label, sizeof(label), "%s %.2f", kCocoClasses[d.class_id], d.score);
        int baseline = 0;
        cv::Size ts = cv::getTextSize(label, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseline);
        int top = std::max(0, y1 - ts.height - 6);
        cv::rectangle(img_bgr, cv::Point(x1, top), cv::Point(x1 + ts.width + 4, y1), color, cv::FILLED);
        cv::putText(img_bgr, label, cv::Point(x1 + 2, std::max(ts.height + 2, y1 - 3)),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 1);
    }
}
