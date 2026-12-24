# faster_rcnn · `faster_rcnn_R_50_FPN_3x_stage1-c1200`

NX-5000-D016-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_FPN_3x`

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
| Latency (median) | **20.735 ms** (rounds: 20.738, 20.735, 20.733 ms, 20 inferences per round) |
| Equivalent rate | **48.23 FPS** |
| NPU memory | 169.3 MiB (weights 28.9 MiB, internal 129.9 MiB, I/O 10.5 MiB) |
| Stability | 236 inferences in 5.00 s, 0 failures |
| `faster_rcnn_R_50_FPN_3x` (each package once) | **22.399 ms / 44.64 FPS** |
| Model UID | `0x53746388` |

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

Directory `model/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_FPN_3x_stage1.ModelGraph.bin` | 312 | `324d94815365fcd9b3d15ed606feaccf79ae683b19e33abfa63f811ca8b0132f` |
| `faster_rcnn_R_50_FPN_3x_stage1.ModelGraph.bin.txt` | 5,355 | `accbb2dfe67bb100ee1a5a423bb19386773dadad12d4825d74eb9d1d58df9623` |
| `faster_rcnn_R_50_FPN_3x_stage1.meta` | 10,061 | `ed48d4fae4da938a5d40c068bccd973416635094e488e8390b7e858a43137db2` |
| `faster_rcnn_R_50_FPN_3x_stage1.sdag.bin` | 32,000 | `52076eb5507a74fea6de32e501c1aa9ec845266197a81293ede6cebbb67948b4` |
| `weights.bin` | 30,256,064 | `89fa2084887938412d6b73578d37387b055cb0871f770dd3b9bd743257287279` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200
```
