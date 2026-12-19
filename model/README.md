English | [简体中文](./README_cn.md)

# Faster R-CNN Precompiled Models (C1200 & A1000)

See [current performance](../README.md) and [the per-package protocol](../evaluator/README.md). The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The original C++ demo includes input and output memory synchronization. C4 and DC5 call Stage 2 once per RoI. Counting each package once does not give a full-image rate.

- `c1200/` contains **20** precompiled NX-5000-D016-M model packages (Stage 1 + Stage 2 for all **10** Detectron2 Faster R-CNN variants), compiled with BSTNNX `8.3.1`.
- `a1000/` contains **20** precompiled NX-3000-D008-M model packages (Stage 1 + Stage 2 for all **10** Detectron2 Faster R-CNN variants), compiled with BSTNNX `8.3.1`. FPN Stage 2 packages accept 4 direct RoI chunk inputs (`roi_chunk_0..3`, `[1, 3136, 10, 10]`) to comply with NX-3000-D008-M's DMA channel-pitch hardware bound.

Each `<variant>_stage{1,2}-{c1200,a1000}/` directory contains the standard 5-file BSNN package:
- `<name>.meta`
- `<name>.ModelGraph.bin`
- `<name>.ModelGraph.bin.txt`
- `<name>.sdag.bin`
- `weights.bin`

## Aura C1200 (`c1200/`)

| Variant | Stage 1 Package (Mem) | Stage 2 Package (Mem) |
|---|---|---|
| `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-c1200` (174 MB) | `faster_rcnn_R_50_FPN_1x_stage2-c1200` (16.6 MB) |
| `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-c1200` (174 MB) | `faster_rcnn_R_50_FPN_3x_stage2-c1200` (16.6 MB) |
| `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-c1200` (266 MB) | `faster_rcnn_R_101_FPN_3x_stage2-c1200` (16.6 MB) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200` (369 MB) | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200` (16.6 MB) |
| `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-c1200` (123 MB) | `faster_rcnn_R_50_C4_1x_stage2-c1200` (16.9 MB) |
| `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-c1200` (123 MB) | `faster_rcnn_R_50_C4_3x_stage2-c1200` (16.8 MB) |
| `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-c1200` (225 MB) | `faster_rcnn_R_101_C4_3x_stage2-c1200` (16.8 MB) |
| `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-c1200` (215 MB) | `faster_rcnn_R_50_DC5_1x_stage2-c1200` (102 MB) |
| `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-c1200` (215 MB) | `faster_rcnn_R_50_DC5_3x_stage2-c1200` (102 MB) |
| `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-c1200` (317 MB) | `faster_rcnn_R_101_DC5_3x_stage2-c1200` (102 MB) |

## Kalos A1000 (`a1000/`)

| Variant | Stage 1 Package (Mem) | Stage 2 Package (Mem) |
|---|---|---|
| `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-a1000` (0.17 GB) | `faster_rcnn_R_50_FPN_1x_stage2-a1000` (16.62 MB) |
| `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-a1000` (0.17 GB) | `faster_rcnn_R_50_FPN_3x_stage2-a1000` (16.62 MB) |
| `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-a1000` (0.26 GB) | `faster_rcnn_R_101_FPN_3x_stage2-a1000` (16.62 MB) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000` (0.36 GB) | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000` (16.62 MB) |
| `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-a1000` (0.12 GB) | `faster_rcnn_R_50_C4_1x_stage2-a1000` (16.85 MB) |
| `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-a1000` (0.12 GB) | `faster_rcnn_R_50_C4_3x_stage2-a1000` (16.82 MB) |
| `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-a1000` (0.22 GB) | `faster_rcnn_R_101_C4_3x_stage2-a1000` (16.82 MB) |
| `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-a1000` (0.21 GB) | `faster_rcnn_R_50_DC5_1x_stage2-a1000` (0.10 GB) |
| `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-a1000` (0.21 GB) | `faster_rcnn_R_50_DC5_3x_stage2-a1000` (0.10 GB) |
| `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-a1000` (0.31 GB) | `faster_rcnn_R_101_DC5_3x_stage2-a1000` (0.10 GB) |
