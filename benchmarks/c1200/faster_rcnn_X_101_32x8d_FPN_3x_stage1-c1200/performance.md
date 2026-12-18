# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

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
| Latency (median) | **44.385 ms** (rounds: 44.385, 44.386, 44.380 ms, 20 inferences per round) |
| Equivalent rate | **22.53 FPS** |
| Probe latency | 44.347 ms |
| NPU memory | 367.3 MiB (weights 89.9 MiB, internal 266.9 MiB, I/O 10.5 MiB) |
| Stability | 112 inferences in 5.02 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **46.050 ms / 21.72 FPS** |
| Model UID | `0x82caef35` |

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
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin` | 608 | `98538d34c878cb135e61e86305b3ace5b9b89aad128c5ea3e5e871e168ffc5d0` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.ModelGraph.bin.txt` | 10,617 | `49fcb45e526b4ceeb5e79c8cebece1044d0442e0f475caf2f06af3435d6d752e` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.meta` | 10,076 | `1d6e2b6a2d9095052dfa848354676a02e45dcc1113702bb1daf64ffa77b6c970` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage1.sdag.bin` | 64,256 | `f606f72b24baab205734faa882af72e5f8f81e9b62993e1d009de332a541e93a` |
| `weights.bin` | 94,273,472 | `e676e0fedcd4f62902d3eec7edaaaaef644865d325fcdd0db317335f200a882c` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200
```
