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

# 2.5 Khởi động Python Gateway (Foreground — Điểm vào DUY NHẤT)
# Python sẽ tự spawn f0 và cakkhu_eye bên trong.
echo "--------------------------------------------------------"
echo "🧠 TRIỆU HỒI BARDO GATEWAY (PYTHON KHỔ HẠNH)"
echo "--------------------------------------------------------"
echo "[*] Thong ong cap quang ADB (Port 8080)..."
adb forward tcp:8080 tcp:8080 || true

echo "[*] Tự động bật IP Webcam trên Samsung..."
adb shell am broadcast -a com.pas.webcam.control.START > /dev/null 2>&1 || true
sleep 1 # Đợi server camera khởi động

source "$DIR/venv/bin/activate" 2>/dev/null || true

# Tự động dò tìm Mắt Thần. Nếu mất kết nối, tự chuyển sang giả lập.
if curl -s --connect-timeout 1 http://127.0.0.1:8080/shot.jpg >/dev/null; then
    python3 "$DIR/bardo/camera_gateway.py" "http://127.0.0.1:8080/shot.jpg"
else
    echo "[!] Không tìm thấy IP Webcam (A10). Chuyển sang chế độ giả lập (Simulated Mắt Thần)..."
    python3 "$DIR/bardo/camera_gateway.py" "sim"
fi

# Khi người dùng tắt (Ctrl+C), dọn dẹp Mắt Thần và CittaCore
pkill -f "camera_gateway.py" > /dev/null 2>&1
pkill -f "$DIR/build/cakkhu_eye" > /dev/null 2>&1
pkill -f "$DIR/build/f0" > /dev/null 2>&1

echo "[*] Tự động tắt IP Webcam trên Samsung..."
adb shell am broadcast -a com.pas.webcam.control.STOP > /dev/null 2>&1 || true
