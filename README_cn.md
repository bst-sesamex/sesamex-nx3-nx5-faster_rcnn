[English](./README.md) | 简体中文

# Faster R-CNN

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

**Faster R-CNN**（Detectron2 官方 COCO-Detection 全部 **10** 个基线变体，覆盖 **FPN**、**C4**、**DC5** 三大架构，`640×640` letterbox，80 类目标检测）的完整部署示例，包含两阶段静态 ONNX 资产与 YAML 转换配置、40 套预编译五件套模型包（20 套 NX-5000-D016-M + 20 套 NX-3000-D008-M，BSTNNX `8.3.1`）、Python（`pybsnn`）与 C++（`libbsnnrt`）两阶段运行时以及双平台板端实测性能与精度报告。

## 概述

- **任务**：目标检测（MS COCO 2017，80 类）
- **论文**：*Faster R-CNN: Towards Real-Time Object Detection with Region Proposal Networks* (https://arxiv.org/abs/1506.01497)
- **官方实现**：Facebook Research Detectron2 (Apache-2.0) — https://github.com/facebookresearch/detectron2
- **两阶段 NPU 架构**：
  - **Stage 1（`*_stage1`，NPU）**：骨干网络（+ FPN）+ RPN 检测头（`640×640` WHD UINT8 BGR 平面输入，片上 Prep 硬件自动完成均值减法 `[103.53, 116.28, 123.675]`）。
  - **CPU 桥接层**：与 Detectron2 严格对齐的 RPN 锚框解码 + 分层级 TopK + 分层级 NMS（`K = 100` 候选框）+ 融合 DWH-to-DWH `ROIAlignV2`（`aligned=True`）及直接 INT8/UINT8 量化打包。
  - **Stage 2（`*_stage2`，NPU）**：RoI Box Head + Box Predictor（`cls_score` + `bbox_pred`）：
    - **FPN（4 个模型）**：采用空间批处理 4 分片 `Conv1x1`，单次 NPU 调用即可完成全部 `100` 个 RoI 推理（NX-5000-D016-M 为单输入 `(1, 12544, 10, 10)`，仅 **`1.78 ms`**；NX-3000-D008-M 拆分为 4 个直接输入 `roi_chunk_0..3` `(1, 3136, 10, 10)` 以适配 NX-3000-D008-M DMA 通道步长硬件约束，仅 **`3.01–3.06 ms`**）。
    - **C4（3 个模型）**：按候选框逐个在 NPU 上执行 `Res5ROIHeads`（输入 `(1, 1024, 14, 14)`，单 RoI 在 NX-5000-D016-M 上 `~1.55–1.60 ms`、在 NX-3000-D008-M 上 `~2.53–2.57 ms`）。
    - **DC5（3 个模型）**：按候选框逐个在 NPU 上执行 4 分片 `Conv7x7(s=1)`（输入 `(1, 2048, 7, 7)`，单 RoI 在 NX-5000-D016-M 上 `~7.13 ms`、在 NX-3000-D008-M 上 `~12.23–12.33 ms`）。
  - **量化优化**：全网 `FrozenBatchNorm2d` 融合、`X_101_32x8d_FPN_3x` 的 `PIXEL_STD` 精确吸收进 `stem.conv1`，以及数学等价的 **Bottleneck `conv2 -> ReLU -> conv3` 跨层权重均衡（CLE）**，将全网最大卷积权重降至 `<= 3.03`（低于 INT8 权重上限 `3.96875`）。

## NPU 推理基准

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。多段模型按每个包独立测得的时延各计一次后求和，未计入段间处理和重复调用。此值不能代表完整任务吞吐量。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `faster_rcnn_R_101_C4_3x` | 2 | 41.915 / 23.86 ([1](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 26.039 / 38.40 ([1](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | 2 | 80.141 / 12.48 ([1](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 51.238 / 19.52 ([1](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | 2 | 54.103 / 18.48 ([1](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 32.819 / 30.47 ([1](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | 2 | 25.271 / 39.57 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 15.723 / 63.60 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | 2 | 25.084 / 39.87 ([1](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 15.666 / 63.83 ([1](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | 2 | 63.259 / 15.81 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 40.842 / 24.48 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | 2 | 63.249 / 15.81 ([1](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 40.839 / 24.49 ([1](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_1x` | 2 | 37.027 / 27.01 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 22.335 / 44.77 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | 2 | 37.120 / 26.94 ([1](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 22.344 / 44.75 ([1](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 2 | 75.228 / 13.29 ([1](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 46.050 / 21.72 ([1](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |

数字链接为逐包报告。详见 [测试环境和复测命令](./evaluator/README_cn.md)。

以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原 C++ 示例计入输入与输出内存同步。逐 RoI 推理的 C4 和 DC5 会多次调用 Stage 2，单包各一次的速率不能代表整图速度。

## 支持模型 — Aura C1200（`640×640`，`K=100`，BSTNNX `8.3.1`）

| 模型 | 官方 AP (`800×1333`) | 浮点 mAP (`640`) | NX-5000-D016-M INT8 mAP (`640`) | NX-5000-D016-M INT8 AP50 | C++ 端到端 FPS |
| --- | ---: | ---: | ---: | ---: | ---: |
| `faster_rcnn_R_50_FPN_1x` | 37.9 | 38.78 | **35.44** | 52.42 | **22.83** |
| `faster_rcnn_R_50_FPN_3x` *(默认)* | 40.2 | 39.24 | **36.53** | 53.05 | **23.85** |
| `faster_rcnn_R_101_FPN_3x` | 42.0 | 42.16 | **35.76** | 50.93 | **17.76** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 43.0 | 42.58 | **37.25** | **55.07** | **14.08** |
| `faster_rcnn_R_50_C4_1x` | 35.7 | 36.08 | 28.42 | 41.57 | 3.55 |
| `faster_rcnn_R_50_C4_3x` | 38.4 | 38.94 | 29.05 | 41.69 | 3.65 |
| `faster_rcnn_R_101_C4_3x` | 41.1 | 39.96 | 26.91 | 38.49 | 3.73 |
| `faster_rcnn_R_50_DC5_1x` | 37.3 | 35.32 | 26.62 | 42.04 | 1.21 |
| `faster_rcnn_R_50_DC5_3x` | 39.0 | 38.95 | 25.76 | 36.76 | 1.22 |
| `faster_rcnn_R_101_DC5_3x` | 40.6 | 39.21 | 30.79 | 44.58 | 1.19 |

## 支持模型 — Kalos A1000（`640×640`，`K=100`，BSTNNX `8.3.1`）

| 模型 | 官方 AP (`800×1333`) | 浮点 mAP (`640`) | NX-3000-D008-M INT8 mAP (`640`) | NX-3000-D008-M INT8 AP50 | C++ 端到端 FPS |
| --- | ---: | ---: | ---: | ---: | ---: |
| `faster_rcnn_R_50_FPN_1x` | 37.9 | 38.78 | **35.44** | 52.42 | **9.95** |
| `faster_rcnn_R_50_FPN_3x` *(默认)* | 40.2 | 39.24 | **36.53** | 53.05 | **10.65** |
| `faster_rcnn_R_101_FPN_3x` | 42.0 | 42.16 | **35.76** | 50.93 | **8.09** |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 43.0 | 42.58 | **37.25** | **55.07** | **6.82** |
| `faster_rcnn_R_50_C4_1x` | 35.7 | 36.08 | 28.42 | 41.57 | 1.84 |
| `faster_rcnn_R_50_C4_3x` | 38.4 | 38.94 | 29.05 | 41.69 | 1.87 |
| `faster_rcnn_R_101_C4_3x` | 41.1 | 39.96 | 26.91 | 38.49 | 1.98 |
| `faster_rcnn_R_50_DC5_1x` | 37.3 | 35.32 | 26.62 | 42.04 | 0.66 |
| `faster_rcnn_R_50_DC5_3x` | 39.0 | 38.95 | 25.76 | 36.76 | 0.67 |
| `faster_rcnn_R_101_DC5_3x` | 40.6 | 39.21 | 30.79 | 44.58 | 0.66 |

COCO 精度在 **200 张严格留出的 COCO `val2017` 图像**（`1000..1199`）上以标准 101 点 COCOeval 评测；NX-3000-D008-M INT8 量化与 NX-5000-D016-M 产出完全一致的 Stage 301 张量及完全一致的板端 COCO mAP（已于 NX-3000-D008-M 硬件上经 `faster_rcnn-a1000 --eval-dir` 实测验证）。C++ 耗时为板端预热后的单调时钟中位数（`libbsnnrt.so.0.13.0`）。

## 目录结构

```text
.
├── conversion/                   # 20 份 NX-5000-D016-M + 20 份 NX-3000-D008-M YAML 配置与两阶段 CLE ONNX 资产
├── evaluator/                    # NX-5000-D016-M 与 NX-3000-D008-M 完整性能测试与 200 图浮点 vs 量化 COCO 评测报告
├── model/c1200/                  # 20 套预编译 NX-5000-D016-M 五件套模型包（10 套 Stage1 + 10 套 Stage2）
├── model/a1000/                  # 20 套预编译 NX-3000-D008-M 五件套模型包（10 套 Stage1 + 10 套 Stage2）
├── runtime/python/               # PyBSNN 两阶段 Python 示例（pybsnn_demo.py，自动识别 NX-5000-D016-M/NX-3000-D008-M）
├── runtime/cpp/                  # C++ 两阶段源码、build.sh、run_demo.sh 与内置 usr/ SDK
├── runtime/prebuild/             # 交叉编译好的 AArch64 可执行文件（faster_rcnn-c1200、faster_rcnn-a1000）
└── test_data/                    # 测试图像（bus.jpg、000000000139.jpg）与板端检测可视化图
```

## 快速开始

将完整仓库复制到目标板并保留目录结构和执行权限。NX-3000-D008-M 使用 `a1000`，NX-5000-D016-M 使用 `c1200`。板端需安装 libbsnnrt 0.13.0。Python 示例还需要与系统镜像匹配的 PyBSNN、NumPy 和 OpenCV。以下命令在板端仓库根目录分别执行，任选所需示例。

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_demo.py --all)
```

### C++

使用随附的预编译程序即可跳过编译。启动脚本根据板卡选择模型。

```bash
(cd runtime/cpp && bash run_demo.sh)
(cd runtime/cpp && bash run_demo.sh --all)
```

### 可选的主机交叉编译

在目标板配套的 SDK 容器内，从仓库根目录选择对应平台的一条命令。

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

将生成的 `runtime/prebuild/` 中对应平台的程序随仓库部署到板端，保留 `model/`、`test_data/` 和运行时依赖，再执行上面的 C++ 示例。

## 板端推理效果

![det](./test_data/faster_rcnn_R_50_FPN_3x_bus.jpg)

## 评测报告

完整的 NX-5000-D016-M 与 NX-3000-D008-M `bsnn_sample_internal` 测速、C++ `libbsnnrt` 分阶段耗时与 200 图浮点 vs. 量化 COCO 精度对比见 [`evaluator/README_cn.md`](./evaluator/README_cn.md)。
