# faster_rcnn · `faster_rcnn_R_50_DC5_1x_stage2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_DC5_1x`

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
| Latency (median) | **7.098 ms** (rounds: 7.102, 7.098, 7.098 ms, 50 inferences per round) |
| Equivalent rate | **140.88 FPS** |
| Probe latency | 7.109 ms |
| NPU memory | 100.0 MiB (weights 99.5 MiB, internal 0.4 MiB, I/O 0.1 MiB) |
| Stability | 703 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_DC5_1x` (each package once) | **40.842 ms / 24.48 FPS** |
| Model UID | `0x0c6dccf6` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 2048 × 7 × 7 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_DC5_1x_stage2.ModelGraph.bin` | 112 | `3659eded1198172ea7f835d0f76bdea562c274db78c94aff5ba496994e0a65de` |
| `faster_rcnn_R_50_DC5_1x_stage2.ModelGraph.bin.txt` | 1,765 | `1cc73adf8099e976d3dcd53a5bd30791040719b169aaaefb95f6687c5faf61cf` |
| `faster_rcnn_R_50_DC5_1x_stage2.meta` | 8,944 | `d9f2b5b15ca92501e38859271bede475017fbaabd16adcb5ede6c16cbd2d1526` |
| `faster_rcnn_R_50_DC5_1x_stage2.sdag.bin` | 35,584 | `8348dc8317edfa42db60a8f96406b556ccda7e74c4d851a8ccd7b2a548f7b131` |
| `weights.bin` | 104,320,448 | `867f0975b6f4657a6f03fa26e0677def75bf32eeda24b010405b441e85cf2534` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200
```
