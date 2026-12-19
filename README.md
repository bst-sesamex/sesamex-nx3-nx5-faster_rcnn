English | [简体中文](./README_cn.md)

# Faster R-CNN

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

Deployment sample of **Faster R-CNN** (all **10** Detectron2 COCO-Detection baselines across **FPN**, **C4**, and **DC5** architectures, `640×640` letterbox, 80 COCO classes): two-stage static ONNX assets & YAML conversion configs, 40 precompiled 5-file model packages (20 NX-5000-D016-M + 20 NX-3000-D008-M, BSTNNX `8.3.1`), Python (`pybsnn`) & C++ (`libbsnnrt`) two-stage runtimes, and on-board benchmark & accuracy reports.

## Overview

- **Task**: Object Detection (MS COCO 2017, 80 classes)
- **Paper**: *Faster R-CNN: Towards Real-Time Object Detection with Region Proposal Networks* (https://arxiv.org/abs/1506.01497)
- **Official Implementation**: Facebook Research Detectron2 (Apache-2.0) — https://github.com/facebookresearch/detectron2
- **Two-Stage NPU Architecture**:
  - **Stage 1 (`*_stage1`, NPU)**: Backbone (+ FPN) + RPN head (`640×640` WHD UINT8 BGR planar input, on-chip Prep mean subtraction `[103.53, 116.28, 123.675]`).
  - **CPU Bridge**: Detectron2-exact RPN anchor decode + per-level TopK + per-level NMS (`K = 100` proposals) + fused DWH-to-DWH `ROIAlignV2` (`aligned=True`) with direct INT8/UINT8 quantization.
  - **Stage 2 (`*_stage2`, NPU)**: RoI Box Head + Box Predictor (`cls_score` + `bbox_pred`):
    - **FPN (`4` models)**: Spatial-batched 4-chunk `Conv1x1` evaluating all `100` RoIs in a single NPU call (`(1, 12544, 10, 10)` on NX-5000-D016-M in **`1.78 ms`**; 4 direct inputs `roi_chunk_0..3` of `(1, 3136, 10, 10)` on NX-3000-D008-M in **`3.01–3.06 ms`** to stay within NX-3000-D008-M's DMA channel-pitch hardware bound).
    - **C4 (`3` models)**: `Res5ROIHeads` on `(1, 1024, 14, 14)` per proposal (`~1.55–1.60 ms/RoI` on NX-5000-D016-M; `~2.53–2.57 ms/RoI` on NX-3000-D008-M).
    - **DC5 (`3` models)**: 4-chunk `Conv7x7(s=1)` on `(1, 2048, 7, 7)` per proposal (`~7.13 ms/RoI` on NX-5000-D016-M; `~12.23–12.33 ms/RoI` on NX-3000-D008-M).
  - **Quantization Optimization**: FrozenBN folding, exact `PIXEL_STD` absorption for `X_101_32x8d_FPN_3x`, and mathematically exact **Bottleneck `conv2 -> ReLU -> conv3` Cross-Layer Equalization (CLE)** keeping all Conv weights `<= 3.03` within the INT8 ceiling (`3.96875`).

## NPU inference benchmark

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds. For split models, each package contributes its independently measured latency once. This sum excludes inter-stage processing and repeated calls. It does not measure full task throughput.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `faster_rcnn_R_101_C4_3x` | 2 | 41.915 / 23.86 ([1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 26.039 / 38.40 ([1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | 2 | 80.141 / 12.48 ([1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 51.238 / 19.52 ([1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | 2 | 54.103 / 18.48 ([1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 32.819 / 30.47 ([1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | 2 | 25.271 / 39.57 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 15.723 / 63.60 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | 2 | 25.084 / 39.87 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 15.666 / 63.83 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | 2 | 63.259 / 15.81 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 40.842 / 24.48 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | 2 | 63.249 / 15.81 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 40.839 / 24.49 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_1x` | 2 | 37.027 / 27.01 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 22.335 / 44.77 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | 2 | 37.120 / 26.94 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 22.344 / 44.75 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 2 | 75.228 / 13.29 ([1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 46.050 / 21.72 ([1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |

Numbered links lead to individual reports. See [test conditions and reproduction commands](./evaluator/README.md).

The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization. C4 and DC5 call Stage 2 once per RoI. Counting each package once does not give a full-image rate.

## Supported Models — Aura C1200 (`640×640`, `K=100`, BSTNNX `8.3.1`)

| Model | Official AP (`800×1333`) | Float mAP (`640`) | NX-5000-D016-M INT8 mAP (`640`) | NX-5000-D016-M INT8 AP50 | C++ E2E FPS (Med) |
| --- | ---: | ---: | ---: | ---: | ---: |
| `faster_rcnn_R_50_FPN_1x` | 37.9 | 38.78 | **35.44** | 52.42 | **22.83** |
| `faster_rcnn_R_50_FPN_3x` *(default)* | 40.2 | 39.24 | **36.53** | 53.05 | **23.85** |
| `faster_rcnn_R_101_FPN_3x` | 42.0 | 42.16 | **35.76** | 50.93 | **17.76** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 43.0 | 42.58 | **37.25** | **55.07** | **14.08** |
| `faster_rcnn_R_50_C4_1x` | 35.7 | 36.08 | 28.42 | 41.57 | 3.55 |
| `faster_rcnn_R_50_C4_3x` | 38.4 | 38.94 | 29.05 | 41.69 | 3.65 |
| `faster_rcnn_R_101_C4_3x` | 41.1 | 39.96 | 26.91 | 38.49 | 3.73 |
| `faster_rcnn_R_50_DC5_1x` | 37.3 | 35.32 | 26.62 | 42.04 | 1.21 |
| `faster_rcnn_R_50_DC5_3x` | 39.0 | 38.95 | 25.76 | 36.76 | 1.22 |
| `faster_rcnn_R_101_DC5_3x` | 40.6 | 39.21 | 30.79 | 44.58 | 1.19 |

## Supported Models — Kalos A1000 (`640×640`, `K=100`, BSTNNX `8.3.1`)

| Model | Official AP (`800×1333`) | Float mAP (`640`) | NX-3000-D008-M INT8 mAP (`640`) | NX-3000-D008-M INT8 AP50 | C++ E2E FPS (Med) |
| --- | ---: | ---: | ---: | ---: | ---: |
| `faster_rcnn_R_50_FPN_1x` | 37.9 | 38.78 | **35.44** | 52.42 | **9.95** |
| `faster_rcnn_R_50_FPN_3x` *(default)* | 40.2 | 39.24 | **36.53** | 53.05 | **10.65** |
| `faster_rcnn_R_101_FPN_3x` | 42.0 | 42.16 | **35.76** | 50.93 | **8.09** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 43.0 | 42.58 | **37.25** | **55.07** | **6.82** |
| `faster_rcnn_R_50_C4_1x` | 35.7 | 36.08 | 28.42 | 41.57 | 1.84 |
| `faster_rcnn_R_50_C4_3x` | 38.4 | 38.94 | 29.05 | 41.69 | 1.87 |
| `faster_rcnn_R_101_C4_3x` | 41.1 | 39.96 | 26.91 | 38.49 | 1.98 |
| `faster_rcnn_R_50_DC5_1x` | 37.3 | 35.32 | 26.62 | 42.04 | 0.66 |
| `faster_rcnn_R_50_DC5_3x` | 39.0 | 38.95 | 25.76 | 36.76 | 0.67 |
| `faster_rcnn_R_101_DC5_3x` | 40.6 | 39.21 | 30.79 | 44.58 | 0.66 |

COCO metrics are measured on **200 strictly held-out COCO `val2017` images** (`indices 1000..1199`) using exact 101-point COCOeval (`instances_val2017.json`, `maxDets=100`); NX-3000-D008-M INT8 quantization produces identical Stage 301 tensors and identical COCO mAP to NX-5000-D016-M (verified directly on NX-3000-D008-M hardware with `faster_rcnn-a1000 --eval-dir`). C++ latencies are post-warmup medians (`libbsnnrt.so.0.13.0`, `std::chrono::steady_clock`).

## Layout

```text
.
├── conversion/                   # 20 NX-5000-D016-M + 20 NX-3000-D008-M YAMLs and two-stage CLE ONNX assets
├── evaluator/                    # Full NX-5000-D016-M & NX-3000-D008-M benchmarks and 200-image Float vs Quant COCO metrics
├── model/c1200/                  # 20 precompiled NX-5000-D016-M 5-file model packages (10 Stage1 + 10 Stage2)
├── model/a1000/                  # 20 precompiled NX-3000-D008-M 5-file model packages (10 Stage1 + 10 Stage2)
├── runtime/python/               # PyBSNN two-stage Python runtime (pybsnn_demo.py, auto-detects NX-5000-D016-M/NX-3000-D008-M)
├── runtime/cpp/                  # C++ two-stage runtime source, build.sh, run_demo.sh, bundled usr/ SDK
├── runtime/prebuild/             # Cross-compiled AArch64 binaries (faster_rcnn-c1200, faster_rcnn-a1000)
└── test_data/                    # Input images (bus.jpg, 000000000139.jpg) + verified board output
```

## Quick start

Copy the repository to the target board with its directory structure and executable permissions intact. Use `a1000` for NX-3000-D008-M and `c1200` for NX-5000-D016-M. The board needs libbsnnrt 0.13.0. The Python examples also require PyBSNN for the installed image, NumPy and OpenCV. Run each example separately from the repository root on the board.

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

Skip compilation when using the supplied binaries. The launcher selects the package for the detected board.

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh --all)
```

### Optional host cross-compilation

From the repository root in the SDK container supplied for the target board, choose one command for that platform.

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Deploy the resulting binary from `runtime/prebuild/` with the repository, including `model/`, `test_data/` and runtime dependencies. Run the C++ example above on the board.

## On-Board Visual Result

![det](./test_data/faster_rcnn_R_50_FPN_3x_bus.jpg)

## Evaluation

Full NX-5000-D016-M & NX-3000-D008-M `bsnn_sample_internal`, C++ `libbsnnrt` breakdown benchmarks, and 200-image Float vs. Quantized COCO evaluation tables are in [`evaluator/README.md`](./evaluator/README.md).
