# faster_rcnn · `faster_rcnn_R_50_C4_1x_stage2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_1x`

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
| Latency (median) | **1.597 ms** (rounds: 1.592, 1.597, 1.599 ms, 50 inferences per round) |
| Equivalent rate | **626.06 FPS** |
| Probe latency | 1.587 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 3088 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_1x` (each package once) | **15.723 ms / 63.60 FPS** |
| Model UID | `0xd23c9f85` |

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
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin` | 136 | `ded4f2debe2ca62cf909d1e81e39dd163c5ad74d9ab1521040e463154cdc5a8e` |
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin.txt` | 2,185 | `c690a52322c566d270b4c2837685e5c824f76be7dd225c66a8a7e81406d8ab71` |
| `faster_rcnn_R_50_C4_1x_stage2.meta` | 8,882 | `e7d10dd72c9c9961bcfab48aa4051f0c947ea74923a1159df63e5c2ec7d3b1ea` |
| `faster_rcnn_R_50_C4_1x_stage2.sdag.bin` | 11,776 | `ba86795523a8809f088a85c4ea9a94de7f63280657f5ac211c03aa4026e359ee` |
| `weights.bin` | 15,986,112 | `b71d3471f96b43574b15c244e9d9d183603202cd0a67c871b1a025f6f0af994c` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200
```
