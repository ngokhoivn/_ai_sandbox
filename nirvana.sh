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

# 2. Dọn xác ma (Zombie Daemon) từ lần chạy hỏng trước đó
pkill -f "$DIR/build/f0 0<>" > /dev/null 2>&1

# 3. Kích hoạt F0 Daemon chạy ngầm (Background)
echo "[NIRVANA] Đưa F0 vào trạng thái ngủ đông dưới đáy biển sâu..."
"$DIR/boot_f0_daemon.sh" > /dev/null 2>&1 &
sleep 0.5 # Chờ Cống mở

# 4. Khi bạn ấn Ctrl+C hoặc thoát Node.js, kịch bản tự động lôi cổ F0 lên cắt tiết
trap "echo -e '\n[NIRVANA] Màng bị ngắt (Ctrl+C). Tạm cho F0 ngủ đông (Ký ức vẫn an toàn trong state/.f0_eeprom.bin)...'; pkill -f \"$DIR/build/f0 0<>\"; exit 0" SIGINT SIGTERM EXIT

# 5. Kích hoạt Màng Ý Thức (Foreground)
echo "--------------------------------------------------------"
echo "🌐 BỐC HƠI MÀNG Ý THỨC (MEMBRANE)"
echo "--------------------------------------------------------"
node "$DIR/maya/ayatana/ayatana_mula.js"
