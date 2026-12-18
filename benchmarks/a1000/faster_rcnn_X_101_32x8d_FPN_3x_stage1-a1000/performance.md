# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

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
| Latency (median) | **72.547 ms** (rounds: 72.621, 72.544, 72.547 ms, 20 inferences per round) |
| Equivalent rate | **13.78 FPS** |
| Probe latency | 72.559 ms |
| NPU memory | 366.8 MiB (weights 89.9 MiB, internal 266.4 MiB, I/O 10.5 MiB) |
| Stability | 69 inferences in 5.06 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **75.228 ms / 13.29 FPS** |
| Model UID | `0x7dca09e7` |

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
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin` | 608 | `98538d34c878cb135e61e86305b3ace5b9b89aad128c5ea3e5e871e168ffc5d0` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin.txt` | 10,617 | `49fcb45e526b4ceeb5e79c8cebece1044d0442e0f475caf2f06af3435d6d752e` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.meta` | 10,078 | `c50a64e443010b18b35ee35bd193f879dfb0c62acbd9befa05d501cdaf7670df` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.sdag.bin` | 64,256 | `69cab745e6eb2bc0db3a59b8f7427b3bbe501f7319aede981648219a91ddb56c` |
| `weights.bin` | 94,273,472 | `177f8243db6e1d731b3c2b65d462c7f9ca74077cf4670f85364102a029b8ca3e` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000
```
