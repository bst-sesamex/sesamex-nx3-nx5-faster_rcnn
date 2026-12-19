English | [简体中文](./README_cn.md)

# Faster R-CNN C++ Runtime (Aura C1200 & Kalos A1000)

Use the SDK container supplied for the target platform. Run platform examples separately, starting in a fresh shell at the repository root and loading only the target SDK environment.

Two-stage C++ (`libbsnnrt.so` + OpenCV) deployment runtime supporting all 10 Faster R-CNN variants (FPN, C4, DC5) with automatic architecture detection from Stage 1 outputs and automatic single-input (NX-5000-D016-M) / 4-chunk input (NX-3000-D008-M) Stage 2 handling.

## Build (Cross-Compilation)

```bash
cd runtime/cpp

# NX-5000-D016-M (inside C1200 SDK)
./build.sh c1200

# NX-3000-D008-M (inside A1000 SDK)
./build.sh a1000
```

Compiled AArch64 binaries are installed to `../prebuild/faster_rcnn-c1200` and `../prebuild/faster_rcnn-a1000`.

## Run on Board (Aura C1200 / Kalos A1000)

```bash
cd runtime/cpp
./run_demo.sh                                   # auto-detect platform, default: faster_rcnn_R_50_FPN_3x
./run_demo.sh a1000 faster_rcnn_R_50_FPN_3x     # explicitly run on NX-3000-D008-M
./run_demo.sh c1200 faster_rcnn_X_101_32x8d_FPN_3x
./run_demo.sh --all                             # run all 10 variants
```
