# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage2-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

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
| Latency (median) | **2.480 ms** (rounds: 2.485, 2.479, 2.480 ms, 50 inferences per round) |
| Equivalent rate | **403.25 FPS** |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 1971 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **43.458 ms / 23.01 FPS** |
| Model UID | `0xde8554a9` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin` | 120 | `34fbf7418725ace0f8f15302b0a43ab6bff9ca478d8e3411dfa57da99132cafb` |
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin.txt` | 1,895 | `15e09ef3f7f5626a3c248190b61990f02d9dd4a181d81b455361f6ad40ce60be` |
| `faster_rcnn_R_101_C4_3x_stage2.meta` | 2,139 | `dcf00ec85434eac2a2a1675895012fd0210231ce7b00b0a0a707edd913ec4d5a` |
| `faster_rcnn_R_101_C4_3x_stage2.sdag.bin` | 10,752 | `d897ca8bb69697fbd685d9fab97e1f4b572df7ed34ae30efd73d8955e80d45ee` |
| `weights.bin` | 15,985,920 | `73d00f93a1abe289b061eeac41d32223df84019fac9013bc65eb23923589f253` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000
```
