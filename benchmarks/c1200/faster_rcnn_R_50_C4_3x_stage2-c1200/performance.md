# faster_rcnn · `faster_rcnn_R_50_C4_3x_stage2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_3x`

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
| Latency (median) | **1.542 ms** (rounds: 1.542, 1.544, 1.534 ms, 50 inferences per round) |
| Equivalent rate | **648.42 FPS** |
| Probe latency | 1.550 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 3183 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_3x` (each package once) | **15.666 ms / 63.83 FPS** |
| Model UID | `0x199a68c5` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_3x_stage2.ModelGraph.bin` | 120 | `34fbf7418725ace0f8f15302b0a43ab6bff9ca478d8e3411dfa57da99132cafb` |
| `faster_rcnn_R_50_C4_3x_stage2.ModelGraph.bin.txt` | 1,895 | `15e09ef3f7f5626a3c248190b61990f02d9dd4a181d81b455361f6ad40ce60be` |
| `faster_rcnn_R_50_C4_3x_stage2.meta` | 8,922 | `eb9019c9f7beab21ea94133a0a28e251ecacd262e3feb498bdd7d6b9bcf2d328` |
| `faster_rcnn_R_50_C4_3x_stage2.sdag.bin` | 10,752 | `037132596f3d90f61d626e210d5041bbb6467af3de3c3ba3b1d50505f7363f46` |
| `weights.bin` | 15,986,112 | `596b5e20eb4bc0c20c2c716ceb1f420fb875a3e00b4c62db9dee6a458c8307e6` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200
```
