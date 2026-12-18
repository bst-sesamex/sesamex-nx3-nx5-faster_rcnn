# faster_rcnn · `faster_rcnn_R_101_FPN_3x_stage1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_FPN_3x`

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
| Latency (median) | **31.157 ms** (rounds: 31.157, 31.152, 31.160 ms, 20 inferences per round) |
| Equivalent rate | **32.10 FPS** |
| Probe latency | 31.147 ms |
| NPU memory | 267.3 MiB (weights 47.4 MiB, internal 209.4 MiB, I/O 10.5 MiB) |
| Stability | 159 inferences in 5.03 s, 0 failures |
| `faster_rcnn_R_101_FPN_3x` (each package once) | **32.819 ms / 30.47 FPS** |
| Model UID | `0x1c0f19a2` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 256 × 160 × 160 × 1 | INT8 | DWH |
| out 1 | 256 × 80 × 80 × 1 | INT8 | DWH |
| out 2 | 256 × 40 × 40 × 1 | INT8 | DWH |
| out 3 | 256 × 20 × 20 × 1 | INT8 | DWH |
| out 4 | 3 × 160 × 160 × 1 | INT8 | DWH |
| out 5 | 3 × 80 × 80 × 1 | INT8 | DWH |
| out 6 | 3 × 40 × 40 × 1 | INT8 | DWH |
| out 7 | 3 × 20 × 20 × 1 | INT8 | DWH |
| out 8 | 3 × 10 × 10 × 1 | INT8 | DWH |
| out 9 | 12 × 160 × 160 × 1 | INT8 | DWH |
| out 10 | 12 × 80 × 80 × 1 | INT8 | DWH |
| out 11 | 12 × 40 × 40 × 1 | INT8 | DWH |
| out 12 | 12 × 20 × 20 × 1 | INT8 | DWH |
| out 13 | 12 × 10 × 10 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin` | 584 | `1298b62f7c19c637295d276ef21687a4ac7a7a2d9b5fae909d5789e636f34951` |
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin.txt` | 10,183 | `6ac9ae05e8b5678b9d6440c3782967d1f628b37eaeb7226fa969af9013ee2b24` |
| `faster_rcnn_R_101_FPN_3x_stage1.meta` | 10,066 | `2d75dcdfdce568748b994cd346b9046b83c8b7d5148476c77f57f3894287722a` |
| `faster_rcnn_R_101_FPN_3x_stage1.sdag.bin` | 58,112 | `a7bd2ce83ab9934bd766dd31cbb4566cd498f37d1b81035763e3bd8092a88595` |
| `weights.bin` | 49,683,392 | `31130c84c3eef7e606b002678624bd42803abaeb43b84a7f0e9b9f2e19aae394` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200
```
