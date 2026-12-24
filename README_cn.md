[English](./README.md) | 简体中文

# Faster R-CNN

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

Detectron2 Faster R-CNN 两阶段 COCO 目标检测部署样例，涵盖 FPN、C4 和 DC5 三大家族共 10 个官方型号（`640×640` letterbox，`K = 100` RPN 候选框）。模型由 BSTNNX 8.3.1 为两个平台编译。本仓库提供 40 个编译后的模型包、Python 与 C++ 示例、转换配置和测试报告。

## 概述

- **任务**：两阶段目标检测（COCO 80 类）
- **论文**：https://arxiv.org/abs/1506.01497
- **上游实现**：[facebookresearch/detectron2](https://github.com/facebookresearch/detectron2)
- **工具链**：BSTNNX 8.3.1 (`8.3.1-de1720ad`)
- **板端运行时**：libbsnnrt 0.13.0

训练代码不包含在本仓库中。

### 部署说明

- 每个型号拆分为两段 NPU 模型包，中间由 CPU 执行 RPN 解码与 RoIAlign（`K = 100` 候选框）：
  - **Stage 1**：输入 `640×640` letterbox 图像（`UINT8`、`RGB888P`、`WHD`），输出主干特征图以及 RPN 前景分数与锚框回归偏移。
  - **CPU 桥接**：解码 Top-`K = 100` 候选框（含 NMS）并执行 RoIAlign（FPN 为 `7×7`，C4/DC5 为 `14×14`）。
  - **Stage 2**：在 NPU 上执行 ROI 检测头（FPN 为 `[100, 256, 7, 7]` 批量推理；C4/DC5 为逐 RoI `[1, 1024, 14, 14]` / `[1, 2048, 7, 7]`），输出 81 类分类分数与 320 通道框回归，最后由 CPU 解码边界框并按类别执行 NMS。
- **PTQ 量化方案（非 QAT，全部 10 个型号 ΔmAP `< 2%`）**：
  - **Stage 1（全部 10 型号）**：`accuracy_level: 2`，`weight_perchannel` + `percentile_0.9999`，`size_limit: 100` 张预先 letterbox 的 `640×640` PNG 校准图（`coco_eval200[:100]`），`last_conv_activation_perchannel: true`。
  - **Stage 2（FPN）**：级联 100 组 Stage 1 量化输出（`size_limit: 100`），`weight_perchannel` + `percentile_0.9999`，`last_conv_activation_perchannel: true`。
  - **Stage 2（C4 与 DC5）**：级联 500 个多样化前景 + 背景 RoI（`proposals[0, 2, 10, 30, 70]` × 100 张校准图，`size_limit: 500`），`weight_perchannel` + `percentile_0.9999`，`last_conv_activation_perchannel: false`，消除 `1×1` 输出头上的长尾类别截断问题。

### 上游预训练权重下载

- Detectron2 官方 COCO-Detection Model Zoo：https://github.com/facebookresearch/detectron2/blob/main/MODEL_ZOO.md
- 导出的静态两阶段 ONNX 资产（共 24 个文件）已归档于 `conversion/assets/<variant>/`（详见 [conversion/ASSETS.md](./conversion/ASSETS.md)）。

## 支持的模型

| 模型 | 任务 | 输入 | 段数 | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|-|-|-|-:|-:|-:|
| `faster_rcnn_R_50_FPN_1x` | 目标检测 | 1×3×640×640 | 2 | 26.13 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 44.59 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | 目标检测 | 1×3×640×640 | 2 | 26.15 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 44.64 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | 目标检测 | 1×3×640×640 | 2 | 18.01 ([1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 30.62 ([1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 目标检测 | 1×3×640×640 | 2 | 13.00 ([1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 21.88 ([1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | 目标检测 | 1×3×640×640 | 2 | 38.34 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 64.00 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | 目标检测 | 1×3×640×640 | 2 | 38.32 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 63.95 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_C4_3x` | 目标检测 | 1×3×640×640 | 2 | 23.01 ([1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 38.44 ([1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | 目标检测 | 1×3×640×640 | 2 | 15.32 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 24.50 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | 目标检测 | 1×3×640×640 | 2 | 15.32 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 24.49 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | 目标检测 | 1×3×640×640 | 2 | 12.10 ([1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 19.54 ([1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |

表中 FPS 仅计 NPU 推理时间（Stage 1 + Stage 2 之和）。每个包使用随机输入，batch 为 1，预热后取两段各自三轮平均时延中位数之和换算帧率。[测试方法](./evaluator/README_cn.md)

### COCO 端到端性能（E2E）

使用 C++ 运行时（`faster_rcnn-a1000` / `faster_rcnn-c1200`）逐帧推理 `640×640` 图像（`bus.jpg`，`K = 100` 候选框），计时包含 Stage 1 NPU 推理、CPU RPN + RoIAlign、Stage 2 NPU 推理以及 CPU 框解码与 NMS，不含模型加载、绘图和写盘。

| 模型 | NX-3000-D008-M (FPS) | NX-5000-D016-M (FPS) |
|---|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 10.25 (97.57 ms) | 22.48 (44.49 ms) |
| `faster_rcnn_R_50_FPN_3x` | 9.81 (101.98 ms) | 21.59 (46.32 ms) |
| `faster_rcnn_R_101_FPN_3x` | 8.56 (116.84 ms) | 17.64 (56.67 ms) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 7.46 (134.11 ms) | 14.92 (67.01 ms) |
| `faster_rcnn_R_50_C4_1x` | 1.89 (529.99 ms) | 3.88 (257.57 ms) |
| `faster_rcnn_R_50_C4_3x` | 1.89 (529.64 ms) | 3.89 (257.00 ms) |
| `faster_rcnn_R_101_C4_3x` | 1.97 (508.06 ms) | 3.96 (252.49 ms) |
| `faster_rcnn_R_50_DC5_1x` | 0.67 (1497.83 ms) | 1.21 (824.17 ms) |
| `faster_rcnn_R_50_DC5_3x` | 0.69 (1457.28 ms) | 1.24 (809.54 ms) |
| `faster_rcnn_R_101_DC5_3x` | 0.66 (1515.18 ms) | 1.20 (834.89 ms) |

## 精度

在 100 张严格独立留出的 COCO `coco_eval200` 验证集图像（`[100:200]`，与 `[:100]` 校准集完全不重叠）上以 `640×640` letterbox 分辨率使用官方 `pycocotools` COCOeval 评测。精度指标保留 4 位小数，`ΔmAP` 为 `Quant - Float` 的百分点差值。全部 **10/10** 个型号 ΔmAP 严格控制在 `< 2.0%` 以内，且双板检测框数量完全一致。[评测方法与完整结果](evaluator/README_cn.md#coco)

| 模型 | Float mAP | Quant mAP | ΔmAP | Float AP50 | Quant AP50 | Float AP75 | Quant AP75 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 0.4037 | 0.3985 | -0.52% | 0.5874 | 0.5990 | 0.4224 | 0.4196 |
| `faster_rcnn_R_50_FPN_3x` | 0.3998 | 0.4057 | +0.59% | 0.5919 | 0.5980 | 0.4376 | 0.4401 |
| `faster_rcnn_R_101_FPN_3x` | 0.4485 | 0.4420 | -0.65% | 0.6586 | 0.6584 | 0.4574 | 0.4641 |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 0.4379 | 0.4238 | -1.41% | 0.6472 | 0.6098 | 0.4669 | 0.4578 |
| `faster_rcnn_R_50_C4_1x` | 0.3584 | 0.3534 | -0.50% | 0.5526 | 0.5550 | 0.3588 | 0.3557 |
| `faster_rcnn_R_50_C4_3x` | 0.3866 | 0.3891 | +0.25% | 0.5678 | 0.5711 | 0.4096 | 0.4044 |
| `faster_rcnn_R_101_C4_3x` | 0.4226 | 0.4085 | -1.41% | 0.6272 | 0.5999 | 0.4378 | 0.4306 |
| `faster_rcnn_R_50_DC5_1x` | 0.3855 | 0.3768 | -0.87% | 0.5772 | 0.5619 | 0.3934 | 0.3782 |
| `faster_rcnn_R_50_DC5_3x` | 0.4167 | 0.4151 | -0.16% | 0.6419 | 0.6432 | 0.4357 | 0.4380 |
| `faster_rcnn_R_101_DC5_3x` | 0.4161 | 0.3987 | -1.74% | 0.6222 | 0.5966 | 0.4109 | 0.4073 |

## 模型包

| 平台 | 模型 | 包目录（按执行顺序） | 大小 | 编译配置 | 测试报告 |
|-|-|-|-:|-|-|
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-a1000`, `faster_rcnn_R_50_FPN_1x_stage2-a1000` | 42.6 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x` | `faster_rcnn_R_50_FPN_1x_stage1-c1200`, `faster_rcnn_R_50_FPN_1x_stage2-c1200` | 42.6 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-a1000`, `faster_rcnn_R_50_FPN_3x_stage2-a1000` | 42.6 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x` | `faster_rcnn_R_50_FPN_3x_stage1-c1200`, `faster_rcnn_R_50_FPN_3x_stage2-c1200` | 42.6 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-a1000`, `faster_rcnn_R_101_FPN_3x_stage2-a1000` | 61.2 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x` | `faster_rcnn_R_101_FPN_3x_stage1-c1200`, `faster_rcnn_R_101_FPN_3x_stage2-c1200` | 61.2 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000`, `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000` | 103.7 MiB | [1](conversion/configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x` | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200`, `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200` | 103.7 MiB | [1](conversion/configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-a1000`, `faster_rcnn_R_50_C4_1x_stage2-a1000` | 32.7 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x` | `faster_rcnn_R_50_C4_1x_stage1-c1200`, `faster_rcnn_R_50_C4_1x_stage2-c1200` | 32.7 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-a1000`, `faster_rcnn_R_50_C4_3x_stage2-a1000` | 32.7 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x` | `faster_rcnn_R_50_C4_3x_stage1-c1200`, `faster_rcnn_R_50_C4_3x_stage2-c1200` | 32.7 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-a1000`, `faster_rcnn_R_101_C4_3x_stage2-a1000` | 51.3 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x` | `faster_rcnn_R_101_C4_3x_stage1-c1200`, `faster_rcnn_R_101_C4_3x_stage2-c1200` | 51.3 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-a1000`, `faster_rcnn_R_50_DC5_1x_stage2-a1000` | 158.5 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x` | `faster_rcnn_R_50_DC5_1x_stage1-c1200`, `faster_rcnn_R_50_DC5_1x_stage2-c1200` | 158.5 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-a1000`, `faster_rcnn_R_50_DC5_3x_stage2-a1000` | 158.5 MiB | [1](conversion/configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x` | `faster_rcnn_R_50_DC5_3x_stage1-c1200`, `faster_rcnn_R_50_DC5_3x_stage2-c1200` | 158.5 MiB | [1](conversion/configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md) |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-a1000`, `faster_rcnn_R_101_DC5_3x_stage2-a1000` | 177.1 MiB | [1](conversion/configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml) [2](conversion/configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml) | [1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md) |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x` | `faster_rcnn_R_101_DC5_3x_stage1-c1200`, `faster_rcnn_R_101_DC5_3x_stage2-c1200` | 177.1 MiB | [1](conversion/configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml) [2](conversion/configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml) | [1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md) |

模型包在本仓库 `model/<芯片>/<包目录>/` 下，克隆后可直接在板端使用。

## 目录结构

```text
.
├── README.md / README_cn.md
├── LICENSE                                # MIT 许可
├── manifest.yaml                          # 模型索引与元数据
├── model/<chip>/<package>/                # 40 个编译后的 BSTNNX 8.3.1 模型包
├── conversion/                            # 24 个 ONNX 资产、ASSETS.md 与 40 份 YAML 配置
├── benchmarks/<chip>/<package>/           # 40 份逐包 NPU 测试报告
├── runtime/{cpp,prebuild,python}/         # Python 与 C++ 示例及 AArch64 预编译程序
├── evaluator/                             # 性能与精度评测报告
├── test_data/                             # 示例输入与已验证板端输出
└── tools/                                 # 原生 bsnn_bench 与 benchmark.sh
```

## 快速开始

板端需要：`libbsnnrt 0.13.0` 与 PyBSNN（Python 示例）、OpenCV、NumPy；如需重新编译 C++ 示例另需 CMake 与 g++（`runtime/prebuild/` 已提供 AArch64 预编译程序）。

在板端执行 `python3 -c "import pybsnn"` 检查 Python 绑定。将仓库完整复制到目标板并保持目录结构与可执行权限（NX-3000-D008-M 使用 `a1000`，NX-5000-D016-M 使用 `c1200`）。

自行转换与编译模型见 [conversion/README_cn.md](./conversion/README_cn.md)。

## 一条命令看目标检测结果

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --variant faster_rcnn_R_50_C4_3x)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh faster_rcnn_R_50_C4_3x)
(cd runtime/cpp && bash run_demo.sh --all)
```

### 板端可视化结果

| 输入（`test_data/bus.jpg`） | 检测结果（`faster_rcnn_R_50_FPN_3x`） |
| :---: | :---: |
| ![输入](test_data/bus.jpg) | ![检测结果](test_data/faster_rcnn_R_50_FPN_3x_bus.jpg) |

## 许可

本仓库的代码与文档采用 MIT 许可，见 [LICENSE](./LICENSE)。

模型源自下列第三方项目与数据集，使用、再分发编译后的模型时须同时遵守其许可：

| 组件 | 来源 | 许可 |
|-|-|-|
| 上游代码与权重 | [facebookresearch/detectron2](https://github.com/facebookresearch/detectron2) | Apache-2.0 |
| 评测数据集 | [COCO](https://cocodataset.org/) | CC BY 4.0 |
