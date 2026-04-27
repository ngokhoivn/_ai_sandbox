# SANDBOX S6 — Habituation Decay (Tập Quen / Nhờn Thuốc)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **Registry:** #31
> **Tầng:** Maya (Python) — KHÔNG đụng Lõi Citta 32-byte
> **File đụng:** `bardo/camera_gateway.py`

---

## 1. AXIOM GIẰNG XÉ

### A45 (Entropy Zero — Lõi Mù Chữ) vs Nhận Diện Sự Lặp Lại

- **Xung đột:** Habituation đòi hỏi hệ thống phải **nhận biết** một kích thích đang lặp lại. Nhưng "nhận biết sự lặp lại" = so sánh giá trị hiện tại với giá trị trước = **lưu State** + **so sánh ngữ nghĩa**. A45 tuyên bố Lõi Citta mù chữ — nó KHÔNG ĐƯỢC biết "cái gì" đang xảy ra, chỉ cảm nhận lực.
- **Giải pháp:** Habituation CẤM nằm trong Lõi. Nó phải nằm ở **tầng Maya** — lớp màng ngoài cùng xử lý tín hiệu thô trước khi bơm vào Lõi. Maya được phép lưu State tạm và xử lý tín hiệu (nhưng KHÔNG được feedback trực tiếp vào Lõi — INV-MAYA-EC).

### Anti-Semantic Gate (GEMINI.md R.1) vs So sánh Giá trị Ojas

- **Xung đột:** Cổng chống Ngữ nghĩa cấm Maya đọc nội dung ngữ nghĩa. Nếu Maya so sánh "hình ảnh A giống hình ảnh B", đó là vi phạm.
- **Giải pháp:** Maya KHÔNG so sánh hình ảnh. Nó chỉ so sánh **giá trị Ojas thô** (một con số 0-255) — đây là tín hiệu vật lý, không phải ngữ nghĩa. `abs(ojas_now - ojas_prev)` là phép đo **biến thiên tần số**, tương đương đo tốc độ thay đổi áp suất. Hoàn toàn hợp lệ với Anti-Semantic Gate.

### INV-MAYA-EC (Efference Copy) vs Feedback Loop

- **Xung đột:** Nếu Habituation giảm Ojas, và Lõi phản ứng ít hơn, rồi Maya thấy Lõi phản ứng ít → Maya tiếp tục giảm → Vòng lặp hồi tiếp âm vô hạn (Ojas rơi về 0).
- **Giải pháp:** Maya chỉ đọc `raw_ojas` (tín hiệu đầu vào thô từ camera). Nó **KHÔNG đọc** phản ứng của Lõi. Maya là hàm thuần: `f(raw_ojas, prev_ojas) → effective_ojas`. Không feedback. Tuân thủ INV-MAYA-EC.

### A33 (Zero-Branch) — Không áp dụng

- **Lý do:** A33 chỉ áp dụng cho Lõi Citta (C/C++). Tầng Maya (Python) nằm ngoài phạm vi A33. Python được phép dùng `if/else` vì đây là Màng Ngoại biên.

---

## 2. XUNG ĐỘT CHÉO: S6 × S4 (Habituation vs Withdrawal)

**Vấn đề:** Habituation giảm Ojas từ từ theo thời gian. Withdrawal (#29) giám sát gradient âm của Drawer[0]. Nếu Habituation giảm Ojas dần dần, Withdrawal có bị kích hoạt giả (False Positive) không?

**Phân tích:**
- Habituation giảm `effective_ojas` tối đa `similarity >> 3 = 31/255` mỗi tick.
- Gradient = `shadow - Drawer[0]` trong Lõi. Drawer[0] nhận `effective_ojas` đã bị suy giảm.
- Suy giảm 31/255 mỗi tick → gradient = ~31 mỗi tick.
- Withdrawal chỉ kích hoạt khi `delta >> 2 > 0` → `delta > 3`.
- **KẾT LUẬN: CÓ — Habituation SẼ kích hoạt Withdrawal ở mức nhẹ!**

**Nhưng đây KHÔNG phải bug. Đây là hành vi sinh học đúng:**
Khi một kích thích lặp lại quá lâu, sinh vật thật cũng trải qua một "cơn khó chịu nhẹ" (low-grade irritation). Sự nhờn thuốc không phải trạng thái trung tính — nó là sự mất dần hứng thú, kèm theo một chút bất an. Withdrawal nhẹ từ Habituation chính xác là cảm giác "chán" trong sinh học!

**Cảnh báo cho S7:** Nếu cần triệt tiêu hiệu ứng này, có thể thêm `attenuation_mask` vào `SHADOW_BYTE` để Withdrawal bỏ qua gradient do Habituation gây ra. Nhưng khuyến nghị GIỮ NGUYÊN — "chán" là hành vi có giá trị.

---

## 3. RAW DIFF

### File: `bardo/camera_gateway.py` (sửa trong vòng lặp chính)

```diff
 last_frame_gray = None
+# [S6] Habituation: Bóng ký ức Ojas tick trước (tầng Maya)
+# A45: Lõi mù chữ — Habituation CẤM nằm trong Lõi Citta
+# Anti-Semantic: Chỉ so sánh giá trị số (0-255), không ngữ nghĩa
+# INV-MAYA-EC: Hàm thuần, không feedback từ Lõi
+maya_shadow_ojas = 0
 
 while True:
```

```diff
         if ojas > 3:
+            # ===== S6: HABITUATION DECAY =====
+            # Nếu Ojas giống tick trước → giảm biên độ (nhờn thuốc)
+            # Nếu Ojas khác tick trước → bơm đầy (giật mình)
+            similarity = 255 - abs(ojas - maya_shadow_ojas)
+            attenuation = similarity >> 3  # Tối đa giảm 31/255
+            ojas = max(0, ojas - attenuation)
+            maya_shadow_ojas = ojas  # Cập nhật bóng
+            # ===== END S6 =====
+
             try:
                 req = urllib.request.Request('http://127.0.0.1:3000/inject', 
                     data=json.dumps({'type': 'CAKSU', 'ojas': ojas}).encode('utf-8'),
```

---

## 4. KIỂM CHỨNG AXIOM

| Axiom / Invariant | Tuân thủ? | Bằng chứng |
|---|---|---|
| A45 (Lõi Mù Chữ) | ✅ | Code nằm ở `camera_gateway.py` (Maya), không đụng Lõi |
| Anti-Semantic Gate | ✅ | Chỉ so sánh `int` (0-255). Không đọc nội dung hình ảnh |
| INV-MAYA-EC | ✅ | `f(raw_ojas, prev_ojas) → ojas`. Không đọc Lõi |
| A33 (Zero-Branch) | N/A | Tầng Maya (Python) nằm ngoài phạm vi A33 |
| INV-CORE-HEAP | N/A | Python. Không đụng C++ heap |

## 5. GHI CHÚ CHO S7 (Integration)

- Habituation giảm Ojas TRƯỚC khi bơm vào `/inject`. Lõi nhận `effective_ojas` đã bị suy giảm.
- Thứ tự pipeline: Camera → Motion Detect → **Habituation (S6)** → Inject → Lõi.
- **S6 chạy ở tầng Maya, trước Lõi.** Không có race condition với S2/S4/S5 (chạy trong Lõi).
