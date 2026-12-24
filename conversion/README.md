English | [简体中文](./README_cn.md)

# Faster R-CNN model conversion

The 40 packages under `model/` are compiled from the configs in `configs/` with the BSTNNX 8.3.1 toolchain (`bstnnx_run`, compiler version `8.3.1-de1720ad`). Training code is not part of this repository.

## Upstream pretrained weights

- Official Detectron2 COCO-Detection Model Zoo: https://github.com/facebookresearch/detectron2/blob/main/MODEL_ZOO.md
- All 24 exported static ONNX graphs (`10 × stage1`, `10 × stage2`, plus `4 × FPN stage2_a1000`) are archived under `assets/<variant>/` and indexed with byte sizes and SHA-256 digests in [ASSETS.md](./ASSETS.md).

## COCO calibration

The board repository includes all 40 precompiled quantized packages. To rebuild them, prepare a 100-image calibration split disjoint from evaluation (e.g., `coco_eval200[:100]`):

1. **Stage 1 calibration (`size_limit: 100`)**: Pre-letterbox the 100 COCO images to `640×640` BGR PNGs (matching `Quant.inputs`: `channel_order: bgr`, `mean: [103.53, 116.28, 123.675]`, `scale: 1.0`).
2. **Stage 2 chained calibration**: Run Stage 1's quantized ONNX (`*_quant.onnx`) on the 100 calibration images, decode RPN proposals, and extract RoIAlign tensors as `.npy`:
   - **FPN (`size_limit: 100`)**: 100 chained `[100, 256, 7, 7]` RoI batches (one per image).
   - **C4 & DC5 (`size_limit: 500`)**: 500 diverse foreground + background RoIs (`proposals[0, 2, 10, 30, 70]` × 100 images), combined with `last_conv_activation_perchannel: false` to prevent rare-class activation clipping on `1×1` output heads.

> [!TIP]
> **PTQ tuning**　All 40 configs use `accuracy_level: 2`, `quantization_method: weight_perchannel`, and `calibration_method: percentile_0.9999`. Stage 1 and FPN Stage 2 enable `last_conv_activation_perchannel: true`; C4/DC5 Stage 2 set `last_conv_activation_perchannel: false`. All 10 variants achieve `< 2.0%` ΔmAP against FP32 on held-out `coco_eval200[100:200]`. See [float and quantized metrics](../evaluator/README.md).

## Steps

1. **Source models**　All 24 static two-stage ONNX models are included under `assets/`.
2. **Calibration data**　Place Stage 1 PNGs and Stage 2 `.npy` tensors at the `input_path` referenced by each YAML (relative to `conversion/`).
3. **Compile**　Inside the `bsnn_tool_8.3.1` x86 Docker container, run from `conversion/`:

```bash
cd conversion

# Example: faster_rcnn_R_50_FPN_3x on NX-5000-D016-M (c1200) and NX-3000-D008-M (a1000)
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml --stage 100-700,1500
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml --stage 100-700,1500
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml --stage 100-700,1500
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml --stage 100-700,1500
```

4. **Verify the output**　Test the new package in a separate directory. When publishing a new version, update the packages, configs, `ASSETS.md`, and test reports together.

## Configs

| Platform | Package | Config | Float model (`model_path`) | Shipped | Calibration input |
|-|-|-|-|-|-|
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage2_a1000.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage2_a1000.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage2_a1000.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-a1000` | [configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-a1000` | [configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage2_a1000.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage2.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_C4_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_C4_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage2.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_C4_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_C4_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_C4_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage2.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_1x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_1x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_1x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage2.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_50_DC5_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_50_DC5_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage2.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x_stage1-a1000` | [configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml](configs/a1000/faster_rcnn_R_101_DC5_3x_stage1_a1000.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage1.onnx` | shipped | `` |
| NX-3000-D008-M | `faster_rcnn_R_101_DC5_3x_stage2-a1000` | [configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml](configs/a1000/faster_rcnn_R_101_DC5_3x_stage2_a1000.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_1x/faster_rcnn_R_50_FPN_1x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_FPN_3x/faster_rcnn_R_50_FPN_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_FPN_3x/faster_rcnn_R_101_FPN_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage1-c1200` | [configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_X_101_32x8d_FPN_3x_stage2-c1200` | [configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_X_101_32x8d_FPN_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_X_101_32x8d_FPN_3x/faster_rcnn_X_101_32x8d_FPN_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_1x/faster_rcnn_R_50_C4_1x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_C4_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_C4_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_C4_3x/faster_rcnn_R_50_C4_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_C4_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_C4_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_C4_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_C4_3x/faster_rcnn_R_101_C4_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_1x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_1x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_1x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_1x/faster_rcnn_R_50_DC5_1x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_50_DC5_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_50_DC5_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_50_DC5_3x/faster_rcnn_R_50_DC5_3x_stage2.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x_stage1-c1200` | [configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml](configs/c1200/faster_rcnn_R_101_DC5_3x_stage1_c1200.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage1.onnx` | shipped | `` |
| NX-5000-D016-M | `faster_rcnn_R_101_DC5_3x_stage2-c1200` | [configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml](configs/c1200/faster_rcnn_R_101_DC5_3x_stage2_c1200.yaml) | `./assets/faster_rcnn_R_101_DC5_3x/faster_rcnn_R_101_DC5_3x_stage2.onnx` | shipped | `` |
