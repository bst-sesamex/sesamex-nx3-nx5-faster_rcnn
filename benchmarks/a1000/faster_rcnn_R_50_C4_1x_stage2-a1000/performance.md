# faster_rcnn · `faster_rcnn_R_50_C4_1x_stage2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_1x`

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
| Latency (median) | **2.416 ms** (rounds: 2.415, 2.416, 2.417 ms, 50 inferences per round) |
| Equivalent rate | **413.94 FPS** |
| Probe latency | 2.434 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 2021 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_1x` (each package once) | **25.271 ms / 39.57 FPS** |
| Model UID | `0xf6dde23b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin` | 136 | `ded4f2debe2ca62cf909d1e81e39dd163c5ad74d9ab1521040e463154cdc5a8e` |
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin.txt` | 2,185 | `c690a52322c566d270b4c2837685e5c824f76be7dd225c66a8a7e81406d8ab71` |
| `faster_rcnn_R_50_C4_1x_stage2.meta` | 8,884 | `d17239418ea0be6e3e7f3ff0097ad75f123b488f02d3315a45c4269b2ee05e91` |
| `faster_rcnn_R_50_C4_1x_stage2.sdag.bin` | 11,776 | `6cf960af0686351e66c85df48855149d7790d530cb4a4dc008555fc6fac88f99` |
| `weights.bin` | 15,985,920 | `a9fa11fb255e78945adbd2dedf14cf8075bd903619419fa8b5d3a287c9b0d07f` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000
```
