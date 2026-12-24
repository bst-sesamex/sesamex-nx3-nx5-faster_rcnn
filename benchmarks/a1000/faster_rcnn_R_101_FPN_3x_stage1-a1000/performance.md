# faster_rcnn · `faster_rcnn_R_101_FPN_3x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_FPN_3x`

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
| Latency (median) | **52.761 ms** (rounds: 52.761, 52.744, 52.776 ms, 20 inferences per round) |
| Equivalent rate | **18.95 FPS** |
| NPU memory | 267.3 MiB (weights 47.4 MiB, internal 209.4 MiB, I/O 10.5 MiB) |
| Stability | 94 inferences in 5.03 s, 0 failures |
| `faster_rcnn_R_101_FPN_3x` (each package once) | **55.514 ms / 18.01 FPS** |
| Model UID | `0x8e45b035` |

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

Directory `model/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin` | 568 | `4c0d85a2acaf1b860b3ea32a478b672777c3b82c33c8cfae7e4163d5a013ac72` |
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin.txt` | 9,891 | `fabf1a0eccbc43bc280d0384596c2dd1485db9665dda737e07fd47ca75a2634b` |
| `faster_rcnn_R_101_FPN_3x_stage1.meta` | 10,062 | `01af22a98afb18dab6d040e5e7c4d94da2cef481201e1a56268651cdf0381506` |
| `faster_rcnn_R_101_FPN_3x_stage1.sdag.bin` | 57,088 | `1f0eb1ab12901ef600a31bcd79694557a29f4aff2f9a9b6f692aaadbeeb17a9f` |
| `weights.bin` | 49,683,392 | `cdfa6eef23a4d60ed6caa53210fd95515acaa14fa56c13ac5c83eac079be512c` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000
```
