#!/bin/sh
set -e

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$SCRIPT_DIR"

detect_platform() {
    if [ -n "${BST_PLATFORM:-}" ]; then
        echo "$BST_PLATFORM" | tr '[:upper:]' '[:lower:]'
        return
    fi
    _info=""
    for _f in /proc/device-tree/compatible /proc/device-tree/model /etc/os-release; do
        [ -r "$_f" ] && _info="$_info $(tr '\000' ' ' < "$_f" 2>/dev/null || true)"
    done
    _info="$_info $(uname -a 2>/dev/null || true)"
    case "$(printf '%s' "$_info" | tr '[:upper:]' '[:lower:]')" in
        *a1000*) echo "a1000" ;;
        *)       echo "c1200" ;;
    esac
}

PLATFORM=""
if [ "${1:-}" = "a1000" ] || [ "${1:-}" = "-A1000" ] || [ "${1:-}" = "-a1000" ]; then
    PLATFORM="a1000"; shift
elif [ "${1:-}" = "c1200" ] || [ "${1:-}" = "-C1200" ] || [ "${1:-}" = "-c1200" ]; then
    PLATFORM="c1200"; shift
else
    PLATFORM=$(detect_platform)
fi

BIN=""
for cand in \
    "$SCRIPT_DIR/../prebuild/faster_rcnn-$PLATFORM" \
    "$SCRIPT_DIR/build-$PLATFORM/faster_rcnn-$PLATFORM" \
    "$SCRIPT_DIR/build/faster_rcnn-$PLATFORM" \
    "$SCRIPT_DIR/build/faster_rcnn_det"; do
    if [ -x "$cand" ]; then
        BIN="$cand"
        break
    fi
done
if [ -z "$BIN" ]; then
    echo "faster_rcnn-$PLATFORM binary not found. Run ./build.sh $PLATFORM in SDK container first." >&2
    exit 1
fi

MODEL_ROOT="$SCRIPT_DIR/../../model/$PLATFORM"
IMG="$SCRIPT_DIR/../../test_data/bus.jpg"
mkdir -p "$SCRIPT_DIR/output"

ALL_VARIANTS="faster_rcnn_R_50_C4_1x faster_rcnn_R_50_DC5_1x faster_rcnn_R_50_FPN_1x faster_rcnn_R_50_C4_3x faster_rcnn_R_50_DC5_3x faster_rcnn_R_50_FPN_3x faster_rcnn_R_101_C4_3x faster_rcnn_R_101_DC5_3x faster_rcnn_R_101_FPN_3x faster_rcnn_X_101_32x8d_FPN_3x"

if [ "${1:-}" = "--all" ]; then
    for v in $ALL_VARIANTS; do
        echo "============== Running Faster R-CNN ($v, $PLATFORM) =============="
        "$BIN" \
            --m1 "$MODEL_ROOT/${v}_stage1-$PLATFORM" \
            --m2 "$MODEL_ROOT/${v}_stage2-$PLATFORM" \
            -i "$IMG" \
            -o "$SCRIPT_DIR/output/${v}_bus.jpg" \
            -w 2 -n 5
    done
else
    VARIANT="${1:-faster_rcnn_R_50_FPN_3x}"
    echo "============== Running Faster R-CNN ($VARIANT, $PLATFORM) =============="
    "$BIN" \
        --m1 "$MODEL_ROOT/${VARIANT}_stage1-$PLATFORM" \
        --m2 "$MODEL_ROOT/${VARIANT}_stage2-$PLATFORM" \
        -i "$IMG" \
        -o "$SCRIPT_DIR/output/${VARIANT}_bus.jpg" \
        -w 5 -n 20
fi
