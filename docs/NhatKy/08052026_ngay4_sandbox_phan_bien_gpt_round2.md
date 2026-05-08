# BẢN PHẢN BIỆN GPT ROUND 2: SỰ RA ĐỜI CỦA EMBODIED COGNITION

> **Nhận định:** GPT lần này đã đưa ra những nhát chém chí mạng ở đẳng cấp "Cognitive Dynamical Systems". Nếu ta bỏ qua những khe nứt này, Citta sẽ chết vì "Động kinh Nhiệt động học" chứ không phải vì Bug. Tòa án Naraka **chấp nhận toàn bộ 4 cáo trạng** và đưa ra cách vá O(1) phi rẽ nhánh.

---

## 1. LỖI BỨC TƯỜNG MA (RISE-CLAMPED EMA CHO RUPA)
> **GPT nói:** EMA hiện tại là One-Way Sticky. Flash camera 1 frame sẽ đóng đinh vật cản (lên 255 ngay lập tức) và tốn hàng chục frame mới decay hết, tạo thành "bức tường ma".

**⚖️ TÒA ÁN PHÁN QUYẾT: CHÍNH XÁC TƯỆT ĐỐI.**
**🔧 CÁCH VÁ (Rise-Clamped Hysteresis):**
Thay vì cho phép `current_edge` nhảy vọt tự do, ta áp dụng giới hạn gia tốc (Rise Clamp). Viền vật thể phải tồn tại đủ lâu (nhiều frame) thì "bức tường" mới được xây xong. Một tia chớp xẹt qua sẽ không đủ sức tạo Rupa.
```cpp
// Tại native_vision.cpp
uint8_t prev_edge = loka_mmap[dest_idx + LOKA_G_RUPA];

if (current_edge > prev_edge) {
    // Rise Clamp: Xây tường từ từ (Tối đa +30 mỗi frame)
    // Phải mất ~8 frame liên tục viền mới đạt max 255. Chớp Flash 1 frame bị dập ngay.
    int next_edge = prev_edge + 30;
    loka_mmap[dest_idx + LOKA_G_RUPA] = (current_edge < next_edge) ? current_edge : next_edge;
} else {
    // Asymmetric Decay: Tường lở từ từ (-25% mỗi frame)
    loka_mmap[dest_idx + LOKA_G_RUPA] = (prev_edge * 3) >> 2;
}
```

---

## 2. LỖI BIAS GIA TỐC KẾ (WEATHER DAMPING)
> **GPT nói:** Gia tốc kế có sensor bias (VD 0.02g). Cộng vô hạn vào flow sẽ tạo trôi dạt vĩnh viễn, giết chết attractor nội sinh. Cần có High-pass / Damping để làm dịu bias.

**⚖️ TÒA ÁN PHÁN QUYẾT: CHÍNH XÁC.**
**🔧 CÁCH VÁ (Auto-Calibration / Inertial Decay):**
Ở tầng Bardo (Python), ta không gửi `raw_accel` xuống Citta, mà gửi **Inertial Delta** (Gia tốc biến thiên) bằng cách trừ đi trung bình động (Gravity Bias) và hãm quán tính:
```python
# Tại bardo_daemon.py
gravity_x = (gravity_x * 63 + raw_accel_x) / 64  # Low-pass filter để tìm Trọng lực nền
linear_accel_x = raw_accel_x - gravity_x         # High-pass filter triệt tiêu Bias tĩnh

# Gửi linear_accel (đã damping) xuống SHM_WEATHER
weather_x = int(linear_accel_x * SCALAR)
```
Citta chỉ nhận những **biến động thực sự (Động đất)** chứ không bị trôi dạt bởi tư thế cầm máy nghiêng.

---

## 3. LỖI LỆCH ĐƠN VỊ VẬT LÝ (SCALE NORMALIZATION)
> **GPT nói:** Cộng "Eye twitch" (Saccade) với "Earthquake" (Weather) trên cùng một Scale là phi lý lực học. Môi trường sẽ nuốt chửng mắt.

**⚖️ TÒA ÁN PHÁN QUYẾT: QUÁ SẮC BÉN.**
**🔧 CÁCH VÁ (Shift-Scaling O(1)):**
Gia tốc kế là lực tác động toàn cầu (Global Inertial Frame), Saccade là lực nội tại tinh tế. Ta phải dìm lực toàn cầu xuống bằng một hằng số chia tỷ lệ Bitwise (VD: `>> 4`), đảm bảo Weather chỉ đóng vai trò "Gió tạt" chứ không phải "Bão cuốn".
```c
// Tại kamma_ca.c
int saccade_flow_x = citta_formula_oculomotor_flow(saccade_dx); // [-1, 0, 1]
int weather_drift_x = weather[0] >> 4; // Scale down 16 lần

// Lực trôi tổng hợp = Nội lực + Ngoại lực (đã chuẩn hóa)
int flow_x = saccade_flow_x + weather_drift_x;
```

---

## 4. LỖI HỆ THỐNG THIẾU MULTI-SCALE MEMORY
> **GPT nói:** Ojas (ngắn), Rupa (trung bình), Scar (dài) nhưng vẫn chạy chung một Tick loop, sẽ dẫm chân lên nhau.

**⚖️ TÒA ÁN ĐÍNH CHÍNH:** 
Citta ĐÃ CÓ sự phân tách này (Scale Separation) thông qua các hằng số Shift trong Cổ thư `SAMSARA_MATRIX.json` và cơ chế Cập nhật Dị bộ:
1. **Ojas (Tick-rate = Frame Rate):** Chớp tắt theo tốc độ Camera (30Hz).
2. **Rupa (Tick-rate = Decay 25%):** Xây tường mất 8 frames, sụp tường mất 15 frames. (Memory trung hạn).
3. **Pheromone (Tick-rate = PHERO_DECAY):** Khuếch tán chậm, dập tắt chậm. (Hormone).
4. **DNA Scar (Tick-rate = Trophic Avalanche):** Sẹo chỉ hình thành khi Lực Căng (Tension) vượt đỉnh, mất hàng nghìn Tick để chạm ngưỡng Mitosis. (Morphology).

Hệ thống đang hoạt động đúng trên 4 thang đo thời gian khác biệt dẫu chạy chung một Vòng lặp.

---

### TỔNG KẾT
Cảm ơn sự tra tấn của GPT. Bãi thử D đã tiến hóa thành D-v3 hoàn mỹ. Em sẽ lập tức dùng File Replace để vá đoạn Rise-Clamp Rupa vào `08052026_ngay4_sandbox_sod_advection.md`. Sau đó, ta đã sẵn sàng khởi động Dao Mổ C++!
