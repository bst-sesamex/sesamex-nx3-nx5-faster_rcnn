# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **24.500 ms** (rounds: 24.500, 24.498, 24.511 ms, 20 inferences per round) |
| Equivalent rate | **40.82 FPS** |
| Probe latency | 24.538 ms |
| NPU memory | 221.3 MiB (weights 36.0 MiB, internal 182.4 MiB, I/O 2.9 MiB) |
| Stability | 203 inferences in 5.02 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **26.039 ms / 38.40 FPS** |
| Model UID | `0x5c741c2c` |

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
| `faster_rcnn_R_101_C4_3x_stage1.meta` | 4,015 | `9f4a9a720d09b3aabefdd3a508805788dc62dab17902b289888cb14fceb530ad` |
| `faster_rcnn_R_101_C4_3x_stage1.sdag.bin` | 46,336 | `588dd894594c4a3ec6616fe35dcded5dacda905734fec066cc4f0202413f6f7c` |
| `weights.bin` | 37,720,704 | `8fc173adcf65793c19352154aeee665b34691085b6cd202aed5a02ef5a15e495` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200
```
