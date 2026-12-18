# faster_rcnn · `faster_rcnn_R_50_DC5_1x_stage1-c1200`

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
| Latency (median) | **33.744 ms** (rounds: 33.754, 33.744, 33.744 ms, 20 inferences per round) |
| Equivalent rate | **29.63 FPS** |
| Probe latency | 33.736 ms |
| NPU memory | 218.3 MiB (weights 59.0 MiB, internal 154.9 MiB, I/O 4.4 MiB) |
| Stability | 147 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_DC5_1x` (each package once) | **40.842 ms / 24.48 FPS** |
| Model UID | `0x2ceba9e2` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 2048 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_DC5_1x_stage1.ModelGraph.bin` | 264 | `191a6d71b45128ea1246b675e306907edd6f6d2d032f2035035613d553c0ef37` |
| `faster_rcnn_R_50_DC5_1x_stage1.ModelGraph.bin.txt` | 4,454 | `38697dbc2d9a3430d95fa4c41aab1d652f153ef31da955ceeef0043662bd274d` |
| `faster_rcnn_R_50_DC5_1x_stage1.meta` | 4,016 | `ebdce948ce21253cc90201bc3bd61ab3042ab9adb939910f3f6302b62c5222f4` |
| `faster_rcnn_R_50_DC5_1x_stage1.sdag.bin` | 36,352 | `9c85f0060f85fb2776244a7a14586d7a834ce8cfcfe0d041798013e5126ac84b` |
| `weights.bin` | 61,825,664 | `5212bca662f7a324a80c34f675268f0432ea7bf6a48c6f9b3d0c1a5342bb5ead` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200
```
