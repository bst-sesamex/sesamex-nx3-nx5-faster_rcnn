# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage1-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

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
| Latency (median) | **24.482 ms** (rounds: 24.527, 24.482, 24.472 ms, 20 inferences per round) |
| Equivalent rate | **40.85 FPS** |
| NPU memory | 221.3 MiB (weights 36.0 MiB, internal 182.4 MiB, I/O 2.9 MiB) |
| Stability | 203 inferences in 5.02 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **26.016 ms / 38.44 FPS** |
| Model UID | `0xc33efc0c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_C4_3x_stage1.ModelGraph.bin` | 472 | `2842e7e0a0126d9323d73aced3bf904891947adac8ebf0158010d9c108510656` |
| `faster_rcnn_R_101_C4_3x_stage1.ModelGraph.bin.txt` | 8,137 | `a0e90ad39715e196f3b267bf2f89c8113192edbeacecd48b0986c26e1687d044` |
| `faster_rcnn_R_101_C4_3x_stage1.meta` | 3,989 | `7caf16648308492b709303d6e7a8318bbe83c310a5992727182c3ded9daa876d` |
| `faster_rcnn_R_101_C4_3x_stage1.sdag.bin` | 46,336 | `12bfd6184826b402dbe330a6cb41134dff524ae2847db02b7b7ab5ec022d3730` |
| `weights.bin` | 37,720,704 | `6e1bb4537b42563d77c0dc62fa911b61ad15a3bbe255f2062acd627112e70468` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200
```
