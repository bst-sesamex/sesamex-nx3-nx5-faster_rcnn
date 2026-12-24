# faster_rcnn · `faster_rcnn_R_50_C4_1x_stage2-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_1x`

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
| Latency (median) | **2.483 ms** (rounds: 2.485, 2.481, 2.483 ms, 50 inferences per round) |
| Equivalent rate | **402.76 FPS** |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 1971 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_1x` (each package once) | **26.084 ms / 38.34 FPS** |
| Model UID | `0xf2c530c4` |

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
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin` | 120 | `34fbf7418725ace0f8f15302b0a43ab6bff9ca478d8e3411dfa57da99132cafb` |
| `faster_rcnn_R_50_C4_1x_stage2.ModelGraph.bin.txt` | 1,895 | `15e09ef3f7f5626a3c248190b61990f02d9dd4a181d81b455361f6ad40ce60be` |
| `faster_rcnn_R_50_C4_1x_stage2.meta` | 2,139 | `1bcd4f30a642edd3307508574951f67651319e1633358932df7600d879ea54d9` |
| `faster_rcnn_R_50_C4_1x_stage2.sdag.bin` | 10,752 | `09af506afd69a1f364b36f8c63c10a278cba746f8992060e8ebec18a1b800481` |
| `weights.bin` | 15,985,920 | `16861e09164f45b1ea31ce7d217f3c67f0ea28d9d25d4c7d5723510e82c7920a` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000
```
