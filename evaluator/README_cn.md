[English](./README.md) | 简体中文

# Faster R-CNN 评测说明

本文说明本仓库性能与精度数据的测试方法。

## 准备

- 板卡：NX-3000-D008-M（`a1000`）或 NX-5000-D016-M（`c1200`），已安装 `libbsnnrt 0.13.0` 与 PyBSNN。
- `model/<芯片>/` 下已就绪全部 40 个模型包。

## NPU 推理基准

2026-12-24 · libbsnnrt 0.13.0 · 固件 master-v8.0.0 · 自动选核。

| 板卡 | 系统 | 内核 | bstnpu 驱动 |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。

先独立探测两次调用的平均时延。低于 15 ms、15 至不足 80 ms、80 至不足 300 ms、300 ms 及以上分别使用 50、20、8、3 次。两段总时延由 Stage 1 与 Stage 2 报告中的毫秒值相加得到。稳定性测试另行连续运行至少 5 秒并按执行状态统计调用次数（全部 40/40 模型包零失败通过）。数字链接指向逐包报告。本次测试不验证精度。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 2 | 38.277 / 26.13 ([1](../benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_FPN_1x_stage2-a1000/performance.md)) | 22.428 / 44.59 ([1](../benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_FPN_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_FPN_3x` | 2 | 38.241 / 26.15 ([1](../benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_FPN_3x_stage2-a1000/performance.md)) | 22.399 / 44.64 ([1](../benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_FPN_3x` | 2 | 55.514 / 18.01 ([1](../benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_FPN_3x_stage2-a1000/performance.md)) | 32.663 / 30.62 ([1](../benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 2 | 76.897 / 13.00 ([1](../benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000/performance.md)) | 45.707 / 21.88 ([1](../benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_1x` | 2 | 26.084 / 38.34 ([1](../benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_C4_1x_stage2-a1000/performance.md)) | 15.624 / 64.00 ([1](../benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_C4_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_C4_3x` | 2 | 26.093 / 38.32 ([1](../benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_C4_3x_stage2-a1000/performance.md)) | 15.638 / 63.95 ([1](../benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_C4_3x` | 2 | 43.458 / 23.01 ([1](../benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_C4_3x_stage2-a1000/performance.md)) | 26.016 / 38.44 ([1](../benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_C4_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_1x` | 2 | 65.256 / 15.32 ([1](../benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_DC5_1x_stage2-a1000/performance.md)) | 40.813 / 24.50 ([1](../benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_DC5_1x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_50_DC5_3x` | 2 | 65.256 / 15.32 ([1](../benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_50_DC5_3x_stage2-a1000/performance.md)) | 40.829 / 24.49 ([1](../benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_50_DC5_3x_stage2-c1200/performance.md)) |
| `faster_rcnn_R_101_DC5_3x` | 2 | 82.624 / 12.10 ([1](../benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage1-a1000/performance.md) [2](../benchmarks/a1000/faster_rcnn_R_101_DC5_3x_stage2-a1000/performance.md)) | 51.179 / 19.54 ([1](../benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage1-c1200/performance.md) [2](../benchmarks/c1200/faster_rcnn_R_101_DC5_3x_stage2-c1200/performance.md)) |

### 复测步骤

在目标板安装支持 C++17 的 g++ 以及 `libbsnnrt`、`libbsrpc` 开发文件，在仓库根目录执行：

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/benchmark.sh --chip "$CHIP"
```

## COCO

**端到端计时**使用原生 C++ 运行时（`runtime/prebuild/faster_rcnn-{a1000,c1200} --all`）在 `test_data/bus.jpg`（`640×640` letterbox，`K = 100` 候选框，置信度阈值 `0.50`）上实测。计时包含 Stage 1 NPU 推理、CPU RPN 解码 + RoIAlign、Stage 2 NPU 推理以及 CPU 框解码与按类 NMS，不含模型加载、绘图和写盘。两块板在全部 10 个型号上的 `dets_050` 检测数量完全一致。

| 模型 | A1000 S1 / CPU / S2 (ms) | A1000 E2E (ms / FPS) | C1200 S1 / CPU / S2 (ms) | C1200 E2E (ms / FPS) | `bus.jpg` 检测数 (`≥0.50`) |
|---|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 36.39 / 49.59 / 3.03 | 97.57 / 10.25 | 21.16 / 19.49 / 1.78 | 44.49 / 22.48 | 7 |
| `faster_rcnn_R_50_FPN_3x` | 36.34 / 53.92 / 3.03 | 101.98 / 9.81 | 21.13 / 21.26 / 1.78 | 46.32 / 21.59 | 5 |
| `faster_rcnn_R_101_FPN_3x` | 53.63 / 51.37 / 3.02 | 116.84 / 8.56 | 31.39 / 21.45 / 1.78 | 56.67 / 17.64 | 5 |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 75.05 / 47.33 / 3.04 | 134.11 / 7.46 | 44.47 / 18.69 / 1.78 | 67.01 / 14.92 | 6 |
| `faster_rcnn_R_50_C4_1x` | 23.96 / 247.26 / 252.17 | 529.99 / 1.89 | 14.26 / 86.01 / 155.51 | 257.57 / 3.88 | 6 |
| `faster_rcnn_R_50_C4_3x` | 23.93 / 246.92 / 252.31 | 529.64 / 1.89 | 14.27 / 85.69 / 155.42 | 257.00 / 3.89 | 5 |
| `faster_rcnn_R_101_C4_3x` | 41.35 / 208.00 / 252.17 | 508.06 / 1.97 | 24.66 / 71.11 / 155.17 | 252.49 / 3.96 | 6 |
| `faster_rcnn_R_50_DC5_1x` | 53.56 / 216.64 / 1220.99 | 1497.83 / 0.67 | 33.95 / 77.59 / 711.21 | 824.17 / 1.21 | 5 |
| `faster_rcnn_R_50_DC5_3x` | 53.59 / 176.32 / 1220.93 | 1457.28 / 0.69 | 33.91 / 63.10 / 710.55 | 809.54 / 1.24 | 6 |
| `faster_rcnn_R_101_DC5_3x` | 70.95 / 216.84 / 1220.98 | 1515.18 / 0.66 | 44.31 / 78.30 / 710.53 | 834.89 / 1.20 | 7 |

**检测精度**在 100 张严格独立留出的 COCO `coco_eval200` 验证集图像（`[100:200]`，与 `[:100]` 校准集完全不重叠）上以 `640×640` letterbox 分辨率使用官方 `pycocotools` COCOeval 评测。将 Stage 1 与 Stage 2 量化 ONNX 端到端级联推理（Stage 1 量化 → RPN + RoIAlign → Stage 2 量化），并与 FP32 ONNX 两阶段参考结果对比。指标保留 4 位小数，`Δ` 列表示 `Quant - Float` 的百分点差值。

| 模型 | Float mAP | Quant mAP | ΔmAP | Float AP50 | Quant AP50 | ΔAP50 | Float AP75 | Quant AP75 | ΔAP75 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `faster_rcnn_R_50_FPN_1x` | 0.4037 | 0.3985 | -0.52% | 0.5874 | 0.5990 | +1.16% | 0.4224 | 0.4196 | -0.28% |
| `faster_rcnn_R_50_FPN_3x` | 0.3998 | 0.4057 | +0.59% | 0.5919 | 0.5980 | +0.61% | 0.4376 | 0.4401 | +0.25% |
| `faster_rcnn_R_101_FPN_3x` | 0.4485 | 0.4420 | -0.65% | 0.6586 | 0.6584 | -0.02% | 0.4574 | 0.4641 | +0.67% |
| `faster_rcnn_X_101_32x8d_FPN_3x` | 0.4379 | 0.4238 | -1.41% | 0.6472 | 0.6098 | -3.74% | 0.4669 | 0.4578 | -0.91% |
| `faster_rcnn_R_50_C4_1x` | 0.3584 | 0.3534 | -0.50% | 0.5526 | 0.5550 | +0.24% | 0.3588 | 0.3557 | -0.31% |
| `faster_rcnn_R_50_C4_3x` | 0.3866 | 0.3891 | +0.25% | 0.5678 | 0.5711 | +0.33% | 0.4096 | 0.4044 | -0.52% |
| `faster_rcnn_R_101_C4_3x` | 0.4226 | 0.4085 | -1.41% | 0.6272 | 0.5999 | -2.73% | 0.4378 | 0.4306 | -0.72% |
| `faster_rcnn_R_50_DC5_1x` | 0.3855 | 0.3768 | -0.87% | 0.5772 | 0.5619 | -1.53% | 0.3934 | 0.3782 | -1.52% |
| `faster_rcnn_R_50_DC5_3x` | 0.4167 | 0.4151 | -0.16% | 0.6419 | 0.6432 | +0.13% | 0.4357 | 0.4380 | +0.23% |
| `faster_rcnn_R_101_DC5_3x` | 0.4161 | 0.3987 | -1.74% | 0.6222 | 0.5966 | -2.56% | 0.4109 | 0.4073 | -0.36% |

### 复测

在板端运行 C++ 或 Python 示例覆盖全部 10 个型号：

```bash
# C++ 端到端测速与检测校验
(cd runtime/cpp && bash run_demo.sh --all)

# Python 端到端验证
(cd runtime/python && python3 pybsnn_demo.py --all)
```

## 文件

- [`../tools/benchmark.sh`](../tools/benchmark.sh)：对所有编译后的模型包执行原生 `bsnn_bench` 基准测试。
- [`../runtime/cpp/run_demo.sh`](../runtime/cpp/run_demo.sh)：运行 C++ 两阶段推理并输出分段时延与检测结果。
- [`../runtime/python/pybsnn_demo.py`](../runtime/python/pybsnn_demo.py)：运行 PyBSNN 两阶段 Python 示例。
