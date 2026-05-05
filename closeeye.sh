#!/bin/bash
# ==============================================================================
# LỆNH: CƯỠNG BỨC ĐÓNG MẮT KAYA (FORCE CLOSE EYE)
# ==============================================================================

echo "🛡️ Đang cưỡng bức đóng Mắt Kaya (IP Webcam)..."

# 1. Gửi broadcast dừng server (Dành cho các bản Pro/Hỗ trợ)
adb shell am broadcast -a com.pas.webcam.control.STOP > /dev/null 2>&1

# 2. Cưỡng bức dừng toàn bộ tiến trình của App
adb shell am force-stop com.pas.webcam
echo "[*] Đã thực hiện lệnh Force Stop."

# 3. Xóa forward port để giải phóng băng thông ADB
adb forward --remove tcp:8080 > /dev/null 2>&1
echo "[*] Đã gỡ bỏ Forward Port 8080."

# 4. Cưỡng bức tắt màn hình (Keyevent 223 - Sleep)
# 223 đảm bảo màn hình sẽ tắt, không bị tình trạng bật ngược như 26.
adb shell input keyevent 223
echo "✅ Hoàn tất! Hệ thống đã được dọn dẹp và màn hình đã tắt."
