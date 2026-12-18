# faster_rcnn · `faster_rcnn_R_50_C4_3x_stage2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_3x`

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
| Latency (median) | **2.394 ms** (rounds: 2.399, 2.393, 2.394 ms, 50 inferences per round) |
| Equivalent rate | **417.73 FPS** |
| Probe latency | 2.400 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 2042 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_3x` (each package once) | **25.084 ms / 39.87 FPS** |
| Model UID | `0x37b7a50c` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_3x_stage2.ModelGraph.bin` | 120 | `34fbf7418725ace0f8f15302b0a43ab6bff9ca478d8e3411dfa57da99132cafb` |
| `faster_rcnn_R_50_C4_3x_stage2.ModelGraph.bin.txt` | 1,895 | `15e09ef3f7f5626a3c248190b61990f02d9dd4a181d81b455361f6ad40ce60be` |
| `faster_rcnn_R_50_C4_3x_stage2.meta` | 8,924 | `7e203692296c67f71bc4af5081916a5b17fb623aa7e9165a814caf248954b937` |
| `faster_rcnn_R_50_C4_3x_stage2.sdag.bin` | 10,752 | `6cddb96791526ca8c9b9ba255d60051f1c298aa45e08db2940251e99a2f2b1fb` |
| `weights.bin` | 15,985,920 | `66799f1a2f1c251a82e165d3184e0810340d705881e260691352d340c31b4904` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000
```
