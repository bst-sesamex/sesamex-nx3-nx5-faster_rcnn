#!/usr/bin/env python3
"""Two-stage Faster R-CNN PyBSNN demo for Black Sesame Aura (C1200).

Supports all 10 Detectron2 COCO-Detection Faster R-CNN variants (FPN, C4, DC5).
Run repo-root `source init_env.sh` on the C1200 board before executing.
"""

import argparse
import ctypes
import glob
import json
import math
import os
import sys
import time

import cv2
import numpy as np
import pybsnn
from pybsnn import BSNNLite


def _load_roi_ops():
    so_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "libroi_align_ops.so")
    if not os.path.isfile(so_path):
        return None
    try:
        lib = ctypes.CDLL(so_path)
        lib.roi_align_hwc_int8.argtypes = [
            ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int,
            ctypes.c_void_p, ctypes.c_int, ctypes.c_float, ctypes.c_int,
            ctypes.c_float, ctypes.c_void_p,
        ]
        lib.roi_align_hwc_int8.restype = None
        lib.roi_align_hwc_f32.argtypes = [
            ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int,
            ctypes.c_void_p, ctypes.c_int, ctypes.c_float, ctypes.c_int,
            ctypes.c_float, ctypes.c_void_p,
        ]
        lib.roi_align_hwc_f32.restype = None
        lib.nms_xyxy_f32.argtypes = [
            ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int,
            ctypes.c_float, ctypes.c_int, ctypes.c_void_p,
        ]
        lib.nms_xyxy_f32.restype = ctypes.c_int
        return lib
    except OSError:
        return None


_ROI_OPS = _load_roi_ops()

ALL_VARIANTS = [
    "faster_rcnn_R_50_C4_1x",
    "faster_rcnn_R_50_DC5_1x",
    "faster_rcnn_R_50_FPN_1x",
    "faster_rcnn_R_50_C4_3x",
    "faster_rcnn_R_50_DC5_3x",
    "faster_rcnn_R_50_FPN_3x",
    "faster_rcnn_R_101_C4_3x",
    "faster_rcnn_R_101_DC5_3x",
    "faster_rcnn_R_101_FPN_3x",
    "faster_rcnn_X_101_32x8d_FPN_3x",
]

COCO_CLASSES = [
    "person", "bicycle", "car", "motorcycle", "airplane", "bus", "train", "truck", "boat",
    "traffic light", "fire hydrant", "stop sign", "parking meter", "bench", "bird", "cat",
    "dog", "horse", "sheep", "cow", "elephant", "bear", "zebra", "giraffe", "backpack",
    "umbrella", "handbag", "tie", "suitcase", "frisbee", "skis", "snowboard", "sports ball",
    "kite", "baseball bat", "baseball glove", "skateboard", "surfboard", "tennis racket",
    "bottle", "wine glass", "cup", "fork", "knife", "spoon", "bowl", "banana", "apple",
    "sandwich", "orange", "broccoli", "carrot", "hot dog", "pizza", "donut", "cake", "chair",
    "couch", "potted plant", "bed", "dining table", "toilet", "tv", "laptop", "mouse",
    "remote", "keyboard", "cell phone", "microwave", "oven", "toaster", "sink",
    "refrigerator", "book", "clock", "vase", "scissors", "teddy bear", "hair drier",
    "toothbrush",
]

PAD_COLOR_BGR = (104, 116, 124)
SCALE_CLAMP = math.log(1000.0 / 16.0)
BBOX_REG_WEIGHTS = (10.0, 10.0, 5.0, 5.0)


def _find_meta(model_path):
    if model_path.endswith(".meta"):
        return model_path
    cands = sorted(glob.glob(os.path.join(model_path, "*.meta")))
    if not cands:
        raise FileNotFoundError(f"No .meta file found in {model_path}")
    return cands[0]


def _load_meta_info(model_path):
    meta_path = _find_meta(model_path)
    with open(meta_path, "r", encoding="utf-8") as f:
        meta = json.load(f)
    in_list = [meta["in_tensors"][f"tensor_{i}"] for i in range(meta["in_tensors"]["num"])]
    out_list = [meta["out_tensors"][f"tensor_{i}"] for i in range(meta["out_tensors"]["num"])]
    return meta_path, in_list, out_list


def _to_nchw(arr, meta_tensor):
    """Convert a PyBSNN float32 output tensor to contiguous NCHW (1, C, H, W)."""
    dorder = meta_tensor["dorder"]
    size = meta_tensor["Dim"]["size"]
    if dorder == "WHD":
        w, h, c = size[0], size[1], size[2]
        a = arr.reshape(c, h, w)
        return a[None, ...].astype(np.float32)
    # DWH: stored as (H, W, C) in pybsnn
    c, w, h = size[0], size[1], size[2]
    a = arr.reshape(h, w, c).transpose(2, 0, 1)
    return np.ascontiguousarray(a[None, ...], dtype=np.float32)


def _quantize_hwc_rows_to_bsnn_dwh(rows_hwc, total_hw, meta_tensor):
    """Quantize float32 (N_valid, C) rows directly into raw BSNN DWH (H*W, pitch_c) uint8 buffer."""
    c, w, h = meta_tensor["Dim"]["size"][:3]
    pitch_c = max(c, meta_tensor["Dim"]["pitch"][0])
    dtype_str = meta_tensor["dtype"]
    scale = float(meta_tensor["dequant_scale"][0])
    n_valid = rows_hwc.shape[0]
    np_dtype = {
        "INT8": np.int8,
        "UINT8": np.uint8,
        "INT16": np.int16,
    }.get(dtype_str, np.float32)

    if np_dtype is not np.float32 and hasattr(pybsnn, "quantize") and n_valid > 0:
        q = pybsnn.quantize(
            rows_hwc, scale, dtype=dtype_str.lower(), rounding="round_half_up", pitch_last=pitch_c
        )
        if n_valid == total_hw:
            return np.ascontiguousarray(q).reshape(-1).view(np.uint8)
        buf = np.zeros((total_hw, pitch_c), dtype=np_dtype)
        buf[:n_valid] = q
        return buf.reshape(-1).view(np.uint8)

    buf = np.zeros((total_hw, pitch_c), dtype=np_dtype)
    if n_valid > 0:
        if np_dtype is np.float32:
            buf[:n_valid, :c] = rows_hwc
        else:
            q = np.floor(rows_hwc / scale + 0.5)
            if dtype_str == "INT8":
                buf[:n_valid, :c] = np.clip(q, -128, 127).astype(np.int8)
            elif dtype_str == "UINT8":
                buf[:n_valid, :c] = np.clip(q, 0, 255).astype(np.uint8)
            else:
                buf[:n_valid, :c] = np.clip(q, -32768, 32767).astype(np.int16)
    return buf.reshape(-1).view(np.uint8)


def roi_align_v2_hwc(feat_hwc, box, spatial_scale, out_size, feat_scale=1.0):
    """Pure-NumPy RoIAlign v2 operating directly on native (H, W, C) int8/float32 feature maps."""
    h, w, _ = feat_hwc.shape
    x0 = float(box[0]) * spatial_scale - 0.5
    y0 = float(box[1]) * spatial_scale - 0.5
    x1 = float(box[2]) * spatial_scale - 0.5
    y1 = float(box[3]) * spatial_scale - 0.5
    rw, rh = x1 - x0, y1 - y0
    bw, bh = rw / float(out_size), rh / float(out_size)
    gh = max(1, int(math.ceil(rh / float(out_size))))
    gw = max(1, int(math.ceil(rw / float(out_size))))

    ys = y0 + np.arange(out_size, dtype=np.float32)[:, None] * bh + (np.arange(gh, dtype=np.float32)[None, :] + 0.5) * (bh / gh)
    xs = x0 + np.arange(out_size, dtype=np.float32)[:, None] * bw + (np.arange(gw, dtype=np.float32)[None, :] + 0.5) * (bw / gw)
    yv = (ys >= -1.0) & (ys <= float(h))
    xv = (xs >= -1.0) & (xs <= float(w))
    ysc = np.clip(ys, 0.0, float(h - 1))
    xsc = np.clip(xs, 0.0, float(w - 1))
    yl, xl = np.floor(ysc).astype(np.int32), np.floor(xsc).astype(np.int32)
    yh, xh = np.minimum(yl + 1, h - 1), np.minimum(xl + 1, w - 1)
    ly, lx = np.where(yv, ysc - yl, 0.0), np.where(xv, xsc - xl, 0.0)
    hy, hx = np.where(yv, 1.0 - (ysc - yl), 0.0), np.where(xv, 1.0 - (xsc - xl), 0.0)

    y_l = yl[:, :, None, None]
    y_h = yh[:, :, None, None]
    x_l = xl[None, None, :, :]
    x_h = xh[None, None, :, :]
    hy_b = hy[:, :, None, None, None]
    ly_b = ly[:, :, None, None, None]
    hx_b = hx[None, None, :, :, None]
    lx_b = lx[None, None, :, :, None]

    fy0 = feat_hwc[y_l, x_l].astype(np.float32) * (hy_b * hx_b)
    fy0 += feat_hwc[y_l, x_h].astype(np.float32) * (hy_b * lx_b)
    fy0 += feat_hwc[y_h, x_l].astype(np.float32) * (ly_b * hx_b)
    fy0 += feat_hwc[y_h, x_h].astype(np.float32) * (ly_b * lx_b)
    pooled_hwc = fy0.mean(axis=(1, 3))
    if feat_scale != 1.0:
        pooled_hwc *= float(feat_scale)
    return pooled_hwc.transpose(2, 0, 1)


def _extract_rpn_topk(l_raw, l_meta, l_info, d_raw, d_meta, d_info, anc, pre_topk):
    """Select top-k RPN proposals directly from raw integer tensor when possible."""
    l_dorder = l_meta["dorder"]
    l_size = l_meta["Dim"]["size"]
    if l_dorder == "WHD":
        gw, gh, a_cnt = l_size[0], l_size[1], l_size[2]
        sc_flat = l_raw.reshape(a_cnt, gh, gw).transpose(1, 2, 0).reshape(-1)
    else:
        a_cnt, gw, gh = l_size[0], l_size[1], l_size[2]
        sc_flat = l_raw.reshape(-1)

    total = sc_flat.shape[0]
    kp = min(pre_topk, total)

    use_raw_scores = (
        l_info is not None
        and not l_info["per_channel"]
        and l_info["dtype"] in ("INT8", "UINT8", "INT16", "INT32")
        and float(l_info["scale"]) > 0.0
    )
    if use_raw_scores:
        if kp < total:
            # Partition without negating int8 (avoids -int8(-128) == -128 overflow).
            idx = np.argpartition(sc_flat, total - kp)[total - kp :]
        else:
            idx = np.arange(total, dtype=np.int64)
        scores_sub = sc_flat[idx].astype(np.float32) * float(l_info["scale"])
        order = np.argsort(-scores_sub, kind="mergesort")
        idx = idx[order]
        scores_sub = scores_sub[order]
    else:
        if l_info is not None and np.issubdtype(sc_flat.dtype, np.integer):
            if l_info["per_channel"]:
                l_f = _to_nchw(l_raw.astype(np.float32), l_meta)  # handled below if needed
                sc_f = l_f[0].transpose(1, 2, 0).reshape(-1)
            else:
                sc_f = sc_flat.astype(np.float32) * float(l_info["scale"])
        else:
            sc_f = sc_flat.astype(np.float32)
        if kp < total:
            idx = np.argpartition(-sc_f, kp - 1)[:kp]
        else:
            idx = np.arange(total, dtype=np.int64)
        order = np.argsort(-sc_f[idx], kind="mergesort")
        idx = idx[order]
        scores_sub = sc_f[idx]

    d_dorder = d_meta["dorder"]
    if d_dorder == "WHD":
        dl_flat = d_raw.reshape(a_cnt, 4, gh, gw).transpose(2, 3, 0, 1).reshape(-1, 4)
        dl_sub = dl_flat[idx]
    else:
        dl_flat = d_raw.reshape(gh * gw * a_cnt, 4)
        dl_sub = dl_flat[idx]

    if d_info is not None and np.issubdtype(dl_sub.dtype, np.integer):
        if d_info["per_channel"]:
            scales_d = np.asarray(d_info["scales"], dtype=np.float32).reshape(a_cnt, 4)
            anchor_idx = idx % a_cnt
            dl_sub = dl_sub.astype(np.float32) * scales_d[anchor_idx]
        else:
            dl_sub = dl_sub.astype(np.float32) * float(d_info["scale"])
    elif dl_sub.dtype != np.float32:
        dl_sub = dl_sub.astype(np.float32)

    boxes = apply_deltas(anc[idx], dl_sub)
    return boxes, scores_sub


def _quantize_nchw_to_bsnn_dwh(x_nchw, meta_tensor):
    """Quantize float32 NCHW (1, C, H, W) into raw uint8 byte buffer matching Stage 2 .meta."""
    c, w, h = meta_tensor["Dim"]["size"][:3]
    pitch_c = max(c, meta_tensor["Dim"]["pitch"][0])
    dtype_str = meta_tensor["dtype"]
    scale = float(meta_tensor["dequant_scale"][0])
    hwc = x_nchw[0].transpose(1, 2, 0)  # (H, W, C)
    if pitch_c > c:
        padded = np.zeros((h, w, pitch_c), dtype=np.float32)
        padded[:, :, :c] = hwc
        hwc = padded

    q = np.floor(hwc / scale + 0.5)
    if dtype_str == "INT8":
        arr = np.clip(q, -128, 127).astype(np.int8)
    elif dtype_str == "UINT8":
        arr = np.clip(q, 0, 255).astype(np.uint8)
    elif dtype_str == "INT16":
        arr = np.clip(q, -32768, 32767).astype(np.int16)
    else:
        arr = hwc.astype(np.float32)
    return np.ascontiguousarray(arr).reshape(-1).view(np.uint8)


def letterbox_bgr(img_bgr, img_size=640):
    orig_h, orig_w = img_bgr.shape[:2]
    scale = float(img_size) / float(max(orig_h, orig_w))
    new_w = int(round(orig_w * scale))
    new_h = int(round(orig_h * scale))
    resized = cv2.resize(img_bgr, (new_w, new_h), interpolation=cv2.INTER_LINEAR)
    canvas = np.empty((img_size, img_size, 3), dtype=np.uint8)
    canvas[:, :, 0] = PAD_COLOR_BGR[0]
    canvas[:, :, 1] = PAD_COLOR_BGR[1]
    canvas[:, :, 2] = PAD_COLOR_BGR[2]
    canvas[:new_h, :new_w] = resized
    return canvas, scale, (new_h, new_w)


def generate_cell_anchors(sizes, aspect_ratios=(0.5, 1.0, 2.0)):
    anchors = []
    for s in sizes:
        area = float(s) ** 2
        for ar in aspect_ratios:
            w = math.sqrt(area / ar)
            h = ar * w
            anchors.append([-0.5 * w, -0.5 * h, 0.5 * w, 0.5 * h])
    return np.asarray(anchors, dtype=np.float32)


def generate_grid_anchors(gh, gw, stride, cell_anchors):
    sx = np.arange(gw, dtype=np.float32) * stride
    sy = np.arange(gh, dtype=np.float32) * stride
    gx, gy = np.meshgrid(sx, sy)
    shifts = np.stack([gx.ravel(), gy.ravel(), gx.ravel(), gy.ravel()], axis=1)
    return (shifts[:, None, :] + cell_anchors[None, :, :]).reshape(-1, 4).astype(np.float32)


def apply_deltas(boxes, deltas, weights=(1.0, 1.0, 1.0, 1.0)):
    w = boxes[:, 2] - boxes[:, 0]
    h = boxes[:, 3] - boxes[:, 1]
    cx = boxes[:, 0] + 0.5 * w
    cy = boxes[:, 1] + 0.5 * h
    wx, wy, ww, wh = weights
    dx = deltas[:, 0::4] / wx
    dy = deltas[:, 1::4] / wy
    dw = np.clip(deltas[:, 2::4] / ww, -1e9, SCALE_CLAMP)
    dh = np.clip(deltas[:, 3::4] / wh, -1e9, SCALE_CLAMP)
    pcx = dx * w[:, None] + cx[:, None]
    pcy = dy * h[:, None] + cy[:, None]
    pw = np.exp(dw) * w[:, None]
    ph = np.exp(dh) * h[:, None]
    out = np.empty_like(deltas, dtype=np.float32)
    out[:, 0::4] = pcx - 0.5 * pw
    out[:, 1::4] = pcy - 0.5 * ph
    out[:, 2::4] = pcx + 0.5 * pw
    out[:, 3::4] = pcy + 0.5 * ph
    return out


def nms_boxes(boxes, scores, iou_thresh):
    if boxes.shape[0] == 0:
        return np.empty((0,), dtype=np.int64)
    if _ROI_OPS is not None:
        bx = np.ascontiguousarray(boxes, dtype=np.float32)
        sc = np.ascontiguousarray(scores, dtype=np.float32)
        n = int(bx.shape[0])
        out_idx = np.empty((n,), dtype=np.int32)
        kept = _ROI_OPS.nms_xyxy_f32(bx.ctypes.data, sc.ctypes.data, n, float(iou_thresh), 0, out_idx.ctypes.data)
        return out_idx[:kept].astype(np.int64)
    x1, y1, x2, y2 = boxes[:, 0], boxes[:, 1], boxes[:, 2], boxes[:, 3]
    areas = np.maximum(0.0, x2 - x1) * np.maximum(0.0, y2 - y1)
    order = np.argsort(-scores, kind="mergesort")
    keep = []
    while order.size > 0:
        i = int(order[0])
        keep.append(i)
        if order.size == 1:
            break
        rest = order[1:]
        inter = np.maximum(0.0, np.minimum(x2[i], x2[rest]) - np.maximum(x1[i], x1[rest])) * \
                np.maximum(0.0, np.minimum(y2[i], y2[rest]) - np.maximum(y1[i], y1[rest]))
        iou = inter / np.maximum(areas[i] + areas[rest] - inter, 1e-12)
        order = rest[iou <= iou_thresh]
    return np.asarray(keep, dtype=np.int64)


def roi_align_v2_single(feat, box, spatial_scale, out_size):
    c, h, w = feat.shape
    x0 = float(box[0]) * spatial_scale - 0.5
    y0 = float(box[1]) * spatial_scale - 0.5
    x1 = float(box[2]) * spatial_scale - 0.5
    y1 = float(box[3]) * spatial_scale - 0.5
    rw, rh = x1 - x0, y1 - y0
    bh, bw = rh / float(out_size), rw / float(out_size)
    gh = max(1, int(math.ceil(rh / float(out_size))))
    gw = max(1, int(math.ceil(rw / float(out_size))))

    ys = y0 + np.arange(out_size, dtype=np.float32)[:, None] * bh + (np.arange(gh, dtype=np.float32)[None, :] + 0.5) * (bh / gh)
    xs = x0 + np.arange(out_size, dtype=np.float32)[:, None] * bw + (np.arange(gw, dtype=np.float32)[None, :] + 0.5) * (bw / gw)
    yv = (ys >= -1.0) & (ys <= float(h))
    xv = (xs >= -1.0) & (xs <= float(w))
    ysc = np.clip(ys, 0.0, float(h - 1))
    xsc = np.clip(xs, 0.0, float(w - 1))
    yl, xl = np.floor(ysc).astype(np.int32), np.floor(xsc).astype(np.int32)
    yh, xh = np.minimum(yl + 1, h - 1), np.minimum(xl + 1, w - 1)
    ly, lx = np.where(yv, ysc - yl, 0.0), np.where(xv, xsc - xl, 0.0)
    hy, hx = np.where(yv, 1.0 - (ysc - yl), 0.0), np.where(xv, 1.0 - (xsc - xl), 0.0)

    fy = (feat[:, yl, :] * hy[None, :, :, None] + feat[:, yh, :] * ly[None, :, :, None]).mean(axis=2)
    fxy = (fy[:, :, xl] * hx[None, None, :, :] + fy[:, :, xh] * lx[None, None, :, :]).mean(axis=3)
    return fxy.astype(np.float32)


def _detect_platform() -> str:
    env = os.environ.get("BST_PLATFORM", "").strip().lower()
    if env in ("a1000", "c1200"):
        return env
    parts = []
    for p in ("/proc/device-tree/compatible", "/proc/device-tree/model", "/etc/os-release"):
        try:
            with open(p, "rb") as f:
                parts.append(f.read().decode("utf-8", errors="ignore"))
        except OSError:
            pass
    try:
        parts.append(" ".join(os.uname()))
    except AttributeError:
        pass
    return "a1000" if "a1000" in " ".join(parts).lower() else "c1200"


class FasterRCNNBSNNDemo:
    def __init__(self, stage1_dir, stage2_dir, topk_props=100):
        s1_meta, self.s1_in_meta, self.s1_out_meta = _load_meta_info(stage1_dir)
        s2_meta, self.s2_in_meta, self.s2_out_meta = _load_meta_info(stage2_dir)
        self.stage1 = BSNNLite(os.path.dirname(s1_meta) if os.path.isfile(s1_meta) else stage1_dir)
        self.stage2 = BSNNLite(os.path.dirname(s2_meta) if os.path.isfile(s2_meta) else stage2_dir)
        self.topk_props = topk_props
        self.s1_out_info = self.stage1.get_output_info() if hasattr(self.stage1, "get_output_info") else None
        self.s1_name_to_idx = {m["tensor_name"]: i for i, m in enumerate(self.s1_out_meta)}
        self.s2_name_to_idx = {m["tensor_name"]: i for i, m in enumerate(self.s2_out_meta)}
        self.s2_cls_i = self.s2_name_to_idx["cls_score"]
        self.s2_box_i = self.s2_name_to_idx["bbox_pred"]
        self.use_raw_s1 = (
            self.s1_out_info is not None
            and hasattr(self.stage1, "inference")
        )

        names = [t["tensor_name"] for t in self.s1_out_meta]
        if len(names) >= 14:
            self.family = "FPN"
            self.roi_grid = int(self.s2_in_meta[0]["Dim"]["size"][1])
            self.topk_props = min(self.topk_props, self.roi_grid * self.roi_grid)
            self.feat_keys = ("p2", "p3", "p4", "p5")
            self.rpn_l_keys = tuple(f"rpn_logits_p{i}" for i in range(2, 7))
            self.rpn_d_keys = tuple(f"rpn_deltas_p{i}" for i in range(2, 7))
            self.rpn_strides = (4, 8, 16, 32, 64)
            sizes_per_lvl = ([32], [64], [128], [256], [512])
            self.rpn_pre_topk = 1000
        elif "res4" in names:
            self.family = "C4"
            self.roi_grid = 1
            self.feat_keys = ("res4",)
            self.rpn_l_keys = ("rpn_logits",)
            self.rpn_d_keys = ("rpn_deltas",)
            self.rpn_strides = (16,)
            sizes_per_lvl = ([32, 64, 128, 256, 512],)
            self.rpn_pre_topk = 6000
        else:
            self.family = "DC5"
            self.roi_grid = 1
            self.feat_keys = ("res5",)
            self.rpn_l_keys = ("rpn_logits",)
            self.rpn_d_keys = ("rpn_deltas",)
            self.rpn_strides = (16,)
            sizes_per_lvl = ([32, 64, 128, 256, 512],)
            self.rpn_pre_topk = 6000

        self.feat_indices = [self.s1_name_to_idx[k] for k in self.feat_keys]
        self.rpn_l_indices = [self.s1_name_to_idx[k] for k in self.rpn_l_keys]
        self.rpn_d_indices = [self.s1_name_to_idx[k] for k in self.rpn_d_keys]
        self.rpn_anchors = []
        for l_idx, st, szs in zip(self.rpn_l_indices, self.rpn_strides, sizes_per_lvl):
            m = self.s1_out_meta[l_idx]
            sz = m["Dim"]["size"]
            if m["dorder"] == "WHD":
                gw, gh = sz[0], sz[1]
            else:
                gw, gh = sz[1], sz[2]
            self.rpn_anchors.append(generate_grid_anchors(gh, gw, st, generate_cell_anchors(szs)))

    def _feat_hwc_or_nchw(self, raw_arr, meta, info):
        """Return (is_hwc, arr, scale_float)."""
        dorder = meta["dorder"]
        sz = meta["Dim"]["size"]
        if dorder == "DWH":
            c, w, h = sz[0], sz[1], sz[2]
            hwc = np.ascontiguousarray(raw_arr.reshape(h, w, c))
            if info is None or hwc.dtype == np.float32:
                return True, hwc.astype(np.float32, copy=False), 1.0
            if not info["per_channel"] and hwc.dtype == np.int8:
                return True, hwc, float(info["scale"])
            # Fallback dequant to float32 HWC
            if info["per_channel"]:
                sc = np.asarray(info["scales"], dtype=np.float32).reshape(1, 1, -1)
                return True, hwc.astype(np.float32) * sc[:, :, :c], 1.0
            return True, hwc.astype(np.float32) * float(info["scale"]), 1.0
        # WHD -> NCHW fallback
        nchw = _to_nchw(
            raw_arr.astype(np.float32) * float(info["scale"]) if (info is not None and raw_arr.dtype != np.float32 and not info["per_channel"]) else raw_arr.astype(np.float32),
            meta,
        )
        return False, nchw[0], 1.0

    def infer(self, img_bgr, score_thresh=0.05, nms_thresh=0.5, warmup=2, runs=5):
        canvas, scale, valid_hw = letterbox_bgr(img_bgr, img_size=640)
        # WHD planar BGR uint8 for C1200 hardware Prep
        s1_in = np.ascontiguousarray(canvas.transpose(2, 0, 1), dtype=np.uint8)

        def _run_s1():
            return self.stage1.inference([s1_in], dequant=False) if self.use_raw_s1 else self.stage1.inference([s1_in])

        for _ in range(max(0, warmup)):
            _ = _run_s1()

        s1_times = []
        s1_raw = None
        for _ in range(max(1, runs)):
            t0 = time.perf_counter()
            s1_raw = _run_s1()
            s1_times.append((time.perf_counter() - t0) * 1000.0)
        s1_med_ms = float(np.median(s1_times))

        valid_h, valid_w = valid_hw
        all_b, all_s = [], []
        if self.use_raw_s1:
            for l_idx, d_idx, anc in zip(self.rpn_l_indices, self.rpn_d_indices, self.rpn_anchors):
                boxes, scores = _extract_rpn_topk(
                    s1_raw[l_idx], self.s1_out_meta[l_idx], self.s1_out_info[l_idx],
                    s1_raw[d_idx], self.s1_out_meta[d_idx], self.s1_out_info[d_idx],
                    anc, self.rpn_pre_topk,
                )
                boxes[:, 0::2] = np.clip(boxes[:, 0::2], 0.0, float(valid_w))
                boxes[:, 1::2] = np.clip(boxes[:, 1::2], 0.0, float(valid_h))
                ok = ((boxes[:, 2] - boxes[:, 0]) > 0.0) & ((boxes[:, 3] - boxes[:, 1]) > 0.0)
                boxes, scores = boxes[ok], scores[ok]
                keep = nms_boxes(boxes, scores, 0.7)[: self.topk_props]
                all_b.append(boxes[keep])
                all_s.append(scores[keep])
        else:
            out_map = {
                m["tensor_name"]: _to_nchw(arr, m)
                for arr, m in zip(s1_raw, self.s1_out_meta)
            }
            for lk, dk, anc in zip(self.rpn_l_keys, self.rpn_d_keys, self.rpn_anchors):
                lg, dl = out_map[lk], out_map[dk]
                _, a_cnt, gh, gw = lg.shape
                sc_flat = lg[0].transpose(1, 2, 0).reshape(-1)
                dl_flat = dl[0].reshape(a_cnt, 4, gh, gw).transpose(2, 3, 0, 1).reshape(-1, 4)
                kp = min(self.rpn_pre_topk, sc_flat.shape[0])
                idx = np.argpartition(-sc_flat, kp - 1)[:kp]
                idx = idx[np.argsort(-sc_flat[idx], kind="mergesort")]
                boxes = apply_deltas(anc[idx], dl_flat[idx])
                scores = sc_flat[idx]
                boxes[:, 0::2] = np.clip(boxes[:, 0::2], 0.0, float(valid_w))
                boxes[:, 1::2] = np.clip(boxes[:, 1::2], 0.0, float(valid_h))
                ok = ((boxes[:, 2] - boxes[:, 0]) > 0.0) & ((boxes[:, 3] - boxes[:, 1]) > 0.0)
                boxes, scores = boxes[ok], scores[ok]
                keep = nms_boxes(boxes, scores, 0.7)[: self.topk_props]
                all_b.append(boxes[keep])
                all_s.append(scores[keep])

        proposals = np.concatenate(all_b, axis=0)
        p_scores = np.concatenate(all_s, axis=0)
        order = np.argsort(-p_scores, kind="mergesort")[: self.topk_props]
        proposals = np.ascontiguousarray(proposals[order], dtype=np.float32)
        n_props = proposals.shape[0]

        cls_i = self.s2_cls_i
        box_i = self.s2_box_i

        if self.family == "FPN":
            g = self.roi_grid
            scales = (0.25, 0.125, 0.0625, 0.03125)
            areas = np.sqrt(np.maximum(0.0, proposals[:, 2] - proposals[:, 0]) *
                            np.maximum(0.0, proposals[:, 3] - proposals[:, 1]))
            lvls = np.clip(np.floor(4.0 + np.log2(areas / 224.0 + 1e-8)).astype(np.int32), 2, 5) - 2
            s2_rows = np.empty((n_props, 256 * 7 * 7), dtype=np.float32)

            for lvl in range(4):
                mask = lvls == lvl
                if not np.any(mask):
                    continue
                f_idx = self.feat_indices[lvl]
                if self.use_raw_s1:
                    is_hwc, feat_arr, feat_scale = self._feat_hwc_or_nchw(
                        s1_raw[f_idx], self.s1_out_meta[f_idx], self.s1_out_info[f_idx]
                    )
                else:
                    feat_arr = _to_nchw(s1_raw[f_idx], self.s1_out_meta[f_idx])[0]
                    is_hwc, feat_scale = False, 1.0

                lvl_boxes = np.ascontiguousarray(proposals[mask], dtype=np.float32)
                n_lvl = int(lvl_boxes.shape[0])
                if is_hwc and _ROI_OPS is not None and feat_arr.dtype in (np.int8, np.float32):
                    h_f, w_f, c_f = feat_arr.shape
                    feat_c = np.ascontiguousarray(feat_arr)
                    pooled = np.empty((n_lvl, c_f, 7, 7), dtype=np.float32)
                    fn = _ROI_OPS.roi_align_hwc_int8 if feat_c.dtype == np.int8 else _ROI_OPS.roi_align_hwc_f32
                    fn(feat_c.ctypes.data, h_f, w_f, c_f, lvl_boxes.ctypes.data, n_lvl,
                       float(scales[lvl]), 7, float(feat_scale), pooled.ctypes.data)
                    s2_rows[mask] = pooled.reshape(n_lvl, -1)
                elif is_hwc:
                    row_indices = np.flatnonzero(mask)
                    for j, ri in enumerate(row_indices):
                        s2_rows[ri] = roi_align_v2_hwc(feat_arr, lvl_boxes[j], scales[lvl], 7, feat_scale).reshape(-1)
                else:
                    row_indices = np.flatnonzero(mask)
                    for j, ri in enumerate(row_indices):
                        s2_rows[ri] = roi_align_v2_single(feat_arr, lvl_boxes[j], scales[lvl], 7).reshape(-1)

            total_hw = g * g
            if len(self.s2_in_meta) == 1:
                s2_inputs = [_quantize_hwc_rows_to_bsnn_dwh(s2_rows, total_hw, self.s2_in_meta[0])]
            else:
                n_chunks = len(self.s2_in_meta)
                ch_per = s2_rows.shape[1] // n_chunks
                s2_inputs = [
                    _quantize_hwc_rows_to_bsnn_dwh(
                        s2_rows[:, k * ch_per : (k + 1) * ch_per], total_hw, self.s2_in_meta[k]
                    )
                    for k in range(n_chunks)
                ]
            for _ in range(max(0, warmup)):
                _ = self.stage2.inference(s2_inputs)
            s2_times = []
            s2_raw = None
            for _ in range(max(1, runs)):
                t0 = time.perf_counter()
                s2_raw = self.stage2.inference(s2_inputs)
                s2_times.append((time.perf_counter() - t0) * 1000.0)
            s2_med_ms = float(np.median(s2_times))
            cls_4d = _to_nchw(s2_raw[cls_i], self.s2_out_meta[cls_i])
            box_4d = _to_nchw(s2_raw[box_i], self.s2_out_meta[box_i])
            cls_logits = cls_4d[0].transpose(1, 2, 0).reshape(-1, 81)[:n_props]
            bbox_deltas = box_4d[0].transpose(1, 2, 0).reshape(-1, 320)[:n_props]
        else:
            pool_sz = 14 if self.family == "C4" else 7
            f_idx = self.feat_indices[0]
            if self.use_raw_s1:
                is_hwc, feat_arr, feat_scale = self._feat_hwc_or_nchw(
                    s1_raw[f_idx], self.s1_out_meta[f_idx], self.s1_out_info[f_idx]
                )
            else:
                feat_arr = _to_nchw(s1_raw[f_idx], self.s1_out_meta[f_idx])[0]
                is_hwc, feat_scale = False, 1.0

            if is_hwc and _ROI_OPS is not None and feat_arr.dtype in (np.int8, np.float32):
                h_f, w_f, c_f = feat_arr.shape
                feat_c = np.ascontiguousarray(feat_arr)
                pooled_all = np.empty((n_props, c_f, pool_sz, pool_sz), dtype=np.float32)
                fn = _ROI_OPS.roi_align_hwc_int8 if feat_c.dtype == np.int8 else _ROI_OPS.roi_align_hwc_f32
                fn(feat_c.ctypes.data, h_f, w_f, c_f, proposals.ctypes.data, n_props,
                   0.0625, pool_sz, float(feat_scale), pooled_all.ctypes.data)
            elif is_hwc:
                pooled_all = np.stack(
                    [roi_align_v2_hwc(feat_arr, proposals[i], 0.0625, pool_sz, feat_scale) for i in range(n_props)],
                    axis=0,
                )
            else:
                pooled_all = np.stack(
                    [roi_align_v2_single(feat_arr, proposals[i], 0.0625, pool_sz) for i in range(n_props)],
                    axis=0,
                )

            cls_logits = np.empty((n_props, 81), dtype=np.float32)
            bbox_deltas = np.empty((n_props, 320), dtype=np.float32)
            t_s2_sum = 0.0
            for i in range(n_props):
                s2_in = _quantize_nchw_to_bsnn_dwh(pooled_all[i : i + 1], self.s2_in_meta[0])
                t0 = time.perf_counter()
                s2_raw = self.stage2.inference([s2_in])
                t_s2_sum += (time.perf_counter() - t0) * 1000.0
                cls_logits[i] = _to_nchw(s2_raw[cls_i], self.s2_out_meta[cls_i]).reshape(81)
                bbox_deltas[i] = _to_nchw(s2_raw[box_i], self.s2_out_meta[box_i]).reshape(320)
            s2_med_ms = t_s2_sum

        # Fast R-CNN Softmax + class-specific bbox decode + per-class NMS
        lg = cls_logits - cls_logits.max(axis=1, keepdims=True)
        probs = np.exp(lg)
        probs = probs / probs.sum(axis=1, keepdims=True)
        fg_probs = probs[:, :80]
        decoded = apply_deltas(proposals, bbox_deltas, weights=BBOX_REG_WEIGHTS).reshape(n_props, 80, 4)
        decoded[:, :, 0::2] = np.clip(decoded[:, :, 0::2], 0.0, float(valid_w))
        decoded[:, :, 1::2] = np.clip(decoded[:, :, 1::2], 0.0, float(valid_h))

        r_idx, c_idx = np.where(fg_probs > score_thresh)
        if r_idx.size == 0:
            return [], s1_med_ms, s2_med_ms
        cb, cs, cc = decoded[r_idx, c_idx], fg_probs[r_idx, c_idx], c_idx
        dets = []
        for c in np.unique(cc):
            m = cc == c
            k = nms_boxes(cb[m], cs[m], nms_thresh)
            for box, sc in zip(cb[m][k], cs[m][k]):
                dets.append((box / scale, float(sc), int(c)))
        dets.sort(key=lambda x: -x[1])
        return dets[:100], s1_med_ms, s2_med_ms


def draw_detections(img_bgr, dets, vis_thresh=0.5):
    vis = img_bgr.copy()
    for box, score, cid in dets:
        if score < vis_thresh:
            continue
        x1, y1, x2, y2 = [int(round(v)) for v in box]
        color = ((cid * 67) % 255, (cid * 131 + 80) % 255, (cid * 197 + 160) % 255)
        cv2.rectangle(vis, (x1, y1), (x2, y2), color, 2)
        label = f"{COCO_CLASSES[cid]} {score:.2f}"
        (tw, th), _ = cv2.getTextSize(label, cv2.FONT_HERSHEY_SIMPLEX, 0.5, 1)
        cv2.rectangle(vis, (x1, max(0, y1 - th - 6)), (x1 + tw + 4, y1), color, -1)
        cv2.putText(vis, label, (x1 + 2, max(th + 2, y1 - 3)),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)
    return vis


def main():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    plat = _detect_platform()
    model_root = os.path.normpath(os.path.join(base_dir, f"../../model/{plat}"))
    default_img = os.path.normpath(os.path.join(base_dir, "../../test_data/bus.jpg"))

    parser = argparse.ArgumentParser(description="Faster R-CNN Two-Stage PyBSNN Demo (C1200)")
    parser.add_argument("--variant", default="faster_rcnn_R_50_FPN_3x", choices=ALL_VARIANTS)
    parser.add_argument("--stage1", default=None, help="Explicit Stage 1 model dir or .meta")
    parser.add_argument("--stage2", default=None, help="Explicit Stage 2 model dir or .meta")
    parser.add_argument("--image", default=default_img)
    parser.add_argument("--output", default="pybsnn_result.jpg")
    parser.add_argument("--vis-thresh", type=float, default=0.5)
    parser.add_argument("--warmup", type=int, default=2)
    parser.add_argument("--runs", type=int, default=5)
    parser.add_argument("--all", action="store_true", help="Run all 10 Faster R-CNN variants")
    args = parser.parse_args()

    img = cv2.imread(args.image)
    if img is None:
        print(f"Error: Failed to read image {args.image}", file=sys.stderr)
        sys.exit(1)

    variants = ALL_VARIANTS if args.all else [args.variant]
    for v in variants:
        s1_dir = args.stage1 if (args.stage1 and not args.all) else os.path.join(model_root, f"{v}_stage1-{plat}")
        s2_dir = args.stage2 if (args.stage2 and not args.all) else os.path.join(model_root, f"{v}_stage2-{plat}")
        print(f"Running Faster R-CNN PyBSNN Demo ({v})...")
        demo = FasterRCNNBSNNDemo(s1_dir, s2_dir)
        dets, s1_ms, s2_ms = demo.infer(img, warmup=args.warmup, runs=args.runs)
        vis_dets = [d for d in dets if d[1] >= args.vis_thresh]
        npu_ms = s1_ms + s2_ms
        print(
            f"-> [{v}] Stage1={s1_ms:.2f} ms, Stage2={s2_ms:.2f} ms, "
            f"Total NPU={npu_ms:.2f} ms ({1000.0 / npu_ms:.2f} FPS), dets(>={args.vis_thresh})={len(vis_dets)}"
        )
        for idx, (box, sc, cid) in enumerate(vis_dets[:10]):
            print(f"   [{idx}] {COCO_CLASSES[cid]:14s} {sc:.3f} {[round(float(x), 1) for x in box]}")
        if not args.all or v == "faster_rcnn_R_50_FPN_3x":
            vis = draw_detections(img, dets, vis_thresh=args.vis_thresh)
            cv2.imwrite(args.output, vis)
            print(f"-> Saved visualization to {args.output}")


if __name__ == "__main__":
    main()
