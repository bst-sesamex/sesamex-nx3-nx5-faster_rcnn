English | [简体中文](./README_cn.md)

# Faster R-CNN Model Conversion (BSTNNX 8.3.1, C1200 & A1000)

This directory contains all static ONNX assets (10 Stage 1 + 10 Stage 2 + 4 NX-3000-D008-M 4-input FPN Stage 2 `*_stage2_a1000.onnx` under `assets/<variant>/`) and **40** reproducible YAML configurations (`configs/c1200/<variant>_stage{1,2}_c1200.yaml` and `configs/a1000/<variant>_stage{1,2}_a1000.yaml`).

## Preprocessing & Export Summary

- **Input Resolution**: `640×640` BGR letterbox (aspect-ratio preserving resize to max side `640`, top-left placement, bottom/right padded with BGR `(104, 116, 124)`).
- **Hardware Prep (Stage 1)**: `source_image_format: BGR`, `target_image_format: BGR`, `mean: [103.53, 116.28, 123.675]`, `scale: [1.0, 1.0, 1.0]`. For `faster_rcnn_X_101_32x8d_FPN_3x`, `PIXEL_STD=[57.375, 57.120, 58.395]` is absorbed exactly into `stem.conv1.weight`.
- **Quantization Policy**: `accuracy_level: 2`, `quantization_method: weight_perchannel_kl`, `last_conv_activation_perchannel: true`, with mathematically exact bottleneck CLE (`max|W| <= 3.03`).
- **NX-3000-D008-M FPN Stage 2 Adaptation**: On NX-3000-D008-M, the 4 FPN Stage 2 ONNX graphs (`*_FPN_*_stage2_a1000.onnx`) strip `/fc1/Split` and take 4 direct inputs `roi_chunk_0..3` (`[1, 3136, 10, 10]`) instead of a single `[1, 12544, 10, 10]` input, avoiding NX-3000-D008-M's DMA channel-pitch hardware ceiling while remaining bit-identical (`0.000e+00` diff).
- **Stage 2 Calibration**: Supply `.npy` RoIAlignV2 feature tensors generated from Stage 1 outputs on your calibration images under `./calibration_data/stage2_<variant>/` (and `stage2_<variant>_a1000_c0..3/` for NX-3000-D008-M FPN Stage 2).

## Reproducing Compilation

Inside the `bsnn_tools:8.3.1` Docker container:

```bash
cd conversion

# NX-5000-D016-M
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage1_c1200.yaml --result_dir ./output/R_50_FPN_3x_s1_c1200 --extra save_output_level=1
bstnnx_run --config configs/c1200/faster_rcnn_R_50_FPN_3x_stage2_c1200.yaml --result_dir ./output/R_50_FPN_3x_s2_c1200 --extra save_output_level=1

# NX-3000-D008-M
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage1_a1000.yaml --result_dir ./output/R_50_FPN_3x_s1_a1000 --extra save_output_level=1
bstnnx_run --config configs/a1000/faster_rcnn_R_50_FPN_3x_stage2_a1000.yaml --result_dir ./output/R_50_FPN_3x_s2_a1000 --extra save_output_level=1
```
