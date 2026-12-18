# faster_rcnn · `faster_rcnn_R_101_DC5_3x_stage1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_DC5_3x`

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
| Latency (median) | **44.130 ms** (rounds: 44.127, 44.130, 44.133 ms, 20 inferences per round) |
| Equivalent rate | **22.66 FPS** |
| Probe latency | 44.130 ms |
| NPU memory | 316.5 MiB (weights 77.5 MiB, internal 234.6 MiB, I/O 4.4 MiB) |
| Stability | 113 inferences in 5.02 s, 0 failures |
| `faster_rcnn_R_101_DC5_3x` (each package once) | **51.238 ms / 19.52 FPS** |
| Model UID | `0xa33b78cb` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 2048 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_DC5_3x_stage1.ModelGraph.bin` | 536 | `b8c2318928ffaebf99c8ab2dcff83f453f3627e8e30b89d030bace223315d256` |
| `faster_rcnn_R_101_DC5_3x_stage1.ModelGraph.bin.txt` | 9,282 | `974a2d37c401b3951d5afed55f42f59d8dd19cdf43064e9e303b1262d4a5d9f7` |
| `faster_rcnn_R_101_DC5_3x_stage1.meta` | 4,017 | `e2b941a49b8091b2411524855c22699c53249baabadd9080cf73ea0fefdf9ef6` |
| `faster_rcnn_R_101_DC5_3x_stage1.sdag.bin` | 62,464 | `d40fe44b5e24bf55b1b4fdd7dc3558f9bfbcc30b834af8028d64f0bfc8fcc780` |
| `weights.bin` | 81,252,992 | `1afe19e0ebf5f2e329b2a0e56fb2a5ae5b02398b6886f21cb3b190a2b2fee116` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200
```
