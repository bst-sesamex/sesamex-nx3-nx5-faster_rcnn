[English](./README.md) | 简体中文

# Faster R-CNN 模型转换（BSTNNX 8.3.1，C1200 & A1000）

本目录包含全部静态 ONNX 资产（位于 `assets/<variant>/`，含 10 个 Stage 1、10 个 Stage 2 以及 4 个 NX-3000-D008-M 4 路输入 FPN Stage 2 `*_stage2_a1000.onnx`）以及 **40** 份可复现的转换 YAML 配置（`configs/c1200/<variant>_stage{1,2}_c1200.yaml` 与 `configs/a1000/<variant>_stage{1,2}_a1000.yaml`）。

## 预处理与导出要点

- **输入规格**：`640×640` BGR letterbox（保持长宽比缩放至长边 `640`，左上角对齐，右/下边缘以 BGR `(104, 116, 124)` 填充）。
- **Stage 1 硬件 Prep**：`source_image_format: BGR`、`target_image_format: BGR`、`mean: [103.53, 116.28, 123.675]`、`scale: [1.0, 1.0, 1.0]`。`faster_rcnn_X_101_32x8d_FPN_3x` 的 `PIXEL_STD=[57.375, 57.120, 58.395]` 已数学等价吸收进 `stem.conv1.weight`。
- **量化策略**：`accuracy_level: 2`、`weight_perchannel_kl`、`last_conv_activation_perchannel: true`，并施加数学等价的 Bottleneck CLE（全网权重上限 `<= 3.03`）。
- **NX-3000-D008-M FPN Stage 2 适配**：针对 NX-3000-D008-M DMA 通道步长硬件限制，4 个 FPN Stage 2 ONNX（`*_FPN_*_stage2_a1000.onnx`）移除首层 `/fc1/Split` 并改为 4 路直接输入 `roi_chunk_0..3`（`[1, 3136, 10, 10]`），与原图数学完全等价（`max_abs_diff = 0.000e+00`）。
- **Stage 2 校准数据**：使用 Stage 1 在校准图上经 RPN + `ROIAlignV2` 提取的 `.npy` 特征张量，置于 `./calibration_data/stage2_<variant>/`（NX-3000-D008-M FPN Stage 2 按 4 分片置于 `stage2_<variant>_a1000_c0..3/`）。

## 复现编译命令

在 `bsnn_tools:8.3.1` 容器中运行：

```bash
cd conversion

# NX-5000-D016-M
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml --result_dir ./output/R_50_FPN_3x_s1_c1200 --extra save_output_level=1
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml --result_dir ./output/R_50_FPN_3x_s2_c1200 --extra save_output_level=1

# NX-3000-D008-M
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml --result_dir ./output/R_50_FPN_3x_s1_a1000 --extra save_output_level=1
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml --result_dir ./output/R_50_FPN_3x_s2_a1000 --extra save_output_level=1
```
