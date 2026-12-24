# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

## Test environment

| Item | Value |
|---|---|
| Board | NX-3000-D008-M |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-24 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **74.147 ms** (rounds: 74.148, 74.140, 74.147 ms, 20 inferences per round) |
| Equivalent rate | **13.49 FPS** |
| NPU memory | 364.4 MiB (weights 89.9 MiB, internal 264.0 MiB, I/O 10.5 MiB) |
| Stability | 67 inferences in 5.02 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **76.897 ms / 13.00 FPS** |
| Model UID | `0x77da1c0a` |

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

Directory `model/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin` | 608 | `8da0b324f3cd8d7791919d6fad5aa9702cd5240399aeac5ab79a93ba2f56f1a8` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin.txt` | 10,617 | `b4597c78550f5d3c0acef3c8a30fcaecd7612be5dc2ca88709e36caf70e32dd3` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.meta` | 10,074 | `2a446d81041f83b04be87e8dbf134606baebc7481afff22c9938894555ed26b9` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.sdag.bin` | 64,256 | `4323436447478c1a2ed0f44ce8d1a56cdec6a6bb720781632b006439064aa753` |
| `weights.bin` | 94,273,472 | `d64da9937645d6f44b9e8ccaef8df8e65859520b8d340ce0c5088df2b9947757` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000
```
