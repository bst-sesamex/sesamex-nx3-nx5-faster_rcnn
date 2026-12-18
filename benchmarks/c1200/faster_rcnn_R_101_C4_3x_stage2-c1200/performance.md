# faster_rcnn · `faster_rcnn_R_101_C4_3x_stage2-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_C4_3x`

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
| Latency (median) | **1.539 ms** (rounds: 1.545, 1.537, 1.539 ms, 50 inferences per round) |
| Equivalent rate | **649.87 FPS** |
| Probe latency | 1.546 ms |
| NPU memory | 16.8 MiB (weights 15.2 MiB, internal 1.4 MiB, I/O 0.2 MiB) |
| Stability | 3188 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_101_C4_3x` (each package once) | **26.039 ms / 38.40 FPS** |
| Model UID | `0x27282719` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 1024 × 14 × 14 × 1 | UINT8 | DWH |
| out 0 | 81 × 1 × 1 × 1 | INT8 | DWH |
| out 1 | 320 × 1 × 1 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin` | 120 | `4acea1f048b672361b40962e26cee9e3e3963fe2dec7686b4ab7b795498d9bac` |
| `faster_rcnn_R_101_C4_3x_stage2.ModelGraph.bin.txt` | 1,895 | `aaf2ca43d635a2f73508b3462fd2c3458133f57203cbe6ca1f7cd9a0a1ddc381` |
| `faster_rcnn_R_101_C4_3x_stage2.meta` | 8,836 | `eeab91627944eddc0229fb01717e81d6823a92c9b52897e361b5f0913cdeb1c7` |
| `faster_rcnn_R_101_C4_3x_stage2.sdag.bin` | 10,752 | `df97c9efcf95cee52f5d7d97a12544ac06ecd56d5085c2d088a8fc894298ea16` |
| `weights.bin` | 15,986,112 | `068fc02e18edc45133bfb95a52a93e226c84e87212fb3517c5c7b01d4ea95980` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200
```
