English | [简体中文](./README_cn.md)

# Faster R-CNN

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

Two-stage COCO object detection with Detectron2 Faster R-CNN covering all 10 official variants across FPN, C4, and DC5 families (`640×640` letterbox, `K = 100` RPN proposals). The models are compiled with BSTNNX 8.3.1 for both platforms. This repository provides the 40 compiled packages, Python and C++ samples, conversion configs and test reports.

## Overview

- **Task**: Two-Stage Object Detection (80 COCO classes)
- **Paper**: https://arxiv.org/abs/1506.01497
- **Upstream**: [facebookresearch/detectron2](https://github.com/facebookresearch/detectron2)
- **Toolchain**: BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **Board runtime**: libbsnnrt 0.13.0

Training code is not part of this repository.

### Deployment notes

- Each variant is split into two NPU packages executed sequentially around CPU RPN decoding + RoIAlign (`K = 100` proposals):
  - **Stage 1**: Takes `640×640` letterboxed BGR/RGB (`UINT8`, `RGB888P`, `WHD`) and outputs backbone feature map(s) plus RPN objectness logits and anchor box deltas.
  - **CPU bridge**: Decodes top-`K = 100` proposals (with NMS) and runs RoIAlign (`7×7` for FPN, `14×14` for C4/DC5).
  - **Stage 2**: Runs the ROI box head on the NPU (`[100, 256, 7, 7]` batched for FPN; `[1, 1024, 14, 14]` / `[1, 2048, 7, 7]` per-RoI for C4/DC5) to produce 81-class logits and 320-channel box deltas, followed by CPU box decoding and class-wise NMS.
- **PTQ recipe (non-QAT, `< 2%` ΔmAP across all 10 variants)**:
  - **Stage 1 (all 10 variants)**: `accuracy_level: 2`, `weight_perchannel` + `percentile_0.9999`, `size_limit: 100` pre-letterboxed `640×640` PNGs (`coco_eval200[:100]`), `last_conv_activation_perchannel: true`.
  - **Stage 2 (FPN)**: Chained 100 Stage 1 quantized outputs (`size_limit: 100`), `weight_perchannel` + `percentile_0.9999`, `last_conv_activation_perchannel: true`.
  - **Stage 2 (C4 & DC5)**: Chained 500 diverse foreground + background RoIs (`proposals[0, 2, 10, 30, 70]` × 100 calibration images, `size_limit: 500`), `weight_perchannel` + `percentile_0.9999`, `last_conv_activation_perchannel: false` to avoid rare-class clipping on `1×1` output heads.

### Upstream pretrained weights

- Official Detectron2 COCO-Detection Model Zoo: https://github.com/facebookresearch/detectron2/blob/main/MODEL_ZOO.md
- Exported static two-stage ONNX assets (24 files) are archived under `conversion/assets/<variant>/` (see [conversion/ASSETS.md](./conversion/ASSETS.md)).

## Supported models

| Model | Task | Input | Parts | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `faster_rcnn_R_50_FPN_1x` | Object detection | 1×3×640×640 | 2 | 26.13 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 44.59 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | Object detection | 1×3×640×640 | 2 | 26.15 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 44.64 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | Object detection | 1×3×640×640 | 2 | 18.01 ([1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 30.62 ([1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | Object detection | 1×3×640×640 | 2 | 13.00 ([1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 21.88 ([1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | Object detection | 1×3×640×640 | 2 | 38.34 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 64.00 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | Object detection | 1×3×640×640 | 2 | 38.32 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 63.95 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_C4_3x` | Object detection | 1×3×640×640 | 2 | 23.01 ([1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 38.44 ([1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | Object detection | 1×3×640×640 | 2 | 15.32 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 24.50 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | Object detection | 1×3×640×640 | 2 | 15.32 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 24.49 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | Object detection | 1×3×640×640 | 2 | 12.10 ([1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 19.54 ([1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |

FPS measures NPU inference only (Stage 1 + Stage 2 sum). Each package runs with random inputs at batch size 1. After warm-up, FPS is calculated from the sum of the two stages' median round-mean latencies. [Test method](./evaluator/README.md)

### COCO end-to-end performance (E2E)

C++ runtime (`faster_rcnn-a1000` / `faster_rcnn-c1200`) processes one `640×640` image at a time (`bus.jpg`, `K = 100` proposals). Timing covers Stage 1 NPU inference, CPU RPN + RoIAlign, Stage 2 NPU inference, and CPU box decoding + NMS. Model loading, rendering and file output are excluded.

| Model | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|---|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 10.25 (97.57 ms) | 22.48 (44.49 ms) |
| `faster_rcnn_R_50_FPN_3x` | 9.81 (101.98 ms) | 21.59 (46.32 ms) |
| `faster_rcnn_R_101_FPN_3x` | 8.56 (116.84 ms) | 17.64 (56.67 ms) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 7.46 (134.11 ms) | 14.92 (67.01 ms) |
| `faster_rcnn_R_50_C4_1x` | 1.89 (529.99 ms) | 3.88 (257.57 ms) |
| `faster_rcnn_R_50_C4_3x` | 1.89 (529.64 ms) | 3.89 (257.00 ms) |
| `faster_rcnn_R_101_C4_3x` | 1.97 (508.06 ms) | 3.96 (252.49 ms) |
| `faster_rcnn_R_50_DC5_1x` | 0.67 (1497.83 ms) | 1.21 (824.17 ms) |
| `faster_rcnn_R_50_DC5_3x` | 0.69 (1457.28 ms) | 1.24 (809.54 ms) |
| `faster_rcnn_R_101_DC5_3x` | 0.66 (1515.18 ms) | 1.20 (834.89 ms) |

## Accuracy

Evaluated on 100 strictly held-out COCO `coco_eval200` validation images (`[100:200]`, disjoint from the `[:100]` calibration split) at `640×640` letterbox using official `pycocotools` COCOeval. Metric values are 4-decimal floats; `ΔmAP` is `Quant - Float` in percentage points. All **10/10** variants stay strictly within `< 2.0%` ΔmAP and produce identical detection counts across both boards. [Method and full results](evaluator/README.md#coco)

| Model | Float mAP | Quant mAP | ΔmAP | Float AP50 | Quant AP50 | Float AP75 | Quant AP75 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 0.4037 | 0.3985 | -0.52% | 0.5874 | 0.5990 | 0.4224 | 0.4196 |
| `faster_rcnn_R_50_FPN_3x` | 0.3998 | 0.4057 | +0.59% | 0.5919 | 0.5980 | 0.4376 | 0.4401 |
| `faster_rcnn_R_101_FPN_3x` | 0.4485 | 0.4420 | -0.65% | 0.6586 | 0.6584 | 0.4574 | 0.4641 |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 0.4379 | 0.4238 | -1.41% | 0.6472 | 0.6098 | 0.4669 | 0.4578 |
| `faster_rcnn_R_50_C4_1x` | 0.3584 | 0.3534 | -0.50% | 0.5526 | 0.5550 | 0.3588 | 0.3557 |
| `faster_rcnn_R_50_C4_3x` | 0.3866 | 0.3891 | +0.25% | 0.5678 | 0.5711 | 0.4096 | 0.4044 |
| `faster_rcnn_R_101_C4_3x` | 0.4226 | 0.4085 | -1.41% | 0.6272 | 0.5999 | 0.4378 | 0.4306 |
| `faster_rcnn_R_50_DC5_1x` | 0.3855 | 0.3768 | -0.87% | 0.5772 | 0.5619 | 0.3934 | 0.3782 |
| `faster_rcnn_R_50_DC5_3x` | 0.4167 | 0.4151 | -0.16% | 0.6419 | 0.6432 | 0.4357 | 0.4380 |
| `faster_rcnn_R_101_DC5_3x` | 0.4161 | 0.3987 | -1.74% | 0.6222 | 0.5966 | 0.4109 | 0.4073 |

## Model packages

| Platform | Model | Package directories (execution order) | Size | Config | Report |
|-|-|-|-:|-|-|
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-a1000`, `faster_rcnn_R_50_FPN_1x_stage2-a1000` | 42.6 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-c1200`, `faster_rcnn_R_50_FPN_1x_stage2-c1200` | 42.6 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-a1000`, `faster_rcnn_R_50_FPN_3x_stage2-a1000` | 42.6 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-c1200`, `faster_rcnn_R_50_FPN_3x_stage2-c1200` | 42.6 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-a1000`, `faster_rcnn_R_101_FPN_3x_stage2-a1000` | 61.2 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-c1200`, `faster_rcnn_R_101_FPN_3x_stage2-c1200` | 61.2 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000`, `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000` | 103.7 MiB | [1](conversion/configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200`, `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200` | 103.7 MiB | [1](conversion/configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-a1000`, `faster_rcnn_R_50_C4_1x_stage2-a1000` | 32.7 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-c1200`, `faster_rcnn_R_50_C4_1x_stage2-c1200` | 32.7 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-a1000`, `faster_rcnn_R_50_C4_3x_stage2-a1000` | 32.7 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-c1200`, `faster_rcnn_R_50_C4_3x_stage2-c1200` | 32.7 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-a1000`, `faster_rcnn_R_101_C4_3x_stage2-a1000` | 51.3 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-c1200`, `faster_rcnn_R_101_C4_3x_stage2-c1200` | 51.3 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-a1000`, `faster_rcnn_R_50_DC5_1x_stage2-a1000` | 158.5 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-c1200`, `faster_rcnn_R_50_DC5_1x_stage2-c1200` | 158.5 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-a1000`, `faster_rcnn_R_50_DC5_3x_stage2-a1000` | 158.5 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-c1200`, `faster_rcnn_R_50_DC5_3x_stage2-c1200` | 158.5 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-a1000`, `faster_rcnn_R_101_DC5_3x_stage2-a1000` | 177.1 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-c1200`, `faster_rcnn_R_101_DC5_3x_stage2-c1200` | 177.1 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md) |

The model packages are stored in this repository under `model/<chip>/<package>/` and can be used on the board right after cloning.

## Layout

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT
├── manifest.yaml                          # model index and metadata
├── model/<chip>/<package>/                # 40 compiled BSTNNX 8.3.1 packages
├── conversion/                            # 24 ONNX assets, ASSETS.md, and 40 YAML configs
├── benchmarks/<chip>/<package>/           # 40 per-package NPU test reports
├── runtime/{cpp,prebuild,python}/         # Python & C++ samples and AArch64 binaries
├── evaluator/                             # benchmark and accuracy reports
├── test_data/                             # sample inputs and verified board output
└── tools/                                 # native bsnn_bench and benchmark.sh
```

## Quick start

Requirements on the board: `libbsnnrt 0.13.0` with PyBSNN (for Python), OpenCV, NumPy, and CMake/g++ if rebuilding the C++ runtime (prebuilt AArch64 binaries are provided under `runtime/prebuild/`).

Check the board Python bindings with `python3 -c "import pybsnn"`. Copy the repository to the target board with its directory structure and executable permissions intact (`a1000` for NX-3000-D008-M, `c1200` for NX-5000-D016-M).

To compile the models yourself, see [conversion/README.md](./conversion/README.md).

## Run the object detection demo

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --variant faster_rcnn_R_50_C4_3x)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh faster_rcnn_R_50_C4_3x)
(cd runtime/cpp && bash run_demo.sh --all)
```

### On-board visual results

| Input (`test_data/bus.jpg`) | Detection (`faster_rcnn_R_50_FPN_3x`) |
| :---: | :---: |
| ![Input](test_data/bus.jpg) | ![Detection](test_data/faster_rcnn_R_50_FPN_3x_bus.jpg) |

## License

The code and documentation in this repository are licensed under the MIT License, see [LICENSE](./LICENSE).

The models are derived from the third-party projects and datasets below. Use and redistribution of the compiled models must also follow their licenses:

| Component | Source | License |
|-|-|-|
| Upstream code & weights | [facebookresearch/detectron2](https://github.com/facebookresearch/detectron2) | Apache-2.0 |
| Evaluation dataset | [COCO](https://cocodataset.org/) | CC BY 4.0 |
