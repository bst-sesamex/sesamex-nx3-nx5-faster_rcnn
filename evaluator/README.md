English | [简体中文](./README_cn.md)

# Faster R-CNN Evaluation & Benchmark Report (Aura C1200 & Kalos A1000)

## NPU inference benchmark

2026-12-18 · libbsnnrt 0.13.0 · firmware master-v8.0.0 · automatic engine selection.

| Board | System | Kernel | bstnpu driver |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds. For split models, each package contributes its independently measured latency once. This sum excludes inter-stage processing and repeated calls. It does not measure full task throughput.

An independent two-call probe sets N to 50 below 15 ms, 20 from 15 to under 80 ms, 8 from 80 to under 300 ms, or 3 at 300 ms and above. Single-package rates use unrounded latency. Split estimates add the reported millisecond values. A separate stability test runs for at least five seconds and counts calls by completion status. Numbered links lead to the reports. Timing does not verify accuracy.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `faster_rcnn_R_101_C4_3x` | 2 | 41.915 / 23.86 ([1](../benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 26.039 / 38.40 ([1](../benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | 2 | 80.141 / 12.48 ([1](../benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 51.238 / 19.52 ([1](../benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | 2 | 54.103 / 18.48 ([1](../benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 32.819 / 30.47 ([1](../benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | 2 | 25.271 / 39.57 ([1](../benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 15.723 / 63.60 ([1](../benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | 2 | 25.084 / 39.87 ([1](../benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 15.666 / 63.83 ([1](../benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | 2 | 63.259 / 15.81 ([1](../benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 40.842 / 24.48 ([1](../benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | 2 | 63.249 / 15.81 ([1](../benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 40.839 / 24.49 ([1](../benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_1x` | 2 | 37.027 / 27.01 ([1](../benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 22.335 / 44.77 ([1](../benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | 2 | 37.120 / 26.94 ([1](../benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 22.344 / 44.75 ([1](../benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 2 | 75.228 / 13.29 ([1](../benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 46.050 / 21.72 ([1](../benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |

### Reproduce on the board

Install g++ with C++17 support and the libbsnnrt and libbsrpc development files on the board. Start Bash at the repository root and select the target platform.

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
for pkg in model/"$CHIP"/*/; do
    [ -f "$pkg/weights.bin" ] || continue
    printf "%s\n" "$pkg"
    sh tools/benchmark.sh "$pkg" || break
done
```

> The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization. C4 and DC5 call Stage 2 once per RoI. Counting each package once does not give a full-image rate.

All measurements below were collected directly on **SesameX NX-5000-D016-M** (`libbsnnrt.so.0.13.0`, kernel `bstnpu-v0.2.3`, firmware `master-v8.0.0`, BSTNNX `8.3.1`) and **SesameX NX-3000-D008-M** (`libbsnnrt.so.0.13.0`, BSTNNX `8.3.1`) at `640×640` letterbox resolution with `K = 100` RPN proposals.

## 1. Aura C1200 On-Board Performance Benchmarks (`bsnn_sample_internal` & C++ `faster_rcnn-c1200`)

| Model | S1 / S2 Mem | `bsnn_sample` S1 FPS (def / `-p 1`) | `bsnn_sample` S2 FPS (def / `-p 1`) | C++ S1 (ms) | C++ S2 (ms) | C++ Total NPU (ms / FPS) | Prep / Bridge / Post (ms) | C++ E2E (ms / FPS) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 174 / 16.6 MB | 48.65 / 47.03 | 634.84 / 452.27 | 21.05 | 1.78 | **22.84 / 43.79** | 1.95 / 18.81 / 0.17 | **43.79 / 22.83** |
| `faster_rcnn_R_50_FPN_3x` | 174 / 16.6 MB | 48.65 / 47.12 | 635.20 / 457.27 | 21.05 | 1.79 | **22.84 / 43.79** | 2.05 / 16.84 / 0.17 | **41.92 / 23.85** |
| `faster_rcnn_R_101_FPN_3x` | 266 / 16.6 MB | 32.21 / 31.42 | 634.76 / 461.60 | 31.54 | 1.78 | **33.32 / 30.01** | 1.92 / 20.89 / 0.17 | **56.30 / 17.76** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 369 / 16.6 MB | 22.61 / 22.15 | 635.36 / 457.98 | 44.78 | 1.78 | **46.57 / 21.47** | 1.95 / 22.27 / 0.17 | **71.02 / 14.08** |
| `faster_rcnn_R_50_C4_1x` | 123 / 16.9 MB | 71.32 / 67.39 | 660.63 / 456.52 | 14.25 | 160.16 | 174.41 / 5.73 | 1.41 / 105.21 / 0.24 | 281.42 / 3.55 |
| `faster_rcnn_R_50_C4_3x` | 123 / 16.8 MB | 71.21 / 67.04 | 683.57 / 462.97 | 14.28 | 155.60 | 169.87 / 5.89 | 1.55 / 102.15 / 0.24 | 273.88 / 3.65 |
| `faster_rcnn_R_101_C4_3x` | 225 / 16.8 MB | 40.99 / 39.36 | 685.61 / 457.73 | 24.65 | 154.90 | 179.56 / 5.57 | 1.53 / 86.14 / 0.23 | 267.84 / 3.73 |
| `faster_rcnn_R_50_DC5_1x` | 215 / 102 MB | 29.73 / 29.41 | 142.42 / 133.07 | 33.96 | 712.41 | 746.37 / 1.34 | 1.53 / 81.18 / 0.27 | 829.39 / 1.21 |
| `faster_rcnn_R_50_DC5_3x` | 215 / 102 MB | 29.73 / 29.44 | 142.41 / 133.16 | 33.95 | 713.03 | 747.00 / 1.34 | 1.52 / 73.64 / 0.25 | 822.25 / 1.22 |
| `faster_rcnn_R_101_DC5_3x` | 317 / 102 MB | 22.73 / 22.43 | 142.35 / 133.07 | 44.32 | 712.97 | 757.31 / 1.32 | 1.38 / 83.86 / 0.30 | 843.03 / 1.19 |

## 2. Kalos A1000 On-Board Performance Benchmarks (`bsnn_sample_internal` & C++ `faster_rcnn-a1000`)

| Model | S1 / S2 Mem | `bsnn_sample` S1 FPS (def / `-p 1`) | `bsnn_sample` S2 FPS (def / `-p 1`) | C++ S1 (ms) | C++ S2 (ms) | C++ Total NPU (ms / FPS) | Prep / Bridge / Post (ms) | C++ E2E (ms / FPS) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 0.17 GB / 16.62 MB | 37.15 / 28.07 | 402.32 / 294.39 | 35.84 | 3.04 | **38.94 / 25.68** | 8.31 / 51.97 / 0.84 | **100.52 / 9.95** |
| `faster_rcnn_R_50_FPN_3x` | 0.17 GB / 16.62 MB | 37.17 / 27.86 | 460.02 / 289.91 | 35.75 | 3.05 | **38.79 / 25.78** | 8.30 / 45.80 / 0.84 | **93.91 / 10.65** |
| `faster_rcnn_R_101_FPN_3x` | 0.26 GB / 16.62 MB | 23.40 / 19.03 | 497.66 / 301.50 | 53.41 | 3.06 | **56.48 / 17.71** | 8.48 / 57.86 / 0.84 | **123.68 / 8.09** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 0.36 GB / 16.62 MB | 17.73 / 13.36 | 487.80 / 297.46 | 74.29 | 3.01 | **77.35 / 12.93** | 8.13 / 59.82 / 0.83 | **146.57 / 6.82** |
| `faster_rcnn_R_50_C4_1x` | 0.12 GB / 16.85 MB | 53.73 / 42.16 | 534.70 / 305.92 | 23.38 | 256.09 | 279.64 / 3.58 | 5.24 / 256.33 / 1.33 | 542.32 / 1.84 |
| `faster_rcnn_R_50_C4_3x` | 0.12 GB / 16.82 MB | 54.74 / 42.19 | 545.79 / 304.25 | 23.34 | 256.69 | 280.03 / 3.57 | 5.23 / 249.10 / 1.41 | 534.36 / 1.87 |
| `faster_rcnn_R_101_C4_3x` | 0.22 GB / 16.82 MB | 29.91 / 24.51 | 524.22 / 303.12 | 40.28 | 253.05 | 294.07 / 3.40 | 5.18 / 204.82 / 1.26 | 505.39 / 1.98 |
| `faster_rcnn_R_50_DC5_1x` | 0.21 GB / 0.10 GB | 24.59 / 18.65 | 101.54 / 77.03 | 52.80 | 1231.06 | 1283.87 / 0.78 | 5.29 / 219.64 / 1.52 | 1510.26 / 0.66 |
| `faster_rcnn_R_50_DC5_3x` | 0.21 GB / 0.10 GB | 25.18 / 18.76 | 101.11 / 78.16 | 52.58 | 1232.79 | 1285.37 / 0.78 | 5.21 / 194.20 / 1.49 | 1486.22 / 0.67 |
| `faster_rcnn_R_101_DC5_3x` | 0.31 GB / 0.10 GB | 18.40 / 14.02 | 99.14 / 78.76 | 69.88 | 1222.98 | 1293.71 / 0.77 | 5.25 / 222.61 / 1.47 | 1523.37 / 0.66 |

**NX-3000-D008-M PyBSNN Reference (`pybsnn_demo.py`, `bus.jpg`)**:
- `faster_rcnn_R_50_FPN_3x`: Stage1 `286.67 ms` + Stage2 `4.51 ms` = `291.18 ms (3.43 FPS)`, `4` detections (`person×3, bus×1`, exact parity with C++).
- `faster_rcnn_R_50_C4_3x`: Stage1 `73.46 ms` + Stage2 `308.83 ms` = `382.29 ms (2.62 FPS)`, `5` detections.
- `faster_rcnn_R_50_DC5_3x`: Stage1 `145.15 ms` + Stage2 `1281.78 ms` = `1426.93 ms (0.70 FPS)`, `5` detections.

## 3. Float ONNX vs. C1200 / A1000 INT8 COCO Metrics (200 Held-Out `val2017` Images)

Both NX-5000-D016-M and NX-3000-D008-M compile under BSTNNX `8.3.1` with identical quantization policies, producing identical Stage 301 output cosines (4 decimal places) and identical on-board INT8 COCO metrics (verified directly on NX-3000-D008-M hardware with `faster_rcnn-a1000 --eval-dir` across all FPN & C4 variants, matching NX-5000-D016-M to `0.00 pp`):

| Model | Official AP (`800×1333`) | Float mAP | Quant mAP (NX-5000-D016-M / NX-3000-D008-M) | ΔmAP | Float AP50 | Quant AP50 | Float AP75 | Quant AP75 | Float AR100 | Quant AR100 | Float F1@0.5 | Quant F1@0.5 | S1 / S2 Cosine |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 37.9 | 38.78 | **35.44** | **-3.34** | 57.10 | **52.42** | 42.20 | 39.32 | 45.42 | 42.67 | 58.61 | 52.22 | 0.9913 / 0.9994 |
| `faster_rcnn_R_50_FPN_3x` | 40.2 | 39.24 | **36.53** | **-2.71** | 57.50 | **53.05** | 43.57 | **39.95** | 47.16 | 44.65 | 58.25 | 53.22 | 0.9862 / 0.9996 |
| `faster_rcnn_R_101_FPN_3x` | 42.0 | 42.16 | **35.76** | -6.40 | 60.82 | 50.93 | 46.71 | 37.84 | 48.90 | 43.51 | 60.86 | 54.55 | 0.9802 / 0.9996 |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 43.0 | 42.58 | **37.25** | **-5.33** | 61.86 | **55.07** | 47.02 | 39.76 | 48.89 | 42.73 | 62.71 | **57.04** | 0.9531 / 0.9993 |
| `faster_rcnn_R_50_C4_1x` | 35.7 | 36.08 | 28.42 | -7.66 | 54.26 | 41.57 | 37.11 | 29.47 | 44.49 | 37.49 | 52.91 | 45.06 | 0.9764 / 0.9962 |
| `faster_rcnn_R_50_C4_3x` | 38.4 | 38.94 | 29.05 | -9.89 | 58.37 | 41.69 | 41.67 | 31.33 | 46.41 | 37.13 | 55.54 | 46.98 | 0.9545 / 0.9984 |
| `faster_rcnn_R_101_C4_3x` | 41.1 | 39.96 | 26.91 | -13.05 | 58.32 | 38.49 | 43.01 | 28.23 | 48.23 | 33.84 | 56.18 | 46.87 | 0.9675 / 0.9967 |
| `faster_rcnn_R_50_DC5_1x` | 37.3 | 35.32 | 26.62 | -8.70 | 54.64 | 42.04 | 36.94 | 27.98 | 44.44 | 34.63 | 54.56 | 44.94 | 0.9834 / 0.9962 |
| `faster_rcnn_R_50_DC5_3x` | 39.0 | 38.95 | 25.76 | -13.19 | 58.05 | 36.76 | 42.32 | 29.39 | 47.02 | 31.16 | 55.96 | 44.74 | 0.9704 / 0.9951 |
| `faster_rcnn_R_101_DC5_3x` | 40.6 | 39.21 | 30.79 | -8.42 | 59.06 | 44.58 | 40.97 | 33.46 | 47.11 | 38.31 | 56.26 | 47.45 | 0.9548 / 0.9950 |
