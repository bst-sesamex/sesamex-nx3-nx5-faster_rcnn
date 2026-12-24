# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

## Test environment

| Item | Value |
|---|---|
| Board | NX-5000-D016-M |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-24 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **44.043 ms** (rounds: 44.064, 44.043, 44.041 ms, 20 inferences per round) |
| Equivalent rate | **22.71 FPS** |
| NPU memory | 365.0 MiB (weights 89.9 MiB, internal 264.6 MiB, I/O 10.5 MiB) |
| Stability | 113 inferences in 5.03 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **45.707 ms / 21.88 FPS** |
| Model UID | `0x7ab6dcc4` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 256 × 160 × 160 × 1 | INT8 | DWH |
| out 1 | 256 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 256 × 40 × 40 × 1 | INT8 | DWH |
| out 3 | 256 × 20 × 20 × 1 | INT8 | DWH |
| out 4 | 3 × 160 × 160 × 1 | INT8 | DWH |
| out 5 | 3 × 80 × 80 × 1 | INT8 | DWH |
| out 6 | 3 × 40 × 40 × 1 | INT8 | DWH |
| out 7 | 3 × 20 × 20 × 1 | INT8 | DWH |
| out 8 | 3 × 10 × 10 × 1 | INT8 | DWH |
| out 9 | 12 × 160 × 160 × 1 | INT8 | DWH |
| out 10 | 12 × 80 × 80 × 1 | INT8 | DWH |
| out 11 | 12 × 40 × 40 × 1 | INT8 | DWH |
| out 12 | 12 × 20 × 20 × 1 | INT8 | DWH |
| out 13 | 12 × 10 × 10 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin` | 608 | `8da0b324f3cd8d7791919d6fad5aa9702cd5240399aeac5ab79a93ba2f56f1a8` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin.txt` | 10,617 | `b4597c78550f5d3c0acef3c8a30fcaecd7612be5dc2ca88709e36caf70e32dd3` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.meta` | 10,072 | `cdc1b65e82484ae19f0737ae79931741462d3bbb68aca5a783b1f4f2753d7ed8` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.sdag.bin` | 64,256 | `95d3b212ed56408669baae11290a69a926c2b341f67fed7445f7a0b43c51f6d5` |
| `weights.bin` | 94,273,472 | `f3f01faab6cd80247716e41c09eebaa14652b5f5dc0dfb1d1ddcc2a4a058c77f` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200
```
