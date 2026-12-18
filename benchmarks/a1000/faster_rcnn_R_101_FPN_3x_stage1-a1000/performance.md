# faster_rcnn · `faster_rcnn_R_101_FPN_3x_stage1-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_FPN_3x`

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
| Latency (median) | **51.426 ms** (rounds: 51.526, 51.426, 51.243 ms, 20 inferences per round) |
| Equivalent rate | **19.45 FPS** |
| Probe latency | 51.294 ms |
| NPU memory | 267.3 MiB (weights 47.4 MiB, internal 209.4 MiB, I/O 10.5 MiB) |
| Stability | 97 inferences in 5.04 s, 0 failures |
| `faster_rcnn_R_101_FPN_3x` (each package once) | **54.103 ms / 18.48 FPS** |
| Model UID | `0xc3b67fe6` |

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

Directory `model/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin` | 584 | `1298b62f7c19c637295d276ef21687a4ac7a7a2d9b5fae909d5789e636f34951` |
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin.txt` | 10,183 | `6ac9ae05e8b5678b9d6440c3782967d1f628b37eaeb7226fa969af9013ee2b24` |
| `faster_rcnn_R_101_FPN_3x_stage1.meta` | 10,069 | `338c906741ce96215c3565b5111c93349926d3cdbb4be60a557ffaff82fc4d9f` |
| `faster_rcnn_R_101_FPN_3x_stage1.sdag.bin` | 58,112 | `0709f199003cb207dbdc48390e27aa90d51475cf72e9e43df58ed90bb00d8d04` |
| `weights.bin` | 49,683,392 | `a1868da3d81424c0c63535aba4ed33a2ffc28d66bcbb79d18874d793fa711930` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000
```
