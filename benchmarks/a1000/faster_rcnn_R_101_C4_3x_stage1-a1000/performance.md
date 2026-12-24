# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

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
| Latency (median) | **40.978 ms** (rounds: 40.988, 40.978, 40.978 ms, 20 inferences per round) |
| Equivalent rate | **24.40 FPS** |
| NPU memory | 221.3 MiB (weights 36.0 MiB, internal 182.4 MiB, I/O 2.9 MiB) |
| Stability | 121 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **43.458 ms / 23.01 FPS** |
| Model UID | `0x7a7b35eb` |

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
| `faster_rcnn_R_101_C4_3x_stage1.meta` | 3,991 | `7e7233e5af6f9288ad2fb4ea888068ac94d50eb0a844823199be443bee34034d` |
| `faster_rcnn_R_101_C4_3x_stage1.sdag.bin` | 46,336 | `e6e92c10808b96b30dd463ee929f6f182ffa2b3167fec3fb5383acdd1bdfc32e` |
| `weights.bin` | 37,720,704 | `2c515f385f6e51008f9b3f5b3bc9cf41d5084693b15e25f30a1d3544c689ce61` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000
```
