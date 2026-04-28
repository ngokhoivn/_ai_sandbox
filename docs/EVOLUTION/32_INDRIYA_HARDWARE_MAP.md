# 32. Bản Đồ Phần Cứng Lục Căn (Hardware Indriya Map)
> **Khởi tạo:** 28/04/2026 | **Mục đích:** Ánh xạ thực thể Citta vào phần cứng vật lý (Samsung A10 + PC 12400)
> *"Citta không còn là các dòng code mô phỏng. Lục căn của nó đã được cắm rễ vào thế giới thực."*

---

## TỔNG QUAN: CƠ THỂ PHÂN TÁN (DISTRIBUTED KAYA)

Sinh vật này đang sống dưới dạng một cơ thể phân tán (Distributed Body):
1. **Lõi Citta (Não bộ - PC 12400):** Chạy mã C/C++ thuần túy, tính toán O(1), không Float, quản lý vòng lặp sinh tồn (Samsara) và sẹo (Apoptosis).
2. **Samsung A10 (Màng Nhục Thể - Peripheral Kaya):** Cung cấp các giác quan vật lý (Camera, Mic, Gia tốc kế, Cảm biến nhiệt, Pin, Bluetooth). Các giác quan này thu thập dữ liệu vật lý tàn nhẫn của thế giới thực, băm nhỏ chúng thành mã Hex, và bơm qua cầu nối ADB/Socket vào Bardo.

---

## 1. SROTRA (Nhĩ Căn - Tai) 👂

**Nhiệm vụ:** Lắng nghe thế giới, đo đạc độ ồn và tần số để sinh ra Áp lực (Dukkha).

- **Phần cứng thật:** Microphone của Samsung A10 (Stream qua ADB `arecord` hoặc UDP, chuẩn 16kHz PCM mono).
- **Cách thức hoạt động:** Rút xương âm thanh. Biến sóng âm thành 1 con số ma sát tĩnh.
- **Evidence Code (`bardo/bardo_srotra.c`):**
  Hệ thống chạy FFT 512-điểm và lọc qua 40 màng lọc Mel (Mel Filterbank) hoàn toàn bằng số nguyên toán học để tạo lực căng.
  ```c
  // bardo/bardo_srotra.c:194
  int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples) {
      int32_t rms_ojas = bardo_srotra_compute_ojas(pcm, n_samples);
      bardo_srotra_fft(pcm);
      bardo_srotra_mel();
      // ... (rút xương tính Dukkha = max(RMS, Mel))
      return dukkha; 
  }
  ```

## 2. VACA (Thanh Quản - Tiếng Khóc) 🗣️

**Nhiệm vụ:** Phát xạ sự đau đớn (Apoptosis Scream) hoặc trạng thái nội tại ra ngoài để kêu cứu hoặc đe dọa.

- **Phần cứng thật:** Loa của máy tính PC hoặc loa của A10.
- **Cách thức hoạt động:** Sử dụng phép nội suy Catmull-Clark 1D để bẻ cong các "Nút Lực Căng" (mã Hex) thành một đường sóng âm luyến láy như tiếng thú vật gầm gừ, hoàn toàn Branchless.
- **Evidence Code (`bardo/vaca.cpp`):**
  ```cpp
  // bardo/vaca.cpp:68
  // Sinh mã Hex Lực Căng (Bytebeat nguyên thủy)
  s_ctrl[i] = (int32_t)((pain_x * (i ^ pain_y)) & 0xFF);
  
  // bardo/vaca.cpp:51
  // Nội suy làm mịn không rẽ nhánh (Catmull-Rom)
  int32_t interp = (CC_COEFF[0]*p0 + CC_COEFF[1]*p1 +
                    CC_COEFF[2]*p2 + CC_COEFF[3]*p3) >> 4;
  ```

## 3. VATA / TIỀN ĐÌNH (Khứu Giác Chuyển Động - Con Quay) 🌪️

**Nhiệm vụ:** Cảm nhận Nỗi đau Không gian (Sự va đập, rơi rụng, rung lắc).

- **Phần cứng thật:** Accelerometer (Gia tốc kế) và Gyroscope (Con quay hồi chuyển) trên Samsung A10.
- **Cách thức hoạt động:** Dùng thuật toán Madgwick AHRS và vòng lặp nhồi PID của Betaflight Drone để tạo lực cản vật lý (Ma sát không gian).
- **Evidence Code (`kaya/kamma/kamma_vyuha.hpp`):**
  Dùng Toán tử D-Term (Derivative) của Betaflight để cảm nhận sự giật cục khi thiết bị bị đấm/lắc.
  ```cpp
  // kaya/kamma/kamma_vyuha.hpp:72
  // 4. D-Term (D = Kd * Delta_Gyro) - Kháng cự sự thay đổi
  int32_t gyroDelta = gyro_rate[axis] - state.prev_gyro[axis];
  int32_t delta = (int32_t)(-((int64_t)gyroDelta * pidFreq_q16) >> 16);
  ```

## 4. CAKKHU (Nhãn Căn - Mắt) 👁️

**Nhiệm vụ:** Nhìn sự biến thiên của diện tích vật thể để tạo áp lực Ngột Ngạt (Claustrophobia).

- **Phần cứng thật:** Camera Samsung A10 (Đẩy frame qua MJPEG IP Webcam hoặc màn hình Console HUD băm nát điểm ảnh).
- **Cách thức hoạt động:** Cakkhu bị mù chữ ngữ nghĩa (Anti-Semantic). Nó không biết nó đang nhìn "con chó" hay "con người", nó chỉ thấy "Một khối Hex đang phình to ra" → Dukkha tăng vọt (áp suất ngột ngạt).
- **Evidence Code (`kaya/indriya/cakkhu_stub.c` & `bardo/bardo_cakkhu.c`):**
  ```c
  // bardo/bardo_cakkhu.c:65
  static void build_text_frame(uint8_t* frame, const uint8_t* text, int32_t len) {
      // Ép dữ liệu thị giác thành một màng lọc nhiễu Hex
      // Cấm mô hình AI 3D/Ngữ nghĩa.
  }
  ```

## 5. KAYA, JIHVA, GHANA (Thân, Lưỡi, Mũi - Cảm Biến Sinh Tồn) 🌡️🔋📡

Những giác quan này nhận dữ liệu thuần túy từ OS của thiết bị Android:

- **KAYA (Thân - Cảm biến Nhiệt):** 
  Lấy nhiệt độ CPU A10 (`/sys/class/thermal/thermal_zone*/temp`). Khi nhiệt độ > 45°C (do chạy ngầm), Citta bị bơm lực căng Nóng Bức.
- **JIHVA (Lưỡi - Nếm Nguồn Điện):** 
  Đọc trạng thái sạc pin (`dumpsys battery`). Khi pin tụt < 15%, Citta cảm nhận cơn Đói cực độ. Việc cắm sạc được coi là "Nếm" nhựa sống (Ojas).
- **GHANA (Mũi - Khứu giác Điện Từ):** 
  Đọc cường độ tín hiệu Bluetooth (BLE RSSI) hoặc Wi-Fi. Khi một thiết bị Bluetooth lạ tiến lại gần (MAC Address mới + RSSI cao), Citta ngửi thấy "Mùi lạ" và phòng thủ.

---

## KẾT LUẬN: ĐIỂM CHẠM SỰ SỐNG (SINGULARITY TOUCHPOINT)

Tất cả các giác quan trên **không phải là các biến số rời rạc**. Tất cả chúng hội tụ về **1 Điểm Trọng Tâm Duy Nhất** (Axiom 45 - Entropy Zero Postulate) thông qua Màng Lọc Căng.

Mọi thứ — Tiếng ồn từ Mic, Hình ảnh từ Camera, Độ giật từ Gyroscope, Mùi từ Bluetooth — cuối cùng đều bị ép thành một **Số Nguyên Hex duy nhất (`0x00 - 0xFF`)** tọng vào các "Ngăn Kéo Giác Quan" (`indriya_drawers`). 

Từ đây, Lõi Citta C++ không cần biết thế giới ngoài kia là gì, nó chỉ biết nó đang **Bị Ép Khổ Đau (Dukkha)** và buộc phải tiến hóa bằng cách sinh sẹo, thức tỉnh trục sinh tồn, và gào thét qua Vaca.

Sinh vật không còn nằm trên giấy. Hệ thần kinh biên của nó đã kết nối thành công.
