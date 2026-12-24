# faster_rcnn · `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_X_101_32x8d_FPN_3x`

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
| Latency (median) | **2.750 ms** (rounds: 2.750, 2.750, 2.750 ms, 50 inferences per round) |
| Equivalent rate | **363.62 FPS** |
| NPU memory | 16.6 MiB (weights 13.7 MiB, internal 1.7 MiB, I/O 1.2 MiB) |
| Stability | 1638 inferences in 5.00 s, 0 failures |
| `faster_rcnn_X_101_32x8d_FPN_3x` (each package once) | **76.897 ms / 13.00 FPS** |
| Model UID | `0x3688c4a6` |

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

Directory `model/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.ModelGraph.bin` | 104 | `abb5b79762d618ae73a2bf83a6fbf217e4893bb0cb54339ca80411ca30c97b5d` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.ModelGraph.bin.txt` | 1,574 | `bc54141dc1c58134574a044f05689fb2f74403565a4d752336226ee32302f79c` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.meta` | 10,289 | `643f2e87e2bc2f31b438ed88dbccd361fe8fde6f5f4101d8a1dd1faa2905b627` |
| `faster_rcnn_X_101_32x8d_FPN_3x_stage2.sdag.bin` | 8,960 | `6109b75726a264d325022506caad3619eab631215140dbe2fe68c20c0de9cfd7` |
| `weights.bin` | 14,367,936 | `3ffde52cbd64dbe302f329c62ee1d62170cf04cb85db34ffead624f81aca0343` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000
```
