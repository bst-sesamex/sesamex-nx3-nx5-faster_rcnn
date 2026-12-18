# faster_rcnn · `faster_rcnn_R_50_DC5_1x_stage2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_DC5_1x`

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
| Latency (median) | **11.607 ms** (rounds: 11.603, 11.607, 11.607 ms, 50 inferences per round) |
| Equivalent rate | **86.16 FPS** |
| Probe latency | 11.613 ms |
| NPU memory | 100.0 MiB (weights 99.5 MiB, internal 0.4 MiB, I/O 0.1 MiB) |
| Stability | 430 inferences in 5.01 s, 0 failures |
| `faster_rcnn_R_50_DC5_1x` (each package once) | **63.259 ms / 15.81 FPS** |
| Model UID | `0x93212616` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 2048 × 7 × 7 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_DC5_1x_stage2.ModelGraph.bin` | 80 | `0ff266d984e708ca74ede5df333eb1d298b3ebdbae702f9ac3ffdfe0060e35b8` |
| `faster_rcnn_R_50_DC5_1x_stage2.ModelGraph.bin.txt` | 1,193 | `cdd4f74dcc76849a074db033729e5b4afc18d929ea7612ae61c972d52287ad94` |
| `faster_rcnn_R_50_DC5_1x_stage2.meta` | 8,946 | `7fe7dd752b30a2802593b6cf0a894d6464199779158b1957612a9bc29e4bd9f9` |
| `faster_rcnn_R_50_DC5_1x_stage2.sdag.bin` | 33,536 | `100b23e2cbd7fbda5e39c02087f043ebd18defd02d861a0fb01e7d5b02b5d247` |
| `weights.bin` | 104,320,448 | `4d31615a67189e3663f751436916abb93c15913fead934e84f8dd20f10dd713c` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000
```
