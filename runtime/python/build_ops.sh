#!/bin/bash
set -euo pipefail
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ARCH="$(uname -m | tr '[:upper:]' '[:lower:]')"
FLAGS="-O3 -shared -fPIC -std=c++17"
if [ "$ARCH" = "aarch64" ] || [ "$ARCH" = "arm64" ]; then
    FLAGS="$FLAGS -march=armv8.2-a+fp16"
fi
g++ $FLAGS "$DIR/roi_align_ops.cpp" -o "$DIR/libroi_align_ops.so"
echo "Built $DIR/libroi_align_ops.so"
