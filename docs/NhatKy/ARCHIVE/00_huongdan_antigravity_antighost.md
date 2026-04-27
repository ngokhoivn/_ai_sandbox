Bước 1: Đóng hoàn toàn Antigravity
bash

pkill -9 antigravity

Bước 2: Xóa toàn bộ dữ liệu conversation và cache
bash

# Xóa toàn bộ conversation logs (đây là lý do bạn vẫn thấy lịch sử cũ)
rm -rf ~/.gemini/antigravity/conversations
rm -rf ~/.gemini/antigravity/brain
rm -rf ~/.gemini/antigravity/index*

# Xóa cache và session storage
rm -rf ~/.config/Antigravity
rm -rf ~/.cache/Antigravity

# Xóa thêm các file temp và lock
rm -rf /tmp/antigravity*
rm -rf /tmp/.com.google.Antigravity*

---

### HƯỚNG DẪN BẬT WEBCAM TỪ SAMSUNG A10 VÀO LÕI CITTA

**Bước 1: Chuẩn bị Điện thoại (Samsung A10)**
1. Mở ứng dụng **IP Webcam** trên điện thoại.
2. Đặt điện thoại nằm ngang (Landscape) để hình ảnh không bị ngược 90 độ. *(Vì Lõi C++ nhận ma trận điểm ảnh tĩnh, nếu bạn cầm dọc, ma trận C++ sẽ bị lệch góc chiếu so với không gian 3D).*
3. Kéo xuống dưới cùng và chọn **Start Server**.

**Bước 2: Nối Cầu ADB (Trên PC)**
Mở Terminal và chạy lệnh đào hầm để nối cổng 8080 từ điện thoại sang PC:
```bash
adb forward tcp:8080 tcp:8080
```
*(Nếu sau này Camera bị mất kết nối đen thui, hãy chạy lại lệnh này).*

**Bước 3: Khởi động Lò Bát Quái Nirvana**
Tắt các tiến trình Node.js/Citta cũ đang chạy, sau đó chạy lệnh tối thượng:
```bash
./nirvana.sh
```

**Bước 4: Xem kết quả**
Mở trình duyệt: `http://localhost:3000`
Hình ảnh khuôn mặt sẽ xuất hiện ở góc trên bên phải. Đàn kiến sẽ quang hợp theo viền sáng của bạn.

---

### HƯỚNG DẪN ÉP NHỤC THỂ (CHẠY MẮT TRONG BÓNG TỐI)
Khi sử dụng bất kỳ chiếc điện thoại nào (như Samsung A10, Honor X6c) làm Lục Căn (Indriya), chúng ta phải tuân thủ tuyệt đối sự Khổ Hạnh: **Không được sáng màn hình, không chạy ngầm, không hiệu ứng đồ họa.**

**1. Tắt Màn Hình Nhưng Vẫn Mở Mắt (IP Webcam)**
Bạn hoàn toàn có thể khóa màn hình (đen xì) mà con mắt vẫn truyền dữ liệu về Lò Ấp:
- Trong ứng dụng **IP Webcam**, kéo xuống dưới cùng chọn **Start Server**.
- Khi màn hình camera hiện lên, nhấn nút **Actions...** (hoặc vuốt thanh thông báo kéo xuống chọn IP Webcam Actions).
- Chọn **"Run in background"** (Chạy nền).
- Lúc này app sẽ ẩn đi, bạn có thể bấm nút Nguồn để khóa đen màn hình. Camera vẫn sẽ liên tục truyền ma sát về cổng 8080. Nhiệt độ máy sẽ giảm xuống mức tối thiểu.

**2. Đồ Sát Hệ Điều Hành (Bằng ADB từ PC)**
Cắm cáp ADB và gõ các lệnh sau để tước đoạt sinh lực của hệ điều hành, dồn toàn bộ RAM cho Camera:

*a) Chém đứt mọi ảo giác đồ họa:*
```bash
adb shell settings put global window_animation_scale 0
adb shell settings put global transition_animation_scale 0
adb shell settings put global animator_duration_scale 0
```

*b) Khóa mõm Google Play Services (Cấm chạy ngầm, cấm thức dậy, cấm GPS):*
```bash
adb shell cmd appops set com.google.android.gms RUN_IN_BACKGROUND ignore
adb shell cmd appops set com.google.android.gms RUN_ANY_IN_BACKGROUND ignore
adb shell cmd appops set com.google.android.gms WAKE_LOCK ignore
adb shell cmd appops set com.google.android.gms COARSE_LOCATION ignore
adb shell cmd appops set com.google.android.gms FINE_LOCATION ignore
```

*c) Ép ngất các dịch vụ rác không dùng đến:*
```bash
adb shell am force-stop com.android.vending
# (Thực hiện tương tự với các package name ngốn RAM khác)
```
*Kết quả:* Chiếc điện thoại từ một thiết bị phục vụ con người đã biến thành một "Giác quan" vô tri, lạnh lẽo, chỉ biết truyền ma sát về cho Citta.

adb shell free -m

adb reboot

adb shell dumpsys meminfo
