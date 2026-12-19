[English](./README.md) | 简体中文

# Faster R-CNN 预编译模型包（C1200 & A1000）

本版 [统一测速结果](../README_cn.md) 与 [分包计时方法](../evaluator/README_cn.md) 使用同一测试流程。以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。逐 RoI 推理的 C4 和 DC5 会多次调用 Stage 2，单包各一次的速率不能代表整图速度。

- `c1200/` 目录包含全部 **10** 个 Faster R-CNN 变体的 **20** 套预编译 NX-5000-D016-M 模型包（每个变体含 Stage 1 与 Stage 2），由 BSTNNX `8.3.1` 编译。
- `a1000/` 目录包含全部 **10** 个 Faster R-CNN 变体的 **20** 套预编译 NX-3000-D008-M 模型包，由 BSTNNX `8.3.1` 编译。其中 4 个 FPN Stage 2 包采用 4 路直接 RoI 分片输入（`roi_chunk_0..3`，`[1, 3136, 10, 10]`）以适配 NX-3000-D008-M DMA 通道步长硬件约束。

每个 `<variant>_stage{1,2}-{c1200,a1000}/` 目录均包含标准五件套文件：
- `<name>.meta`
- `<name>.ModelGraph.bin`
- `<name>.ModelGraph.bin.txt`
- `<name>.sdag.bin`
- `weights.bin`

## Aura C1200（`c1200/`）

| 变体 | Stage 1 模型包（显存） | Stage 2 模型包（显存） |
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

## Kalos A1000（`a1000/`）

| 变体 | Stage 1 模型包（显存） | Stage 2 模型包（显存） |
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
