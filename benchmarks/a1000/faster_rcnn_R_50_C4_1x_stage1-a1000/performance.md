# faster_rcnn · `faster_rcnn_R_50_C4_1x_stage1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_1x`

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
| Latency (median) | **22.855 ms** (rounds: 22.856, 22.846, 22.855 ms, 20 inferences per round) |
| Equivalent rate | **43.75 FPS** |
| Probe latency | 22.851 ms |
| NPU memory | 123.0 MiB (weights 17.4 MiB, internal 102.7 MiB, I/O 2.9 MiB) |
| Stability | 217 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_C4_1x` (each package once) | **25.271 ms / 39.57 FPS** |
| Model UID | `0x101854cf` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_1x_stage1.ModelGraph.bin` | 200 | `e6c39fb045037e6f24e6581c17cfcaaacba0a3d50618b00aa3ec5f04a2a2f349` |
| `faster_rcnn_R_50_C4_1x_stage1.ModelGraph.bin.txt` | 3,309 | `b41dcb94ae0c50c858770c08a62b49b8124d93a4e353fa6a5f89197dca84a5e4` |
| `faster_rcnn_R_50_C4_1x_stage1.meta` | 4,021 | `7e96df66d30a0be0bc97308489ee582673f82d157aca714e6b14ea344f611cfa` |
| `faster_rcnn_R_50_C4_1x_stage1.sdag.bin` | 20,224 | `616a519d344567ff7092a937faf5f190bcb8064fd48cb903a04b5d0e467af4aa` |
| `weights.bin` | 18,293,376 | `05e71ea9321c508585336f824f3146875da4484448abd838a3eeace08c14fcc4` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000
```
