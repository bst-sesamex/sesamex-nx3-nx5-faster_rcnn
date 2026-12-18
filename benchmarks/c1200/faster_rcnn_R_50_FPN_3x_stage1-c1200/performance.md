# faster_rcnn · `faster_rcnn_R_50_FPN_3x_stage1-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `faster_rcnn_R_50_FPN_3x`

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
| Latency (median) | **20.676 ms** (rounds: 20.676, 20.676, 20.666 ms, 20 inferences per round) |
| Equivalent rate | **48.37 FPS** |
| Probe latency | 20.702 ms |
| NPU memory | 169.1 MiB (weights 28.9 MiB, internal 129.7 MiB, I/O 10.5 MiB) |
| Stability | 237 inferences in 5.01 s, 0 failures |
| `faster_rcnn_R_50_FPN_3x` (each package once) | **22.344 ms / 44.75 FPS** |
| Model UID | `0xd51c10ac` |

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
| `faster_rcnn_R_50_FPN_3x_stage1.ModelGraph.bin` | 296 | `d9eb6fe1174e93579a6a14c16f40b4cc9356b5797f548360a7182c99beaf8c20` |
| `faster_rcnn_R_50_FPN_3x_stage1.ModelGraph.bin.txt` | 5,063 | `7ffbdfc93a60a8b5092fdedb0afe6bcef9e2462eb8d475ed02b16dfa73fce2c7` |
| `faster_rcnn_R_50_FPN_3x_stage1.meta` | 10,063 | `dec4879dc170827e52eeee3c255a9601b152e2de1cca463b55ece1a33809c03b` |
| `faster_rcnn_R_50_FPN_3x_stage1.sdag.bin` | 30,976 | `ab3856ec811a440b566341689879c6e185bee5559783adc098466315c72a218c` |
| `weights.bin` | 30,256,064 | `b929b9ccb9a68c595deacf97d53439991fbdf46ea1a25424fde46be4a7445c48` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200
```
