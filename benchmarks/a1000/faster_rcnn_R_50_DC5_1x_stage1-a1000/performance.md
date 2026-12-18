# faster_rcnn · `faster_rcnn_R_50_DC5_1x_stage1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_DC5_1x`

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
| Latency (median) | **51.652 ms** (rounds: 51.652, 51.648, 51.653 ms, 20 inferences per round) |
| Equivalent rate | **19.36 FPS** |
| Probe latency | 51.667 ms |
| NPU memory | 217.0 MiB (weights 59.0 MiB, internal 153.6 MiB, I/O 4.4 MiB) |
| Stability | 96 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_DC5_1x` (each package once) | **63.259 ms / 15.81 FPS** |
| Model UID | `0x786814c2` |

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
| `faster_rcnn_R_50_DC5_1x_stage1.meta` | 4,020 | `8966bac640636aaa7c2c1c16bdb4080ca44f467ea45553dc65f0920404c55f3e` |
| `faster_rcnn_R_50_DC5_1x_stage1.sdag.bin` | 43,776 | `ad553e5c82954a4ba5621892235f418e33750cd984d6029a19841c12513eb8ac` |
| `weights.bin` | 61,825,664 | `2b25577064cda1c95e2f719796702ba6971c2fef6d41d51171dec62f140c7fb8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000
```
