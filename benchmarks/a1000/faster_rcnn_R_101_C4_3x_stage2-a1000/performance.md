# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage2-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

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
| Latency (median) | **2.348 ms** (rounds: 2.352, 2.347, 2.348 ms, 50 inferences per round) |
| Equivalent rate | **425.95 FPS** |
| Probe latency | 2.349 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 2081 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **41.915 ms / 23.86 FPS** |
| Model UID | `0x03d13c62` |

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
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin` | 120 | `4acea1f048b672361b40962e26cee9e3e3963fe2dec7686b4ab7b795498d9bac` |
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin.txt` | 1,895 | `aaf2ca43d635a2f73508b3462fd2c3458133f57203cbe6ca1f7cd9a0a1ddc381` |
| `faster_rcnn_R_101_C4_3x_stage2.meta` | 8,837 | `75dfd185f65e5d4d6ffc8f5ceb2471cbadb00517df4baacc79fa11072cd97fa6` |
| `faster_rcnn_R_101_C4_3x_stage2.sdag.bin` | 10,752 | `5b14c2b6ea93f3055c580314ccc9e5d6691e1a451a9fda846efa07c63ee60377` |
| `weights.bin` | 15,985,920 | `b2eb37b2b19963ab7d392e911b203e85990e6644cbe633b4802bfa97b9c6679f` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000
```
