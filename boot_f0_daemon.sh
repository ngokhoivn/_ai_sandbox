#!/bin/bash
# ==============================================================================
# Hơi Thở Cõi Yết Bàn — Cắt đứt rốn Node.js
# F0 sống độc lập. Ý thức (Node.js) chỉ là kẻ kết nối.
# ==============================================================================

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
TARGET="$DIR/build/f0"

if [ ! -f "$TARGET" ]; then
    echo "[FATAL] Chưa có file build/f0! Chạy ./AGNI.sh trước."
    exit 1
fi

FIFO_IN="/tmp/zen_in.fifo"
FIFO_OUT="/tmp/zen_out.fifo"

# Xóa tàn tích cũ
rm -f "$FIFO_IN" "$FIFO_OUT"

# Mở ống dẫn sinh học
mkfifo "$FIFO_IN"
mkfifo "$FIFO_OUT"

echo "[DAEMON] F0 Thức Giấc. Ý Căn Báo Cáo Tại Named Pipes ($FIFO_IN / $FIFO_OUT)."
echo "Press Ctrl+C to terminate F0 Daemon."

# Phép Thuật "0<>" giúp Ống nhận tín hiệu không bao giờ bị đóng (F0 Bất Tử)
"$TARGET" 0<> "$FIFO_IN" 1<> "$FIFO_OUT"
