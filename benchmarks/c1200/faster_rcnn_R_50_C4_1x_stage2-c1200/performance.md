# faster_rcnn · `faster_rcnn_R_50_C4_1x_stage2-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_1x`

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
| Latency (median) | **1.533 ms** (rounds: 1.541, 1.533, 1.532 ms, 50 inferences per round) |
| Equivalent rate | **652.38 FPS** |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 3196 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_1x` (each package once) | **15.624 ms / 64.00 FPS** |
| Model UID | `0x94c86f2c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin` | 120 | `34fbf7418725ace0f8f15302b0a43ab6bff9ca478d8e3411dfa57da99132cafb` |
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin.txt` | 1,895 | `15e09ef3f7f5626a3c248190b61990f02d9dd4a181d81b455361f6ad40ce60be` |
| `faster_rcnn_R_50_C4_1x_stage2.meta` | 2,137 | `6a9979b029b3b1fcb4e29311bf52fcd1e5a50f13f8071c43ef8803938c5adc38` |
| `faster_rcnn_R_50_C4_1x_stage2.sdag.bin` | 10,752 | `ceee41e7dd5c51da76a85fc7a186c15d8d130deb09dfae2ba0bb2d524661d7ec` |
| `weights.bin` | 15,986,112 | `c6fce66788ec923233d83f2323c3671936ff8df909647783fc75c1a4777def37` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200
```
