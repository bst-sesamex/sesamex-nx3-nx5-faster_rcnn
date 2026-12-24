# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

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
| Latency (median) | **1.664 ms** (rounds: 1.664, 1.658, 1.671 ms, 50 inferences per round) |
| Equivalent rate | **601.04 FPS** |
| NPU memory | 16.6 MiB (weights 13.7 MiB, internal 1.7 MiB, I/O 1.2 MiB) |
| Stability | 2741 inferences in 5.00 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **45.707 ms / 21.88 FPS** |
| Model UID | `0x83a37b6e` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 12544 × 10 × 10 × 1 | INT8 | DWH |
| out 0 | 81 × 10 × 10 × 1 | INT8 | DWH |
| out 1 | 320 × 10 × 10 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.ModelGraph.bin` | 80 | `b88dc90969f6e5a3b8dca7f4169d9f1b264bd90148e795e7c1ecb86efa9e88b6` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.ModelGraph.bin.txt` | 1,193 | `f538e57d9b52d91c3763d844cefc582bae9956fdded458a2d6bf934faa872cfd` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.meta` | 8,593 | `201bfc2e87074748831d56a7f862dbd3594fcb291e5b5bef6d67446f2b161d48` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.sdag.bin` | 7,936 | `ee3f477e28ae5028a4511bbd292c0b287152e0001444411f8aa1a7725c79292b` |
| `weights.bin` | 14,367,936 | `aa5222de6cf2887fd9734651c74c9c5e8a8cabe0d797eb8c64fd83c93a8d6ed3` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200
```
