# faster_rcnn · `faster_rcnn_R_101_DC5_3x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_DC5_3x`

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
| Latency (median) | **70.468 ms** (rounds: 70.464, 70.469, 70.468 ms, 20 inferences per round) |
| Equivalent rate | **14.19 FPS** |
| NPU memory | 315.2 MiB (weights 77.5 MiB, internal 233.3 MiB, I/O 4.4 MiB) |
| Stability | 71 inferences in 5.04 s, 0 failures |
| `faster_rcnn_R_101_DC5_3x` (each package once) | **82.624 ms / 12.10 FPS** |
| Model UID | `0xc0d0d83` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 2048 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_DC5_3x_stage1.ModelGraph.bin` | 536 | `b8c2318928ffaebf99c8ab2dcff83f453f3627e8e30b89d030bace223315d256` |
| `faster_rcnn_R_101_DC5_3x_stage1.ModelGraph.bin.txt` | 9,282 | `974a2d37c401b3951d5afed55f42f59d8dd19cdf43064e9e303b1262d4a5d9f7` |
| `faster_rcnn_R_101_DC5_3x_stage1.meta` | 3,995 | `3e85fd6f14dd148cfeff7e0450ce69fecf8facc6e722ab6ea684bd9e9e3fa944` |
| `faster_rcnn_R_101_DC5_3x_stage1.sdag.bin` | 69,888 | `33397214d7c2aec6fdc9216188506bf2fd69cc8983509da79c3a7edd6af1a225` |
| `weights.bin` | 81,252,992 | `282adf3bc8f92e949fcfc039dce0b3bc894f78dccbb93870a2aa9f8b7cc8c9e7` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000
```
