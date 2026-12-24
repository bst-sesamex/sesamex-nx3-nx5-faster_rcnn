# faster_rcnn · `faster_rcnn_R_101_DC5_3x_stage2-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_DC5_3x`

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
| Latency (median) | **7.084 ms** (rounds: 7.083, 7.084, 7.084 ms, 50 inferences per round) |
| Equivalent rate | **141.17 FPS** |
| NPU memory | 100.0 MiB (weights 99.5 MiB, internal 0.4 MiB, I/O 0.1 MiB) |
| Stability | 705 inferences in 5.01 s, 0 failures |
| `faster_rcnn_R_101_DC5_3x` (each package once) | **51.179 ms / 19.54 FPS** |
| Model UID | `0x1ecabdde` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 2048 × 7 × 7 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_DC5_3x_stage2.ModelGraph.bin` | 112 | `3659eded1198172ea7f835d0f76bdea562c274db78c94aff5ba496994e0a65de` |
| `faster_rcnn_R_101_DC5_3x_stage2.ModelGraph.bin.txt` | 1,765 | `1cc73adf8099e976d3dcd53a5bd30791040719b169aaaefb95f6687c5faf61cf` |
| `faster_rcnn_R_101_DC5_3x_stage2.meta` | 2,135 | `258ca7cfb589adf28dcf7c527fa3c9ba5e8d24308cbaa3eb5626b604c7ca680f` |
| `faster_rcnn_R_101_DC5_3x_stage2.sdag.bin` | 35,584 | `ef7700dc732d2271135045f10abcf380ba995773086c408fefdfb507f395acde` |
| `weights.bin` | 104,320,448 | `fc9edd73f1ddfb5dcf46081e8290cdca4f7748fafb21647b24cc862153228748` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200
```
