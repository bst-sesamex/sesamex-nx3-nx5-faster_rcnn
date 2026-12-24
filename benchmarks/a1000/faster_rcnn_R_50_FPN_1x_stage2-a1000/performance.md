# faster_rcnn · `faster_rcnn_R_50_FPN_1x_stage2-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_FPN_1x`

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
| Latency (median) | **2.752 ms** (rounds: 2.755, 2.752, 2.748 ms, 50 inferences per round) |
| Equivalent rate | **363.34 FPS** |
| NPU memory | 16.6 MiB (weights 13.7 MiB, internal 1.7 MiB, I/O 1.2 MiB) |
| Stability | 1636 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_FPN_1x` (each package once) | **38.277 ms / 26.13 FPS** |
| Model UID | `0x43f60577` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 3136 × 10 × 10 × 1 | INT8 | DWH |
| in 1 | 3136 × 10 × 10 × 1 | INT8 | DWH |
| in 2 | 3136 × 10 × 10 × 1 | INT8 | DWH |
| in 3 | 3136 × 10 × 10 × 1 | INT8 | DWH |
| out 0 | 81 × 10 × 10 × 1 | INT8 | DWH |
| out 1 | 320 × 10 × 10 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_FPN_1x_stage2.ModelGraph.bin` | 104 | `abb5b79762d618ae73a2bf83a6fbf217e4893bb0cb54339ca80411ca30c97b5d` |
| `faster_rcnn_R_50_FPN_1x_stage2.ModelGraph.bin.txt` | 1,574 | `bc54141dc1c58134574a044f05689fb2f74403565a4d752336226ee32302f79c` |
| `faster_rcnn_R_50_FPN_1x_stage2.meta` | 10,458 | `486831277162c8b9a2082f42a11892d8fc07ee4fe0f92bf8df986993ab8ad620` |
| `faster_rcnn_R_50_FPN_1x_stage2.sdag.bin` | 8,960 | `c6d46b5d1f154cc883f318197db21881bb634f45a13f337eb7cd760dc68d59e0` |
| `weights.bin` | 14,367,936 | `d2aa5ff0769f03990c40dbc7ee8f221cddfe22977f7ffcb2500b8170e792f721` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000
```
