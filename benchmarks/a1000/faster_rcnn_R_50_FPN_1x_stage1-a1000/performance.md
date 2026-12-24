# faster_rcnn · `faster_rcnn_R_50_FPN_1x_stage1-a1000`

NX-3000-D008-M · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_FPN_1x`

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
| Latency (median) | **35.525 ms** (rounds: 35.593, 35.524, 35.525 ms, 20 inferences per round) |
| Equivalent rate | **28.15 FPS** |
| NPU memory | 169.1 MiB (weights 28.9 MiB, internal 129.7 MiB, I/O 10.5 MiB) |
| Stability | 138 inferences in 5.01 s, 0 failures |
| `faster_rcnn_R_50_FPN_1x` (each package once) | **38.277 ms / 26.13 FPS** |
| Model UID | `0x8d717bbc` |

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

Directory `model/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `faster_rcnn_R_50_FPN_1x_stage1.ModelGraph.bin` | 312 | `23861cff7660280e956e4ae1af068182081df92cdd7998ab95edecaa03afdf85` |
| `faster_rcnn_R_50_FPN_1x_stage1.ModelGraph.bin.txt` | 5,355 | `13d269a56752bcb05f6b26f6d4d32419d879c7d875e4ee75e93f4b8e8dec9edf` |
| `faster_rcnn_R_50_FPN_1x_stage1.meta` | 10,069 | `263c6a486ee7d11a5ff1872ff2377640daf4e2fd5cd2c0064fbc68ef8dce6c5b` |
| `faster_rcnn_R_50_FPN_1x_stage1.sdag.bin` | 32,000 | `891026e0ffec94a0cab632d3b92105c25dcde59982db635a7531c319c240c9d4` |
| `weights.bin` | 30,256,064 | `79696379a6fd25e4a66031df0c5b0986f6be990c3a56c064af7001782283fc42` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000
```
