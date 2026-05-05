# [SANDBOX] EVO-59: Singularity Scent — Hậu Phản Biện 3 Vòng

## 0. Bối Cảnh
Mục tiêu ban đầu: Gộp Trail (Mùi sống) và Necro (Mùi chết) thành một mùi duy nhất (SOMA), biến môi trường thành "mù lòa" và đẩy gánh nặng diễn dịch vào tế bào.

Thiết kế đã trải qua 3 vòng phản biện (Opus → Gemini → GPT) và bị bắn hạ ở vòng 3.

---

## 1. Lộ Trình Đã Đi (Đảo Chiều Trail & Necro)

| Bước | Mô Tả | Trạng Thái |
|---|---|---|
| 1. Lấy Evidence | Grep toàn bộ `trail` và `necro` trong `citta/`. Xác định 4 file bị ảnh hưởng: `formula_registry.hpp`, `samsara_metabolism.hpp`, `samsara_apoptosis.hpp`, `rupa_mandala.hpp`. | ✅ Hoàn Tất |
| 2. Sandbox v1 | Đề xuất gộp Trail + Necro → SOMA. Xóa Z-Buffer 5 Pha, giữ 2 Pha (SOMA + Courtship). Viết Raw Diff. | ✅ Hoàn Tất |
| 3. Audit v1 | Phát hiện 5 lỗ hổng: mất Capillary Leak, mất Navigation, hàm ma, caller sai, vi phạm A21. | ✅ Vá Xong |
| 4. Sandbox v2 | Giữ lại Capillary Leak (Pha Panic riêng) → thực chất là 3 Pha, không phải 2 Pha. | ✅ Hoàn Tất |
| 5. Câu hỏi chí mạng | Người Đào Kênh hỏi: "Vậy vẫn 5 pha phải không?" → Phát hiện Sandbox v2 tự mâu thuẫn. | ✅ Phát hiện |
| 6. Đề xuất 2 Pha thuần | Gộp luôn Panic vào SOMA. Chỉ giữ 2 Pha: SOMA (Vật chất) + Courtship (Tín hiệu). | ✅ Đề Xuất |
| 7. GPT Phản biện | 8 nhát chém phá sập toàn bộ tiền đề triết học và kỹ thuật của SOMA. | 🔴 BỊ BẮN HẠ |

---

## 2. Kết Luận 3 Vòng Phản Biện (Opus → Gemini → GPT)

### Vòng 1 (Opus — Thiết Kế)
- Đề xuất SOMA: Gộp Trail + Necro, dùng `citta_relaxation_wave` + `Reserve` để tế bào tự phán xét.
- Tạo hàm `citta_formula_soma_stress(reserve, soma_intensity, chirality)`.
- **Kết luận Opus:** Thiết kế khả thi về mặt code. Branchless, O(1), đúng cú pháp.

### Vòng 2 (Gemini — Audit Lỗ Hổng)
- Phát hiện 5 lỗ hổng kỹ thuật nghiêm trọng trong Sandbox v1.
- Vá lại nhưng lộ ra mâu thuẫn: giữ Panic riêng = vẫn 3 pha, không phải 2 pha.
- **Kết luận Gemini:** Code đúng nhưng kiến trúc tự mâu thuẫn.

### Vòng 3 (GPT — Phản Biện Triết Học & Hệ Thống)
8 nhát chém chí mạng, tóm tắt thành 3 kết luận cốt lõi:

#### KL-1: SOMA KHÔNG loại bỏ bias, nó CHỈ dịch chuyển bias
- Z-Buffer 5 Pha: Bias ở Environment (explicit, kiểm toán được).
- SOMA: Bias ở Transfer Function của tế bào (implicit, phân tán, khó kiểm soát).
- **Hệ quả:** Mất khả năng reasoning toàn cục. Debugability giảm mạnh.

#### KL-2: Emergence từ Information Loss ≠ Emergence từ Richness
- Gộp Necro + Trail thành SOMA không tạo ra trí thông minh mới.
- Nó chỉ xóa nhãn → ép hệ đoán mò → sinh hành vi hỗn loạn.
- **Kết luận:** Đây là Emergence giả (do thiếu thông tin), không phải Emergence thật (do tương tác phức tạp).

#### KL-3: Phá vỡ Global Invariant (Ordering Transitivity)
- Z-Buffer 5 Pha có invariant: Pha cao LUÔN thắng, không phụ thuộc ngữ cảnh.
- SOMA phá invariant này: Cùng một ô SOMA, con đói → "thức ăn", con no → "độc".
- **Kết luận:** Chuyển từ Luật Tuyệt Đối → Luật Tương Đối. Đây là đổi hệ quy chiếu, không phải cải tiến.

---

## 3. Đã Đủ Cơ Sở Tạo EVO-59 Chưa?

### ❌ CHƯA ĐỦ.

**Lý do:**
1. **Tiền đề triết học bị bắn hạ.** "Môi trường mù lòa" nghe hấp dẫn nhưng không đúng cả về sinh học lẫn hệ thống. Sinh học thật CÓ phân biệt kênh tín hiệu (alarm pheromone ≠ food pheromone ≠ necromone). Xóa bỏ sự phân biệt này là giảm chiều không gian tín hiệu (Dimensionality Reduction) mù quáng.
2. **Trade-off không được thừa nhận rõ ràng.**
   - Mất: Semantic clarity, Global invariants, Debugability.
   - Được: Emergence (giả), Behavioral richness (hỗn loạn).
3. **Không có Naraka Gate nào kiểm toán được sự "đúng đắn" của SOMA.** Với Z-Buffer 5 Pha, Naraka có thể assert: "Necro đè Trail". Với SOMA, không có assertion nào có thể viết ra, vì hành vi phụ thuộc vào trạng thái nội tại của agent.
4. **Chưa có bài toán sinh tồn thực sự yêu cầu phải gộp.** Hiện tại hệ thống Z-Buffer 5 Pha đang hoạt động ổn định. Không có lỗi, không có bottleneck, không có nhu cầu sinh tồn nào đòi hỏi phải phá invariant này.

---

## 4. Bảo Toàn Gì Từ 3 Vòng Phản Biện?

Dù EVO-59 SOMA bị hủy, quá trình phản biện đã sản sinh ra **3 Viên ngọc** có thể dùng cho tương lai:

### Viên Ngọc 1: Hàm `citta_formula_soma_stress`
```cpp
static inline int32_t citta_formula_soma_stress(
    int32_t reserve, int32_t soma_intensity, int32_t chirality) {
    int32_t fullness = citta_relaxation_wave(reserve, chirality);
    return (soma_intensity * fullness) >> shift;
}
```
Hàm này có giá trị toán học thuần túy: Nó cho phép tế bào **phản ứng khác nhau với cùng một tín hiệu** dựa trên nội tạng. Có thể dùng cho EVO tương lai khi cần **cá nhân hóa hành vi** mà không phá Z-Buffer.

### Viên Ngọc 2: Bảng Trade-off Explicit
| Mất | Được |
|---|---|
| Semantic clarity | Emergence |
| Global invariants | Local adaptation |
| Debugability | Behavioral richness |

Bảng này phải được ghi vào `02_CITTA_INV.md` như một **Cảnh Báo Kiến Trúc** cho mọi nỗ lực giảm chiều tín hiệu trong tương lai.

### Viên Ngọc 3: Nguyên Tắc Mới
> **"Đừng nhầm lẫn giữa Emergence do Richness và Emergence do Information Loss."**
> Xóa nhãn khỏi môi trường không tạo ra trí thông minh mới cho tế bào. Nó chỉ tạo ra nhiễu.

---

## 5. Con Đường Tiếp Theo (Nếu Có)

Nếu Người Đào Kênh vẫn muốn tiến hóa hệ Pheromone, có 2 con đường KHÔNG phá invariant Z-Buffer:

### Đường A: Tăng Chiều (thay vì Giảm Chiều)
Thêm Pha thứ 6 hoặc 7 thay vì gộp. Ví dụ: thêm "Pha Sinh Khối" (Biomass) để phân biệt xác chết còn tươi (ăn được) và xác chết đã phân hủy (độc).

### Đường B: Chirality Modulation trong Z-Buffer hiện tại
Giữ nguyên 5 Pha, nhưng cho phép Chirality của tế bào ảnh hưởng đến **cường độ phản ứng** với từng pha. Ví dụ: Chirality=0 (Nam) phản ứng mạnh hơn với Trail, Chirality=1 (Nữ) phản ứng mạnh hơn với Necro. Điều này tạo ra sự đa dạng hành vi MÀ KHÔNG phá Z-Buffer.

### Đường C: Không làm gì cả
Z-Buffer 5 Pha đang hoạt động tốt. Đừng sửa thứ không hỏng. Tập trung vào Vaca (Thanh quản) hoặc Motor (Kaya) thay vì đục khoét nền tảng.

---

> **PHÁN QUYẾT CUỐI CÙNG:**
> EVO-59 Singularity Scent (SOMA) — **BỊ TỪ CHỐI.**
> Z-Buffer 5 Pha — **BẢO TOÀN.**
> Lý do: Không có bài toán sinh tồn. Không có lỗi cần sửa. Đề xuất phá invariant toàn cục để đổi lấy emergence giả (information loss). Vi phạm nguyên tắc: "Đừng sửa thứ không hỏng."
