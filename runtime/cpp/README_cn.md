[English](./README.md) | 简体中文

# Faster R-CNN C++ 运行时（Aura C1200 & Kalos A1000）

主机编译请使用目标平台配套的 SDK 容器。以下各平台示例独立执行。在新终端中从仓库根目录开始，按目标平台加载一个 SDK 环境。

基于 `libbsnnrt.so` 与 OpenCV 的两阶段 C++ 推理应用，支持自动识别 Stage 1 输出并运行全部 10 个 Faster R-CNN 变体（FPN、C4、DC5），同时自动兼容 NX-5000-D016-M 单输入与 NX-3000-D008-M 4 路分片输入 FPN Stage 2 模型。

## 交叉编译

```bash
cd runtime/cpp

# NX-5000-D016-M（在 C1200 SDK 容器内）
./build.sh c1200

# NX-3000-D008-M（在 A1000 SDK 容器内）
./build.sh a1000
```

编译产物安装至 `../prebuild/faster_rcnn-c1200` 与 `../prebuild/faster_rcnn-a1000`。

## 板端运行（Aura C1200 / Kalos A1000）

```bash
cd runtime/cpp
./run_demo.sh                                   # 自动识别平台，默认：faster_rcnn_R_50_FPN_3x
./run_demo.sh a1000 faster_rcnn_R_50_FPN_3x     # 指定在 NX-3000-D008-M 运行
./run_demo.sh c1200 faster_rcnn_X_101_32x8d_FPN_3x
./run_demo.sh --all                             # 运行全部 10 个变体
```
