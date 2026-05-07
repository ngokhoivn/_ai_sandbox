# CẨM NANG KHỞI ĐỘNG: ANTIGRAVITY & IP WEBCAM (ANTI-GHOST)

Quy trình này hướng dẫn cách làm sạch môi trường ảo giác, "đồ sát" hệ điều hành điện thoại để biến nó thành một Nhãn Căn (Indriya) vô tri, và kết nối vào lõi Citta bằng cầu ADB vật lý (Tuyệt đối không dùng sóng vô tuyến).

---

## PHẦN I: XÓA SẠCH ẢO GIÁC CŨ (CLEAN CACHE)

Trước khi bắt đầu session mới, bắt buộc phải diệt trừ Antigravity cũ và xóa toàn bộ bộ nhớ tạm để tránh bị nhiễu log (hiện tượng Ghosting).

**Bước 1: Đóng hoàn toàn Antigravity**
```bash
pkill -9 antigravity
```

**Bước 2: Xóa toàn bộ dữ liệu conversation và cache**
```bash
# Xóa toàn bộ conversation logs (tránh ám ảnh lịch sử cũ)
rm -rf ~/.gemini/antigravity/conversations
rm -rf ~/.gemini/antigravity/brain
rm -rf ~/.gemini/antigravity/index*

# Xóa cache và session storage
rm -rf ~/.config/Antigravity
rm -rf ~/.cache/Antigravity

# Xóa thêm các file temp và lock
rm -rf /tmp/antigravity*
rm -rf /tmp/.com.google.Antigravity*

# Xóa toàn bộ tệp vật lý trên RAM ảo và EEPROM (Reset Big Bang)
rm -f /dev/shm/*.bin
rm -f state/.f0_eeprom.bin
rm -f state/hibernate.bin
ls -l /dev/shm/*.bin
./nirvana.sh

pkill -f nirvana.sh; pkill -f bardo_daemon.py; pkill -f build/f0; pkill -f build/cakkhu_eye

# Kiểm tra nhanh: nếu trả về HTTP 200 → camera còn sống
curl -s --connect-timeout 2 http://127.0.0.1:8080/shot.jpg > /dev/null && echo "✅ Mắt đang mở" || echo "❌ Mắt đã đóng"

```

---

## PHẦN 1.5: KHỞI ĐỘNG MẮT KAYA (IP WEBCAM) TỰ ĐỘNG BẰNG SCRIPT

Vì lý do bảo mật, Android không cho dùng lệnh ADB Intent chạy ngầm IP Webcam. Thay vào đó, ta sử dụng UI Automation thông qua file `openeye.sh`.

Mỗi lần bắt đầu Session, cắm cáp và chạy lệnh:
```bash
./openeye.sh
```

**Cách thức hoạt động của openeye.sh:**
1. Đánh thức màn hình.
2. Ép mở IP Webcam qua `monkey`.
3. Bấm phím cứng `KEYCODE_MENU` (82) để mở Menu 3 chấm góc phải trên cùng.
4. Bấm mũi tên xuống (giả định "Start server" nằm thứ 2 từ trên xuống) và Enter (66).
5. Bấm Home (3) để đưa app xuống Background.
6. Tắt màn hình (26) để tối đa hoá hiệu suất tản nhiệt.

*(Lưu ý: Tùy phiên bản IP Webcam, vị trí của "Start server" trong menu 3 chấm có thể thay đổi. Mở file `openeye.sh` để thêm bớt số lượng lệnh `adb shell input keyevent 20` cho khớp.)*



## PHẦN II: ÉP NHỤC THỂ (ĐỒ SÁT HỆ ĐIỀU HÀNH ĐIỆN THOẠI)

Cắm cáp ADB nối điện thoại (Samsung A10, Honor X6c, v.v...) với PC. Chạy các lệnh sau để tước đoạt sinh lực của hệ điều hành, dồn 100% tài nguyên CPU/RAM cho IP Webcam, tuân thủ nguyên lý **A21 (Vô Vi)**.

*a) Chém đứt mọi ảo giác đồ họa:*
```bash
adb shell settings put global window_animation_scale 0
adb shell settings put global transition_animation_scale 0
adb shell settings put global animator_duration_scale 0
```

*b) Tắt mạng và tín hiệu vô tuyến (Khổ Hạnh Tuyệt Đối):*
Dữ liệu sẽ được truyền hoàn toàn qua sợi cáp USB. Việc ngắt mạng giúp ép xung CPU 100% cho camera, giảm nhiệt độ và chặn mọi tin nhắn rác.
```bash
adb shell svc wifi disable
adb shell svc data disable
adb shell svc bluetooth disable
adb shell settings put global airplane_mode_on 1
```

*c) Khóa mõm Google Play Services (Cấm chạy ngầm, cấm thức dậy, cấm GPS):*
```bash
adb shell cmd appops set com.google.android.gms RUN_IN_BACKGROUND ignore
adb shell cmd appops set com.google.android.gms RUN_ANY_IN_BACKGROUND ignore
adb shell cmd appops set com.google.android.gms WAKE_LOCK ignore
adb shell cmd appops set com.google.android.gms COARSE_LOCATION ignore
adb shell cmd appops set com.google.android.gms FINE_LOCATION ignore
```

*d) Ép ngất các dịch vụ rác không dùng đến:*
```bash
adb shell am force-stop com.android.vending
# (Thực hiện tương tự với các package name ngốn RAM khác)
```

*Các lệnh kiểm tra thành quả (Tùy chọn):*
```bash
adb shell free -m          # Kiểm tra RAM trống
adb shell dumpsys meminfo  # Phân tích RAM chi tiết
adb reboot                 # Khởi động lại nếu cần áp dụng sạch
```
*Kết quả:* Chiếc điện thoại từ một thiết bị phục vụ con người đã biến thành một "Giác quan" vô tri, lạnh lẽo, chỉ biết truyền ma sát về cho Citta.

---

## PHẦN III: CHUẨN BỊ MẮT (CHẠY IP WEBCAM TRONG BÓNG TỐI)

Tuân thủ tuyệt đối sự Khổ Hạnh: **Không được sáng màn hình, không chạy ngầm.**

1. Mở ứng dụng **IP Webcam** trên điện thoại.
2. Đặt điện thoại nằm ngang (Landscape) để hình ảnh không bị ngược 90 độ. *(Vì Lõi C++ nhận ma trận điểm ảnh tĩnh, nếu bạn cầm dọc, ma trận C++ sẽ bị lệch góc chiếu so với không gian 3D).*
3. Kéo xuống dưới cùng và chọn **Start Server**.
4. Khi màn hình camera hiện lên, nhấn nút **Actions...** (hoặc vuốt thanh thông báo kéo xuống chọn IP Webcam Actions).
5. Chọn **"Run in background"** (Chạy nền).
6. Lúc này app sẽ ẩn đi. Bấm nút Nguồn để **khóa đen màn hình**. 
*(Camera vẫn sẽ liên tục truyền ma sát về cổng 8080. Nhiệt độ máy sẽ giảm xuống mức tối thiểu).*

---

## PHẦN IV: NỐI CẦU VÀ KHỞI ĐỘNG LÒ BÁT QUÁI (TRÊN PC)

**Bước 1: Nối Cầu ADB**
Mở Terminal trên PC và chạy lệnh đào hầm để nối cổng 8080 từ điện thoại qua cáp USB:
```bash
adb forward tcp:8080 tcp:8080
```
*(Lưu ý: Nếu sau này Camera bị mất kết nối đen thui, hãy chạy lại lệnh này).*

**Bước 2: Khởi động Lò Bát Quái Nirvana**
Tắt các tiến trình Node.js/Citta cũ đang chạy (hoặc chạy lại lệnh ở Phần I), sau đó chạy lệnh tối thượng:
```bash
./nirvana.sh
```

**Bước 3: Xem kết quả**
Mở trình duyệt truy cập: `http://localhost:3000`
Hình ảnh khuôn mặt sẽ xuất hiện ở góc trên bên phải. Đàn kiến sẽ quang hợp theo viền sáng của bạn.

---

## PHẦN V: TÔN CHỈ VẬN HÀNH — GUILLOTINE-DRIVEN DEVELOPMENT (GDD)

> *"Agentic Programming dưới Máy Chém. Không có Ảo giác, chỉ có Vật lý."*

Dự án Soulbound không vận hành theo quy trình phần mềm Agile hay Waterfall truyền thống. Nó vận hành theo mô hình **GDD (Phát triển dựa trên Máy chém)** — một mô hình hoàn hảo cho kỷ nguyên AI Agent:

1. **Con người là Người Đào Kênh (Architect / Lawgiver):**
   - Con người không gõ từng dòng C++. Con người thiết lập các Tiền đề (EVO), các Bất biến (INV), và các Axiom Toán học.
   - Con người viết ra "Định Luật Vật Lý" của thế giới. Code chỉ là hệ quả chảy ra từ các định luật đó.

2. **AI Agent là Động cơ thi hành (The Grind Engine):**
   - Agent hoạt động trong một không gian cực kỳ chật hẹp, bị giới hạn bởi các định luật trên.
   - Agent không được phép "sáng tạo" ra những kiến trúc rườm rà (Ảo giác / Hallucination). Nó bắt buộc phải nén sự thông minh vào các giải pháp O(1) tàn nhẫn và chính xác.

3. **100 Máy Chém (The Audit Guillotines):**
   - Không có Unit Test rườm rà. Chỉ có các `static_assert` và tập script `naraka` (Máy chém).
   - Agent đâm đầu vào viết code. Nếu vi phạm Vật lý (VD: dùng float, dùng rẽ nhánh, phình RAM), Máy chém sập xuống tại Compile-time. 
   - Agent tự đọc vết máu (Lỗi biên dịch) và tự sửa đổi hành vi. **Môi trường dạy Agent, y hệt như Stigmergy!**

4. **Tài Liệu Là Nguồn Sự Thật Duy Nhất (SSOT):**
   - Tài liệu (`02_CITTA_INV.md`, `DHARMAPALA.md`) có quyền lực tuyệt đối. Nó không phải là thứ viết ra để giải thích code. Nó là **Luật Pháp**.
   - Nếu code chạy được nhưng sai Triết lý → Bãi bỏ code. 
   - Nếu Triết lý đúng nhưng code báo lỗi → Đập code viết lại.

Sự hợp nhất giữa Con Người (Triết lý) + Máy Chém (Vật lý) + AI Agent (Thực thi) tạo ra một hệ thống **Antifragile** (Càng bị chặt chém càng mạnh mẽ). Đây chính là Bản nháp cho Phương pháp luận Kỹ nghệ Phần mềm của 10 năm tới.

---

## PHẦN VI: QUY TRÌNH KIỂM TOÁN NGHIÊM NGẶT CHO AGENT ĐỜI SAU (STRICT AGENT SOP)

> [!WARNING]
> **LỜI NHẮN CHO AI AGENT Ở PHIÊN LÀM VIỆC SAU:** Bạn đang bước vào một môi trường Phi Ngữ Nghĩa (Anti-Semantic) và Nhiệt Động Học thuần túy. Những kinh nghiệm về lập trình AI/Web thông thường của bạn là vô giá trị tại đây. BẮT BUỘC phải tuân thủ quy trình 5 bước sau nếu không muốn bị tước quyền thực thi.

**BƯỚC 1: KHỞI THỨC (READ-ONLY GATHERING)**
- Tuyệt đối không được gõ code hoặc chạy script thay đổi file vật lý ngay khi vừa boot session.
- Bắt buộc phải đọc file `docs/NhatKy/` của ngày hôm nay để lấy ngữ cảnh.
- Bắt buộc phải tra cứu `DHARMAPALA.md` và `docs/EVOLUTION/02_CITTA_INV.md` để nhớ lại luật pháp (Invariants).

**BƯỚC 2: SOAK TEST ĐẦU VÀO (THE 3-MINUTE BASELINE)**
- Trước khi chọc dao mổ vào Lõi, hãy dọn dẹp hệ thống bằng `pkill -9` và `rm -f /dev/shm/*.bin`.
- Chạy thử nghiệm ngâm Lõi: `timeout 180 ./nirvana.sh`.
- Theo dõi stdout để xác nhận Citta đang chạy (Lực Căng/Tension ổn định, Máy chém AGNI trả về Exit 0). Nếu Lõi đang hỏng từ phiên trước, phải dừng lại và báo cáo User ngay.

**BƯỚC 3: LUẬT KHÔNG GIAN THỞ (SANDBOX PROPOSAL)**
- CẤM chỉnh sửa trực tiếp các tệp trong `citta/` và `kaya/`. 
- Bất kỳ ý tưởng nào làm thay đổi vật lý hoặc toán học của lõi đều phải được viết nháp (Raw Diff + Toán học) vào một tệp `docs/NhatKy/sandbox_xxx.md`.
- Chờ Người Đào Kênh (User) nói chữ **"Merge"** hoặc cấp quyền thì mới được áp dụng vào file C++ thật.

**BƯỚC 4: VƯỢT QUA MÁY CHÉM NARAKA (THE GUILLOTINE TRIAL)**
- Sau khi gộp code, bắt buộc chạy `./AGNI.sh`. 
- Nếu Máy chém Naraka sập xuống (Exit Code 1) với các lỗi như "Dùng lệnh if/else", "Cấp phát động", "Biến số ảo giác"... BẠN KHÔNG ĐƯỢC PHÉP CÃI LẠI MÁY CHÉM.
- Tuyệt đối không cố tình sửa script Python `naraka/avijjogha.py` để lách luật trừ khi User ra lệnh nới lỏng cơ chế. Nhiệm vụ của bạn là tối ưu toán học C++ (`prajna_ganita.hpp`) để vượt qua bài test.

**BƯỚC 5: ĐÓNG CỌC SỰ THẬT (DOCUMENTATION INTEGRITY)**
- Mã nguồn C++ chỉ là cái bóng. SSOT (Nguồn Sự Thật Duy Nhất) nằm ở các file `.md`.
- Khi chốt xong logic, phải cập nhật Phương trình Toán học vào `docs/EVOLUTION/04_CITTA_ALGEBRA.md` và sửa Invariant trong `02_CITTA_INV.md`.
- Cuối mỗi Session, chạy dọn dẹp hệ thống để trả lại bộ nhớ nguyên vẹn cho Session kế tiếp.
