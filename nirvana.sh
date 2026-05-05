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
pkill -f "bardo_daemon.py" > /dev/null 2>&1
pkill -f "$DIR/build/cakkhu_eye" > /dev/null 2>&1

# 2.5 Khởi động Python Gateway (Foreground — Điểm vào DUY NHẤT)
# Python sẽ tự spawn f0 và cakkhu_eye bên trong.
echo "--------------------------------------------------------"
echo "🧠 TRIỆU HỒI BARDO GATEWAY (PYTHON KHỔ HẠNH)"
echo "--------------------------------------------------------"
echo "[*] Thong ong cap quang ADB (Port 8080)..."
adb forward tcp:8080 tcp:8080 || true

echo "[*] Kiểm tra kết nối IP Webcam..."
if ! curl -s --connect-timeout 2 http://127.0.0.1:8080/shot.jpg >/dev/null; then
    echo "[!] IP Webcam chưa chạy. Tiến hành đánh thức màn hình bằng openeye.sh..."
    "$DIR/openeye.sh"
    sleep 1
else
    echo "[+] IP Webcam đã mở sẵn."
fi

source "$DIR/venv/bin/activate" 2>/dev/null || true

# Tự động dò tìm Mắt Thần. Nếu mất kết nối, tự chuyển sang giả lập.
if curl -s --connect-timeout 1 http://127.0.0.1:8080/shot.jpg >/dev/null; then
    python3 "$DIR/maya/bardo_daemon.py" "http://127.0.0.1:8080/shot.jpg"
else
    echo "[!] Không tìm thấy IP Webcam (A10). Chuyển sang chế độ giả lập (Simulated Mắt Thần)..."
    python3 "$DIR/maya/bardo_daemon.py" "sim"
fi

# Khi người dùng tắt (Ctrl+C), dọn dẹp Mắt Thần và CittaCore
pkill -f "bardo_daemon.py" > /dev/null 2>&1
pkill -f "$DIR/build/cakkhu_eye" > /dev/null 2>&1
pkill -f "$DIR/build/f0" > /dev/null 2>&1

# Canh gác trì hoãn: Đợi 5 phút, nếu không ai dùng lại thì mới tắt Mắt.
# Nếu user mở lại nirvana.sh trong 5 phút → bardo_daemon sẽ chạy lại → watchdog tự hủy.
WATCHDOG_DELAY=300  # 10 phút (giây)
echo "[*] Mắt Kaya sẽ tự đóng sau 5 phút nếu không được triệu hồi lại..."
(
    sleep $WATCHDOG_DELAY
    # Kiểm tra: thử lấy 1 frame từ camera. Nếu thất bại → không ai dùng → tắt Mắt
    if ! curl -s --connect-timeout 2 http://127.0.0.1:8080/shot.jpg > /dev/null 2>&1; then
        echo "[WATCHDOG] 5 phút đã qua. Camera không phản hồi. Đóng Mắt Kaya..."
        "$DIR/closeeye.sh"
    else
        echo "[WATCHDOG] Camera vẫn đang hoạt động. Hủy lệnh đóng Mắt."
    fi
) &
disown  # Tách watchdog khỏi shell cha để nó sống sót sau khi terminal đóng