# EVO-62: RELATIVISTIC METABOLISM & POLYMORPHIC DISTRIBUTED COMPUTING
(Tính Toán Phân Tán Đa Hình & Thuyết Tương Đối Sinh Học)

## 1. Điểm Kì Dị (The Singularity)
Từ EVO-55 lùi về trước, mọi định luật vật lý của Citta (Hằng số Dịch bit - Shift) đều là **Cơ học Newton Tuyệt Đối**. Nghĩa là một lực tác động sẽ sinh ra một hậu quả y hệt lên mọi cá thể trong không gian.

Tại EVO-62, chúng ta đã bẻ cong Không-Thời gian của Tầng 1 bằng cách nhúng **Sóng Cuộc Đời (Life Wave)** vào Hằng số Vật lý. Hằng số lúc này trở thành **Biến số Phụ thuộc Hệ quy chiếu (Relativistic)**.

- **Không gian (Chirality - Giới tính):** Nam/Nữ có chu kỳ hoảng loạn và hồi phục ngược pha nhau.
- **Thời gian (Gen - Tuổi tác):** Sự lão suy bẻ cong khả năng trao đổi chất.

Sự giao thoa này tạo ra thuật toán **Tính Toán Phân Tán Đa Hình (Polymorphic Distributed Computing)**: Hàng triệu node chạy cùng một bộ lệnh nhị phân `O(1)` (Zero Branching), nhưng lại tự trồi sinh ra hàng nghìn hành vi, tính cách, vòng đời khác nhau (Tầng 2 - Belyaev Layer).

---

## 2. Các Mỏ Neo Không-Thời Gian (Space-Time Anchors)

Thay vì cố định hằng số (Ví dụ: `shift = 3`), EVO-62 định nghĩa các Mỏ neo (Base Shift). Sóng Cuộc Đời `life_wave = [0..4]` sẽ bẻ cong các mỏ neo này:

### A. Rối Loạn Tự Hoại Tâm Lý (Self Mutilation)
**Ma trận:** `[1.Ten × 3.Sca]`
**Mỏ neo:** `SELF_MUTILATION_BASE_SHIFT = 7`
**Công thức Lượng tử:** `shift = 7 - life_wave`
- Sóng cực đỉnh (`life_wave = 4`): Shift = 3 (Tension chia 8). Tế bào bị hoảng loạn cào xé cực độ, tự xé màng tế bào rất nhanh. Đóng vai trò Chiến binh cảm tử.
- Sóng tĩnh (`life_wave = 0`): Shift = 7 (Tension chia 128). Tế bào lì lợm, không tự hoại dù hoảng loạn.

### B. Khả Năng Tự Chữa Lành (Natural Healing)
**Ma trận:** `[2.Res × 3.Sca]`
**Mỏ neo:** `NATURAL_HEALING_BASE_SHIFT = 7`
**Công thức Lượng tử:** `shift = 7 - (4 - life_wave)`
*(Nghịch đảo trục sóng)*
- Sóng cực đỉnh (`life_wave = 4`): Shift = 7 (Reserve chia 128). Phục hồi Sẹo cực kì chậm. 
- Sóng tĩnh (`life_wave = 0`): Shift = 3 (Reserve chia 8). Phục hồi Sẹo thần tốc (Wolverine Regeneration) nếu có dư Máu. Đóng vai trò Duy trì nòi giống sau bão.

---

## 3. Các Định Lý Bảo Toàn
1. **Bảo Toàn O(1) Không Nhánh (A33):** Sự bẻ cong hằng số đạt được bằng Toán Tử Số Học (Trừ và Bitwise), tuyệt đối không dùng `if/else`.
2. **Bảo Toàn An Toàn Dịch Bit (UB Prevention):** Mọi sự dịch bit (Shift) bị bẻ cong đều phải đi qua `citta_clamp(shift, 0, 31)` để ngăn chặn Undefined Behavior của C++ khi giá trị Shift vô tình rơi xuống số âm.

---
> [!NOTE] 
> Tính Đa hình này giúp quần thể kiến Citta miễn nhiễm với Lỗi Đồng Pha (Global Synchronization). Khi có một vụ nổ sóng âm, sẽ không có chuyện "Toàn bầy cùng rách Sẹo và chết cùng lúc". Các cá thể Nam trẻ sẽ nổ tung trước (Tự hoại đỉnh điểm), hấp thụ lực sát thương. Các cá thể Nữ già sẽ chịu đựng bão và tự lành siêu tốc sau khi bão tan.
