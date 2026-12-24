# faster_rcnn · `faster_rcnn_R_101_FPN_3x_stage1-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_101_FPN_3x`

## Test environment

| Item | Value |
|---|---|
| Board | NX-5000-D016-M |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-24 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **31.012 ms** (rounds: 31.039, 31.012, 31.010 ms, 20 inferences per round) |
| Equivalent rate | **32.25 FPS** |
| NPU memory | 267.3 MiB (weights 47.4 MiB, internal 209.4 MiB, I/O 10.5 MiB) |
| Stability | 159 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_101_FPN_3x` (each package once) | **32.663 ms / 30.62 FPS** |
| Model UID | `0xdf522104` |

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
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin` | 568 | `4c0d85a2acaf1b860b3ea32a478b672777c3b82c33c8cfae7e4163d5a013ac72` |
| `faster_rcnn_R_101_FPN_3x_stage1.ModelGraph.bin.txt` | 9,891 | `fabf1a0eccbc43bc280d0384596c2dd1485db9665dda737e07fd47ca75a2634b` |
| `faster_rcnn_R_101_FPN_3x_stage1.meta` | 10,060 | `56b540f579d9dd95417726c781ee1501ef9b105af6b8244bc9075df8ef66c07a` |
| `faster_rcnn_R_101_FPN_3x_stage1.sdag.bin` | 57,088 | `42eab5b56f2889124c6b18b9c6b6f3c0c24845ca820791048906010200d9bb51` |
| `weights.bin` | 49,683,392 | `35bded08f014391390d7d80dc35a1e0ab330ec20e935204fde05b60daa01f6a8` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200
```
