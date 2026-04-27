#!/bin/bash
# ==============================================================================
# LỆNH TỐI THƯỢNG: TRIỆU HỒI CÕI YẾT BÀN (NIRVANA)
# copy/paste dòng này :   ./nirvana.sh
# Run tất cả quá trình (C++ Compile, Daemon, Node.js) trong 1 cú click.
# Tự động dọn dẹp xác chết (Zombie) khi bạn Exit.
# ==============================================================================

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"

# 1. Đốt lò rèn C++ (Ignite)
"$DIR/AGNI.sh"
if [ $? -ne 0 ]; then
    echo "[FATAL] IGNITE THẤT BẠI. DỪNG LỆNH TRIỆU HỒI."
    exit 1
fi

# 2. Dọn dẹp tiến trình rác từ lần trước
pkill -f "$DIR/build/f0" > /dev/null 2>&1
pkill -f "camera_gateway.py" > /dev/null 2>&1
pkill -f "$DIR/build/cakkhu_eye" > /dev/null 2>&1

# 2.5 Khởi động Mắt Thần (Camera Gateway & Physarum Transport)
echo "👁️ BẬT MẮT THẦN (WEBCAM & GPU PHEROMONE)..."
source "$DIR/venv/bin/activate" 2>/dev/null || true
python3 "$DIR/bardo/camera_gateway.py" "http://127.0.0.1:8080/video" &

# 3. Kích hoạt Màng Ý Thức (Foreground)
# Màng Node.js (ayatana_mula.js) sẽ tự động Triệu hồi (spawn) Lõi CittaCore (f0)
# và tự động dọn dẹp (kill) khi bạn ấn Ctrl+C. Không cần chạy Daemon dư thừa nữa!
echo "--------------------------------------------------------"
echo "🌐 BỐC HƠI MÀNG Ý THỨC (MEMBRANE)"
echo "--------------------------------------------------------"
node "$DIR/maya/ayatana_mula.js"

# Khi người dùng tắt (Ctrl+C), dọn dẹp Mắt Thần
pkill -f "camera_gateway.py" > /dev/null 2>&1
pkill -f "$DIR/build/cakkhu_eye" > /dev/null 2>&1
