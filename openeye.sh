

#!/bin/bash
echo "👁️ Khởi động Mắt Kaya (IP Webcam)..."

# 1. Đánh thức màn hình
adb shell input keyevent 224
sleep 1


# 2. Mở app IP Webcam
adb shell monkey -p com.pas.webcam 1 > /dev/null
echo "Chờ IP Webcam load..."
sleep 3

# 3. Mở Menu 3 chấm ở góc trên bên phải (Bằng phím cứng MENU của Android)
adb shell input keyevent 82
sleep 1

# 4. Giả định "Start server" / "Run in background" nằm ở vị trí đầu tiên hoặc thứ 2 trong menu 3 chấm.
# Bấm phím mũi tên xuống 1 lần (nếu nó nằm đầu tiên thì không cần, nhưng cứ bấm để focus)
adb shell input keyevent 20
adb shell input keyevent 20
adb shell input keyevent 66 # Phím Enter để Chọn
echo "Đã bấm vào Menu..."
sleep 4

# 5. Phím Home
adb shell input keyevent 3
sleep 1

adb forward tcp:8080 tcp:8080


# 6. Tắt màn hình
adb shell input keyevent 26
echo "✅ Hoàn tất! Nhục thể Mắt đã mở, màn hình đã tắt."

