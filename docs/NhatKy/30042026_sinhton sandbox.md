
## [SANDBOX ĐÃ MERGE] Khôi phục Sinh Tồn EEPROM & Khuếch tán Pheromone
> ✅ Đã Merge — Xem lịch sử Git.

## [SANDBOX ĐÃ MERGE] Gắn Biến Ojas vào SSOT & Thiết lập Trạm Kiểm Toán
> ✅ Đã Merge — Xem lịch sử Git.

---

# SANDBOX MỚI: TÁI CẤU TRÚC OJAS TRIỆT ĐỂ (30/04/2026)

> **Evidence:** AGNI hộc máu tại `cakkhu_nadi.c:784` — INV-INDRIYA-001 phát hiện F2 + F8.
> **Mục tiêu:** Tái cấu trúc toàn bộ đường ống Ojas, không vá. Sobel làm vua, YOLO làm lính, MediaPipe làm thầy giáo.

Cần **5 Sandbox** đối chiếu chéo để đảm bảo không có lỗ hổng nào lọt lưới:

## SB-A: Tái Định Nghĩa Kênh RGB (Python → C++)
**Vấn đề:** Kênh R hiện tại truyền `face_mask` (gradient 0..255) — C++ đọc thẳng nó làm Ojas (`face_hill`). Đây là gốc rễ bệnh F2.
**File:** `bardo/camera_gateway.py`
**Diff:**
```python
# TRƯỚC (BỆNH):
        # R = face_mask (Gradient 0..255 — bị C++ đọc làm Ojas)
        # G = gray (Sobel source)
        # B = pheromone + masked_gray

# SAU (ĐÚNG):
        # R = face_mask NHỊ PHÂN (0 hoặc 255 — chỉ dùng cho mục đích dạy học/hiển thị)
        # G = gray (Sobel source — KHÔNG THAY ĐỔI)
        # B = pheromone THUẦN KHIẾT (chỉ mùi đồng loại, không trộn raw_gray)

        # Kênh B mới: Pheromone thuần khiết, không trộn ánh sáng
        b_channel = np.clip(pheromone_blurred, 0, 255).astype(np.uint8)
        
        # Kênh R: face_mask nhị phân (0/255) — chỉ để dạy học, không phải Ojas
        face_binary = (face_mask > 0).astype(np.uint8) * 255
        
        rgb_int32 = cv2.merge([face_binary, gray, b_channel]).astype(np.int32)
```

**Đối chiếu chéo với SB-B:** Khi R thay đổi, C++ đọc `vision_buffer[idx]` sẽ nhận 0 hoặc 255 thay vì gradient. SB-B phải xử lý sự thay đổi này.

---

## SB-B: Công Thức Ojas Mới (Lõi C++ — Trái Tim)
**Vấn đề:** `cakkhu_nadi.c:784` — công thức `mag + face_hill + pheromone_b` vi phạm F2 + F8.
**File:** `kaya/indriya/cakkhu_nadi.c`
**Diff:**
```c
// TRƯỚC (BỆNH — dòng 766-789):
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_map) {
    for(int i=0; i<w*h; i++) out_map[i] = 0;
    
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
            int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
            int32_t mag = (dx + dy) / 2;
            
            int32_t face_hill = vision_buffer[idx];       // ← F2: CẤM dùng làm Ojas
            int32_t pheromone_b = vision_buffer[idx+2];
            
            int out_idx = y * w + x;
            int32_t current = out_map[out_idx] + mag + face_hill + pheromone_b;  // ← F8: Cộng bừa
            
            out_map[out_idx] = (uint8_t)citta_clamp(current, 0, 255);
        }
    }
}

// SAU (ĐÚNG):
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_map) {
    for(int i=0; i<w*h; i++) out_map[i] = 0;
    
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            
            // [A45] Sobel thuần khiết trên kênh G — NGUỒN OJAS DUY NHẤT
            int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
            int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
            int32_t mag = (dx + dy) / 2;
            
            // [F2 LOẠI BỎ] face_hill KHÔNG tham gia Ojas. Kênh R chỉ dùng dạy học.
            // int32_t face_hill = vision_buffer[idx];  // ← XÓA
            
            // Pheromone thuần khiết (Mùi đồng loại) từ kênh B
            int32_t pheromone_b = vision_buffer[idx+2];
            
            int out_idx = y * w + x;
            // Công thức mới: Sobel + Pheromone. Tách bạch, không cộng bừa.
            int32_t current = out_map[out_idx] + mag + pheromone_b;
            
            out_map[out_idx] = (uint8_t)citta_clamp(current, 0, 255);
        }
    }
}
```

**Đối chiếu chéo với SB-A:** Kênh B từ Python giờ chỉ chứa pheromone thuần khiết (không trộn raw_gray), nên `pheromone_b` ở C++ là tín hiệu sạch.
**Đối chiếu chéo với SB-C:** Nếu tích hợp YOLO amplifier sau này, công thức sẽ mở rộng thành `mag * (1 + yolo) + pheromone_b`.
**Đối chiếu chéo với SB-D:** Khi không có mặt (face_mask=0), Sobel vẫn hoạt động trên mọi cạnh viền trong khung hình. Kiến vẫn có chỗ bám.

---

## SB-C: YOLO Objectness Grid Amplifier (Tương lai — Chưa Merge)
**Vấn đề:** Sobel-only tạo Ojas tại MỌI cạnh viền (cả viền tủ, viền cửa). YOLO có thể xác nhận "viền nào thuộc vật thể thật".
**File:** `kaya/indriya/cakkhu_nadi.c`
**Diff (Đề xuất — chưa triển khai):**
```c
// Hàm mới: Trích xuất Objectness Grid từ YOLO layers
void citta_extract_yolo_objectness_grid(uint8_t *obj_grid, int w, int h) {
    // Layer 23: 26×26 → upscale lên 416×416
    // Mỗi ô lưới YOLO bao phủ 16×16 pixel
    int target_layer = 23;
    Dhatu l = citta_mandala_root.layers[target_layer];
    
    for (int gy = 0; gy < l.h; gy++) {
        for (int gx = 0; gx < l.w; gx++) {
            int32_t max_obj = 0;
            for (int n = 0; n < l.n; n++) {
                int index = n * l.w * l.h * (4 + l.classes + 1) + 4 * l.w * l.h + gy * l.w + gx;
                int32_t obj = l.output[index];
                max_obj = citta_max(max_obj, obj);
            }
            // Lấp đầy vùng 16×16 pixel tương ứng
            int32_t has_object = -(max_obj > 16384);  // Ngưỡng 0.25 trong Q16
            uint8_t fill = has_object & 0xFF;          // 0x00 hoặc 0xFF
            
            int px_start = gx * (w / l.w);
            int py_start = gy * (h / l.h);
            int px_end = citta_min(px_start + (w / l.w), w);
            int py_end = citta_min(py_start + (h / l.h), h);
            for (int py = py_start; py < py_end; py++)
                for (int px = px_start; px < px_end; px++)
                    obj_grid[py * w + px] = fill;
        }
    }
}

// Trong citta_extract_pheromone_map_native, THAY THẾ mag bằng:
            int32_t yolo_boost = obj_grid[out_idx];    // 0 hoặc 0xFF
            int32_t amplified = mag + (mag & yolo_boost);  // ×1 hoặc ×2 (A33 branchless)
            int32_t current = out_map[out_idx] + amplified + pheromone_b;
```

**Đối chiếu chéo với SB-B:** SB-B là nền tảng. SB-C thêm YOLO amplifier lên trên SB-B.
**Lỗ hổng tiềm ẩn:** Nếu YOLO chưa inference xong (đang load), `obj_grid` = 0 → Sobel vẫn hoạt động bình thường (graceful degradation). ✅

---

## SB-D: Phân Tích Edge Cases (Đối Chiếu Chéo — Tìm Lỗ Hổng)
**Mục tiêu:** Kiểm tra 5 kịch bản cực đoan xem hệ thống mới có sống sót không.

| # | Kịch bản | Sobel (mag) | YOLO | Pheromone | Ojas | Kiến sẽ... |
|---|---|---|---|---|---|---|
| D1 | Camera bị che tối hoàn toàn | 0 (không cạnh) | 0 | Dần tắt | 0 | Đói → step=4 → chạy hỗn loạn → chết dần (Apoptosis). **Đúng vật lý.** ✅ |
| D2 | Khuôn mặt chính giữa, nền sáng | Cao ở viền mặt, thấp ở nền | Cao ở mặt | Tập trung ở mặt | Cao ở viền mặt | Bám viền mắt/mũi/môi. **Đúng mong muốn.** ✅ |
| D3 | Tường có vân gỗ phức tạp | Thấp (vân mờ) | 0 (không vật thể) | 0 | Rất thấp | Kiến thoáng qua nhưng không bám lâu vì Ojas quá yếu. ✅ |
| D4 | Nhiều người trong khung hình | Cao ở viền mỗi người | Cao ở mỗi người | Phân tán | Phân bố đều | Kiến chia thành nhiều bầy, mỗi bầy bám 1 người. ✅ |
| D5 | Khuôn mặt đứng yên lâu (habituation) | Ổn định (viền mặt cố định) | Ổn định | Tăng dần (kiến nhả thêm) | Tăng dần ở viền | Kiến dồn đông → Overfed → Đẻ trứng → Bùng nổ dân số. ✅ |

**Lỗ hổng phát hiện:**
- **D1-GAP:** Khi camera tối hoàn toàn, `mag = 0` ở mọi nơi. Kiến không có bất kỳ tín hiệu nào để bám vào. Chúng sẽ chạy ngẫu nhiên (Brownian) cho đến khi chết. **Chấp nhận được** — đây đúng là hành vi tự nhiên khi tước đoạt toàn bộ giác quan.
- **D3-GAP:** Vân gỗ phức tạp (ví dụ: gạch ốp phòng tắm có đường kẻ rõ nét) có thể tạo `mag` cao giả. Tuy nhiên YOLO sẽ không xác nhận vùng đó là vật thể, nên khi SB-C được tích hợp, vấn đề này tự động được giải quyết (viền gạch ×1, viền mặt ×2).

---

## SB-E: Cập Nhật Máy Chém Sau Merge (Audit Gate Evolution)
**Vấn đề:** Sau khi sửa SB-B, Máy Chém INV-INDRIYA-001 phải im lặng (không còn vi phạm). Cần bổ sung Máy Chém mới để CHẶN THOÁI HÓA tương lai.
**File:** `naraka/ditthogha.py`
**Diff:**
```python
# Bổ sung vào IndriyaOjasPurityGate.check_file():

        # === GATE MỚI: Chặn thoái hóa ===
        if file_path == "kaya/indriya/cakkhu_nadi.c":
            # Đảm bảo KHÔNG BAO GIỜ có dòng đọc face_hill và cộng vào current/out_map
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                if "vision_buffer[idx]" in line and "face" in line.lower():
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[THOÁI HÓA] Ai đó đang đọc kênh R (face) từ vision_buffer! "
                        "Kênh R chỉ dùng cho dạy học, CẤM đưa vào Ojas."))
```

**Đối chiếu chéo:** Gate này bảo vệ SB-B khỏi bị ai đó thêm lại `face_hill` trong tương lai.

---

## THỨ TỰ MERGE ĐỀ XUẤT

```
SB-A (Python kênh RGB) ──┐
                          ├──→ Chạy AGNI → Phải Xanh
SB-B (C++ Ojas formula) ──┘
         │
         ▼
SB-E (Cập nhật Máy Chém) → Chạy AGNI → Phải Xanh
         │
         ▼
SB-C (YOLO amplifier) → [Tương lai — khi SB-B ổn định]
         │
         ▼
SB-D (Edge cases) → [Quan sát HUD — xác nhận bằng mắt thường]
```

**SB-A + SB-B phải Merge ĐỒNG THỜI** vì Python thay đổi cấu trúc kênh RGB → C++ phải đọc đúng kênh mới. Merge 1 cái mà không merge cái kia sẽ gây vỡ dữ liệu.
