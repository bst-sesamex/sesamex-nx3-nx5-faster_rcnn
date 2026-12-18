# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **39.567 ms** (rounds: 39.575, 39.567, 39.563 ms, 20 inferences per round) |
| Equivalent rate | **25.27 FPS** |
| Probe latency | 39.597 ms |
| NPU memory | 221.3 MiB (weights 36.0 MiB, internal 182.4 MiB, I/O 2.9 MiB) |
| Stability | 126 inferences in 5.04 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **41.915 ms / 23.86 FPS** |
| Model UID | `0xe531d5cb` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_C4_3x_stage1.ModelGraph.bin` | 472 | `2842e7e0a0126d9323d73aced3bf904891947adac8ebf0158010d9c108510656` |
| `faster_rcnn_R_101_C4_3x_stage1.ModelGraph.bin.txt` | 8,137 | `a0e90ad39715e196f3b267bf2f89c8113192edbeacecd48b0986c26e1687d044` |
| `faster_rcnn_R_101_C4_3x_stage1.meta` | 4,017 | `0c473b5b716a695fbe9e31f2600d710887539fb210c262a082f26d668d8241b8` |
| `faster_rcnn_R_101_C4_3x_stage1.sdag.bin` | 46,336 | `0233a1f8fa7dfbe96e218c87fa960db5362131471da068a1c24a693faf186069` |
| `weights.bin` | 37,720,704 | `289b668139ed4c9c210b9673d2512ffacad962579dcf6bc9394b5808b0753a74` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000
```
