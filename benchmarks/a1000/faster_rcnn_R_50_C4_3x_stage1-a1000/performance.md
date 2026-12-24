# faster_rcnn · `faster_rcnn_R_50_C4_3x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_C4_3x`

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
| Latency (median) | **23.612 ms** (rounds: 23.619, 23.610, 23.612 ms, 20 inferences per round) |
| Equivalent rate | **42.35 FPS** |
| NPU memory | 123.0 MiB (weights 17.4 MiB, internal 102.7 MiB, I/O 2.9 MiB) |
| Stability | 209 inferences in 5.02 s, 0 failures |
| `faster_rcnn_R_50_C4_3x` (each package once) | **26.093 ms / 38.32 FPS** |
| Model UID | `0xb65af7a0` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_3x_stage1.ModelGraph.bin` | 200 | `e6c39fb045037e6f24e6581c17cfcaaacba0a3d50618b00aa3ec5f04a2a2f349` |
| `faster_rcnn_R_50_C4_3x_stage1.ModelGraph.bin.txt` | 3,309 | `b41dcb94ae0c50c858770c08a62b49b8124d93a4e353fa6a5f89197dca84a5e4` |
| `faster_rcnn_R_50_C4_3x_stage1.meta` | 3,989 | `23542f852a653eb561f9de2986c28f00c2d144125208e6ddf01ef7a419b7c326` |
| `faster_rcnn_R_50_C4_3x_stage1.sdag.bin` | 20,224 | `21c7641d4ef61ddefdccdad2c66e3fede4b19ec0ec356198ef03f9f693ccaeaf` |
| `weights.bin` | 18,293,376 | `863afec9362567508dd47b7c2c761731dce38e50d40f61f239a840f352a530d8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000
```
