# faster_rcnn · `faster_rcnn_R_50_DC5_1x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_DC5_1x`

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
| Latency (median) | **53.096 ms** (rounds: 53.106, 53.094, 53.096 ms, 20 inferences per round) |
| Equivalent rate | **18.83 FPS** |
| NPU memory | 217.0 MiB (weights 59.0 MiB, internal 153.6 MiB, I/O 4.4 MiB) |
| Stability | 94 inferences in 5.03 s, 0 failures |
| `faster_rcnn_R_50_DC5_1x` (each package once) | **65.256 ms / 15.32 FPS** |
| Model UID | `0xa4fbb3df` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 2048 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_DC5_1x_stage1.ModelGraph.bin` | 264 | `191a6d71b45128ea1246b675e306907edd6f6d2d032f2035035613d553c0ef37` |
| `faster_rcnn_R_50_DC5_1x_stage1.ModelGraph.bin.txt` | 4,454 | `38697dbc2d9a3430d95fa4c41aab1d652f153ef31da955ceeef0043662bd274d` |
| `faster_rcnn_R_50_DC5_1x_stage1.meta` | 4,018 | `6aaae0535a3ce4d04e31722a648a15999f824ce0459898a9b9084a18a54f9bee` |
| `faster_rcnn_R_50_DC5_1x_stage1.sdag.bin` | 43,776 | `893423cfb0b38a9cb5b61df35544f5b33d5d0ed8b0cd314f321dc245909da882` |
| `weights.bin` | 61,825,664 | `77750b6175266c81bcaa5605507b886f9cc01dc09078eb04f6888c8d7bc37506` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000
```
