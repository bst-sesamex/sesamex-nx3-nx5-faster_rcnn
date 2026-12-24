[English](./README.md) | 简体中文

# Faster R-CNN 模型转换

`model/` 下的 40 个模型包由 `configs/` 中的配置经 BSTNNX 8.3.1 工具链（`bstnnx_run`，编译器版本 `8.3.1-de1720ad`）编译得到。训练代码不包含在本仓库中。

## 上游预训练权重下载

- Detectron2 官方 COCO-Detection Model Zoo：https://github.com/facebookresearch/detectron2/blob/main/MODEL_ZOO.md
- 全部 24 个静态两阶段 ONNX 模型（`10 × stage1`、`10 × stage2` 以及 `4 × FPN stage2_a1000`）已归档于 `assets/<variant>/`，文件大小与 SHA-256 校验值见 [ASSETS.md](./ASSETS.md)。

## COCO 校准

仓库已包含全部 40 个预编译量化模型包。如需自行重新编译，请准备与评测集不重叠的 100 张 COCO 校准图（例如 `coco_eval200[:100]`）：

1. **Stage 1 校准（`size_limit: 100`）**：将 100 张 COCO 图像预先 letterbox 为 `640×640` BGR PNG（对应 `Quant.inputs`：`channel_order: bgr`、`mean: [103.53, 116.28, 123.675]`、`scale: 1.0`）。
2. **Stage 2 级联校准**：使用 Stage 1 量化模型（`*_quant.onnx`）在 100 张校准图上推理，解码 RPN 候选框并导出 RoIAlign `.npy` 特征：
   - **FPN（`size_limit: 100`）**：100 组级联 `[100, 256, 7, 7]` 批量 RoI 特征（每图一组）。
   - **C4 与 DC5（`size_limit: 500`）**：500 个多样化前景 + 背景 RoI（`proposals[0, 2, 10, 30, 70]` × 100 张校准图），配合 `last_conv_activation_perchannel: false`，避免 `1×1` 输出头上的长尾类别截断。

> [!TIP]
> **PTQ 调优**　全部 40 份配置统一采用 `accuracy_level: 2`、`quantization_method: weight_perchannel` 与 `calibration_method: percentile_0.9999`。Stage 1 与 FPN Stage 2 开启 `last_conv_activation_perchannel: true`；C4/DC5 Stage 2 设置 `last_conv_activation_perchannel: false`。全部 10 个型号在独立留出的 `coco_eval200[100:200]` 上 ΔmAP 均 `< 2.0%`，详见[浮点与量化精度对比](../evaluator/README_cn.md)。

## 步骤

1. **源模型**　`assets/` 已随附全部 24 个静态两阶段 ONNX 模型。
2. **校准数据**　按各 YAML 中的 `input_path`（相对于 `conversion/`）准备 Stage 1 PNG 与 Stage 2 `.npy` 校准数据。
3. **编译**　在 `bsnn_tool_8.3.1` x86 Docker 容器中，从 `conversion/` 目录执行：

```bash
cd conversion

# 示例：在 NX-5000-D016-M (c1200) 和 NX-3000-D008-M (a1000) 上编译 faster_rcnn_R_50_FPN_3x
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml --stage 100-700,1500
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml --stage 100-700,1500
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml --stage 100-700,1500
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml --stage 100-700,1500
```

4. **验证产物**　在独立目录中验证新生成的模型包；发布新版本时同步更新模型包、配置、`ASSETS.md` 和测试报告。

## 编译配置

| 平台 | 包目录 | 配置 | 浮点模型（`model_path`） | 随附 | 校准输入 |
|-|-|-|-|-|-|
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage2_a1000.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage2_a1000.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage2_a1000.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage2.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage2.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage2.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage2.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage2.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage1.onnx` | 随附 | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage2.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage1.onnx` | 随附 | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage2.onnx` | 随附 | `` |
