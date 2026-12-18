#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#define OPS_HAS_NEON 1
#else
#define OPS_HAS_NEON 0
#endif

namespace {

inline void AccumulateBilinear(const int8_t* __restrict__ p00,
                               const int8_t* __restrict__ p01,
                               const int8_t* __restrict__ p10,
                               const int8_t* __restrict__ p11,
                               int C,
                               float w00,
                               float w01,
                               float w10,
                               float w11,
                               float* __restrict__ acc) {
    int c = 0;
#if OPS_HAS_NEON
    const float32x4_t vw00 = vdupq_n_f32(w00);
    const float32x4_t vw01 = vdupq_n_f32(w01);
    const float32x4_t vw10 = vdupq_n_f32(w10);
    const float32x4_t vw11 = vdupq_n_f32(w11);
    for (; c + 16 <= C; c += 16) {
        const int8x16_t s00 = vld1q_s8(p00 + c);
        const int8x16_t s01 = vld1q_s8(p01 + c);
        const int8x16_t s10 = vld1q_s8(p10 + c);
        const int8x16_t s11 = vld1q_s8(p11 + c);

        const int16x8_t h00_0 = vmovl_s8(vget_low_s8(s00)), h00_1 = vmovl_s8(vget_high_s8(s00));
        const int16x8_t h01_0 = vmovl_s8(vget_low_s8(s01)), h01_1 = vmovl_s8(vget_high_s8(s01));
        const int16x8_t h10_0 = vmovl_s8(vget_low_s8(s10)), h10_1 = vmovl_s8(vget_high_s8(s10));
        const int16x8_t h11_0 = vmovl_s8(vget_low_s8(s11)), h11_1 = vmovl_s8(vget_high_s8(s11));

        float32x4_t a0 = vld1q_f32(acc + c);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h00_0))), vw00);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h01_0))), vw01);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h10_0))), vw10);
        a0 = vfmaq_f32(a0, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h11_0))), vw11);
        vst1q_f32(acc + c, a0);

        float32x4_t a1 = vld1q_f32(acc + c + 4);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h00_0))), vw00);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h01_0))), vw01);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h10_0))), vw10);
        a1 = vfmaq_f32(a1, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h11_0))), vw11);
        vst1q_f32(acc + c + 4, a1);

        float32x4_t a2 = vld1q_f32(acc + c + 8);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h00_1))), vw00);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h01_1))), vw01);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h10_1))), vw10);
        a2 = vfmaq_f32(a2, vcvtq_f32_s32(vmovl_s16(vget_low_s16(h11_1))), vw11);
        vst1q_f32(acc + c + 8, a2);

        float32x4_t a3 = vld1q_f32(acc + c + 12);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h00_1))), vw00);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h01_1))), vw01);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h10_1))), vw10);
        a3 = vfmaq_f32(a3, vcvtq_f32_s32(vmovl_s16(vget_high_s16(h11_1))), vw11);
        vst1q_f32(acc + c + 12, a3);
    }
#endif
    for (; c < C; ++c) {
        acc[c] += w00 * static_cast<float>(p00[c]) +
                  w01 * static_cast<float>(p01[c]) +
                  w10 * static_cast<float>(p10[c]) +
                  w11 * static_cast<float>(p11[c]);
    }
}

inline void AccumulateBilinear(const float* __restrict__ p00,
                               const float* __restrict__ p01,
                               const float* __restrict__ p10,
                               const float* __restrict__ p11,
                               int C,
                               float w00,
                               float w01,
                               float w10,
                               float w11,
                               float* __restrict__ acc) {
    int c = 0;
#if OPS_HAS_NEON
    const float32x4_t vw00 = vdupq_n_f32(w00);
    const float32x4_t vw01 = vdupq_n_f32(w01);
    const float32x4_t vw10 = vdupq_n_f32(w10);
    const float32x4_t vw11 = vdupq_n_f32(w11);
    for (; c + 4 <= C; c += 4) {
        float32x4_t a = vld1q_f32(acc + c);
        a = vfmaq_f32(a, vld1q_f32(p00 + c), vw00);
        a = vfmaq_f32(a, vld1q_f32(p01 + c), vw01);
        a = vfmaq_f32(a, vld1q_f32(p10 + c), vw10);
        a = vfmaq_f32(a, vld1q_f32(p11 + c), vw11);
        vst1q_f32(acc + c, a);
    }
#endif
    for (; c < C; ++c) {
        acc[c] += w00 * p00[c] + w01 * p01[c] + w10 * p10[c] + w11 * p11[c];
    }
}

template <typename FeatT>
void RoiAlignHwcImpl(const FeatT* __restrict__ feat,
                     int H,
                     int W,
                     int C,
                     const float* __restrict__ boxes,
                     int N,
                     float spatial_scale,
                     int out_size,
                     float feat_scale,
                     float* __restrict__ out) {
    std::vector<float> acc(static_cast<size_t>(C), 0.0f);
    const int plane_hw = out_size * out_size;
    const size_t roi_stride = static_cast<size_t>(C) * plane_hw;

    for (int n = 0; n < N; ++n) {
        const float* b = boxes + n * 4;
        const float x0 = b[0] * spatial_scale - 0.5f;
        const float y0 = b[1] * spatial_scale - 0.5f;
        const float x1 = b[2] * spatial_scale - 0.5f;
        const float y1 = b[3] * spatial_scale - 0.5f;

        const float rw = x1 - x0;
        const float rh = y1 - y0;
        const float bw = rw / static_cast<float>(out_size);
        const float bh = rh / static_cast<float>(out_size);
        const int gw = std::max(1, static_cast<int>(std::ceil(rw / static_cast<float>(out_size))));
        const int gh = std::max(1, static_cast<int>(std::ceil(rh / static_cast<float>(out_size))));
        const float sub_bw = bw / static_cast<float>(gw);
        const float sub_bh = bh / static_cast<float>(gh);
        const float norm = feat_scale / static_cast<float>(gh * gw);
        float* roi_out = out + static_cast<size_t>(n) * roi_stride;

        for (int iy = 0; iy < out_size; ++iy) {
            const float bin_y0 = y0 + static_cast<float>(iy) * bh;
            for (int ix = 0; ix < out_size; ++ix) {
                const float bin_x0 = x0 + static_cast<float>(ix) * bw;
                std::fill(acc.begin(), acc.end(), 0.0f);

                for (int gy = 0; gy < gh; ++gy) {
                    const float ys = bin_y0 + (static_cast<float>(gy) + 0.5f) * sub_bh;
                    if (ys < -1.0f || ys > static_cast<float>(H)) continue;
                    const float ysc = std::min(std::max(ys, 0.0f), static_cast<float>(H - 1));
                    const int yl = static_cast<int>(std::floor(ysc));
                    const int yh = std::min(yl + 1, H - 1);
                    const float ly = ysc - static_cast<float>(yl);
                    const float hy = 1.0f - ly;

                    for (int gx = 0; gx < gw; ++gx) {
                        const float xs = bin_x0 + (static_cast<float>(gx) + 0.5f) * sub_bw;
                        if (xs < -1.0f || xs > static_cast<float>(W)) continue;
                        const float xsc = std::min(std::max(xs, 0.0f), static_cast<float>(W - 1));
                        const int xl = static_cast<int>(std::floor(xsc));
                        const int xh = std::min(xl + 1, W - 1);
                        const float lx = xsc - static_cast<float>(xl);
                        const float hx = 1.0f - lx;

                        const FeatT* p00 = feat + (static_cast<size_t>(yl) * W + xl) * C;
                        const FeatT* p01 = feat + (static_cast<size_t>(yl) * W + xh) * C;
                        const FeatT* p10 = feat + (static_cast<size_t>(yh) * W + xl) * C;
                        const FeatT* p11 = feat + (static_cast<size_t>(yh) * W + xh) * C;
                        AccumulateBilinear(p00, p01, p10, p11, C,
                                           hy * hx, hy * lx, ly * hx, ly * lx, acc.data());
                    }
                }

                const int spatial_off = iy * out_size + ix;
                for (int c = 0; c < C; ++c) {
                    roi_out[static_cast<size_t>(c) * plane_hw + spatial_off] = acc[c] * norm;
                }
            }
        }
    }
}

}  // namespace

extern "C" {

void roi_align_hwc_int8(const int8_t* feat, int H, int W, int C,
                        const float* boxes, int N, float spatial_scale,
                        int out_size, float feat_scale, float* out) {
    RoiAlignHwcImpl(feat, H, W, C, boxes, N, spatial_scale, out_size, feat_scale, out);
}

void roi_align_hwc_f32(const float* feat, int H, int W, int C,
                       const float* boxes, int N, float spatial_scale,
                       int out_size, float feat_scale, float* out) {
    RoiAlignHwcImpl(feat, H, W, C, boxes, N, spatial_scale, out_size, feat_scale, out);
}

int nms_xyxy_f32(const float* boxes, const float* scores, int n,
                 float iou_thresh, int max_keep, int32_t* out_indices) {
    if (n <= 0) return 0;
    std::vector<int32_t> order(static_cast<size_t>(n));
    std::vector<float> areas(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) {
        order[i] = i;
        const float* b = boxes + i * 4;
        const float w = std::max(0.0f, b[2] - b[0]);
        const float h = std::max(0.0f, b[3] - b[1]);
        areas[i] = w * h;
    }
    std::stable_sort(order.begin(), order.end(), [scores](int32_t a, int32_t b) {
        return scores[a] > scores[b];
    });

    std::vector<uint8_t> suppressed(static_cast<size_t>(n), 0);
    int kept = 0;
    for (int ii = 0; ii < n; ++ii) {
        const int32_t i = order[ii];
        if (suppressed[i]) continue;
        out_indices[kept++] = i;
        if (max_keep > 0 && kept >= max_keep) break;

        const float* bi = boxes + i * 4;
        const float ix1 = bi[0], iy1 = bi[1], ix2 = bi[2], iy2 = bi[3];
        const float ai = areas[i];
        for (int jj = ii + 1; jj < n; ++jj) {
            const int32_t j = order[jj];
            if (suppressed[j]) continue;
            const float* bj = boxes + j * 4;
            const float xx1 = std::max(ix1, bj[0]);
            const float yy1 = std::max(iy1, bj[1]);
            const float xx2 = std::min(ix2, bj[2]);
            const float yy2 = std::min(iy2, bj[3]);
            const float inter = std::max(0.0f, xx2 - xx1) * std::max(0.0f, yy2 - yy1);
            const float denom = std::max(ai + areas[j] - inter, 1e-12f);
            if (inter / denom > iou_thresh) {
                suppressed[j] = 1;
            }
        }
    }
    return kept;
}

}  // extern "C"
