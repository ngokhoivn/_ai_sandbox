#!/bin/bash

echo "=========================================="
echo "    KAYA PURIFICATION (ITEL DEBLOAT)     "
echo "=========================================="
echo "CẢNH BÁO: Tập lệnh này sẽ gỡ bỏ hầu hết các ứng dụng"
echo "không cần thiết trên máy Itel của bạn."
echo "Chỉ giữ lại Core System, Settings, Wi-Fi và IP Webcam."
echo ""
echo "Nhấn ENTER để bắt đầu thanh tẩy (hoặc Ctrl+C để hủy)..."
read -r

# Hàm gỡ cài đặt an toàn (cho user 0)
uninstall_pkg() {
    local pkg=$1
    echo "Đang gỡ bỏ: $pkg..."
    adb shell pm uninstall -k --user 0 "$pkg" >/dev/null 2>&1
    if [ $? -eq 0 ]; then
        echo "  -> Đã xóa"
    else
        echo "  -> Không tìm thấy hoặc lỗi"
    fi
}

echo "--- BẮT ĐẦU ---"

# 1. Ứng dụng đặc thù Itel / Transsion / Bloatware
itel_bloat=(
    "com.transsnet.store"     # PalmStore
    "net.bat.store"           # AHA Games
    "com.transsion.phoenix"   # Phoenix Browser
    "com.transsion.carlcare"  # Carlcare
    "com.transsion.xshare"    # XShare
    "com.transsion.hilauncher" # Ghi chú: Rất cẩn thận với launcher. Nếu xóa, máy có thể đen màn hình. Tạm thời KHÔNG XÓA launcher mặc định.
    "com.transsion.fmradio"   # FM Radio
    "com.transsion.deskclock" # Clock
    "com.transsion.calculator" # Calculator
    "com.transsion.compass"   # Compass
    "com.transsion.magazinelock" # Tạp chí màn hình khóa
    "com.talpa.share"
    "com.rlk.weathers"        # Weather
)

# 2. Ứng dụng Google (Gỡ để nhẹ máy, vì ta chỉ cần máy quay)
google_bloat=(
    "com.google.android.youtube"
    "com.google.android.apps.youtube.music"
    "com.google.android.apps.maps"
    "com.google.android.apps.photos"
    "com.google.android.apps.tachyon" # Google Duo / Meet
    "com.google.android.videos"       # Google Play Movies
    "com.google.android.music"        # Google Play Music
    "com.google.android.apps.podcasts"
    "com.google.android.apps.docs"    # Google Drive
    "com.google.android.keep"         # Google Keep
    "com.google.android.calendar"     # Google Calendar
    "com.android.chrome"              # Google Chrome
    "com.google.android.gm"           # Gmail
    "com.google.android.googlequicksearchbox" # Google App (Tìm kiếm)
)

# 3. Mạng xã hội / Ứng dụng rác cài sẵn
social_bloat=(
    "com.facebook.katana"
    "com.facebook.system"
    "com.facebook.appmanager"
    "com.facebook.services"
    "com.instagram.android"
    "com.zhiliaoapp.musically" # TikTok
    "com.whatsapp"
    "com.snapchat.android"
)

# Tiến hành gỡ
echo "[1/3] Gỡ bỏ phần mềm rác của hãng..."
for pkg in "${itel_bloat[@]}"; do
    uninstall_pkg "$pkg"
done

echo "[2/3] Gỡ bỏ các dịch vụ Google không cần thiết..."
for pkg in "${google_bloat[@]}"; do
    uninstall_pkg "$pkg"
done

echo "[3/3] Gỡ bỏ Mạng xã hội và ứng dụng khác..."
for pkg in "${social_bloat[@]}"; do
    uninstall_pkg "$pkg"
done

echo "=========================================="
echo "✅ HOÀN TẤT THANH TẨY!"
echo "Lưu ý: Không gỡ com.android.systemui, com.android.settings,"
echo "và bàn phím để máy vẫn thao tác được."
echo "Camera (com.pas.webcam) đã được giữ nguyên."
echo "Khởi động lại máy Itel để áp dụng triệt để."
echo "Lệnh khởi động lại: adb reboot"
echo "=========================================="
