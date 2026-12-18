# faster_rcnn · `faster_rcnn_R_50_C4_3x_stage1-c1200`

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
| Latency (median) | **14.124 ms** (rounds: 14.130, 14.124, 14.120 ms, 50 inferences per round) |
| Equivalent rate | **70.80 FPS** |
| Probe latency | 14.136 ms |
| NPU memory | 123.0 MiB (weights 17.4 MiB, internal 102.7 MiB, I/O 2.9 MiB) |
| Stability | 349 inferences in 5.01 s, 0 failures |
| `faster_rcnn_R_50_C4_3x` (each package once) | **15.666 ms / 63.83 FPS** |
| Model UID | `0xbf735077` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 1024 × 40 × 40 × 1 | UINT8 | DWH |
| out 1 | 15 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 60 × 40 × 40 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_C4_3x_stage1.ModelGraph.bin` | 200 | `e6c39fb045037e6f24e6581c17cfcaaacba0a3d50618b00aa3ec5f04a2a2f349` |
| `faster_rcnn_R_50_C4_3x_stage1.ModelGraph.bin.txt` | 3,309 | `b41dcb94ae0c50c858770c08a62b49b8124d93a4e353fa6a5f89197dca84a5e4` |
| `faster_rcnn_R_50_C4_3x_stage1.meta` | 4,017 | `339cffbbd0b7f8e87328c4adc61f01b1fcc0b3ccb61f3ecf4f85b3198005d477` |
| `faster_rcnn_R_50_C4_3x_stage1.sdag.bin` | 20,224 | `8d55a55a0a4e97b0ec40ad6be9b727a91da7b39293521484b897090d44bb5946` |
| `weights.bin` | 18,293,376 | `a696eca8a59b3315b2a94ac2bb917f888ad32376074b98a75cfa3cf00f62047b` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200
```
