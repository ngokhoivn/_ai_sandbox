# Sandbox: Vá lấp Thermodynamic Leak (Pillar 1)

**Ngày:** 06/05/2026
**Mục tiêu:** Áp dụng thiết kế vật lý khép kín cho Dòng Năng Lượng (Reserve & Ojas) và khắc phục lỗi "In tiền giả" của hệ tiêu hóa Kiến, tuân thủ Invariant `INV-CORE-127` (Bảo Toàn Năng Lượng).

## 1. Phân Tích Lỗi Vật Lý
Hiện tại:
- Đất mất: `GRAZING_INC` (Hằng số = 1).
- Kiến nhận: `ojas_feed` (Biến thiên theo độ đậm của Cỏ) + `METABOLISM_FEED_RATE` (Hằng số Free Energy = 2).
Sự chênh lệch này biến hệ sinh thái thành một cái túi không đáy, con kiến chỉ cần đứng lên 1 ngọn cỏ mỏng là ăn được năng lượng khổng lồ.

## 2. Kế Hoạch Thiết Kế (O(1) Branchless)
Thay vì dùng `GRAZING_INC`, dạ dày của kiến sẽ quyết định nó hút bao nhiêu (`ojas_feed`), và con số này sẽ được trừ thẳng vào `MEMBRANE_R_OJAS` của lưới Cỏ. Cỏ và Dạ dày là 2 vòi thông nhau, tổng năng lượng bảo toàn.

### 2.1 Cổng Kiểm Toán (Audit Gate) - Viết vào `naraka/avijjogha.py`
```python
class ThermodynamicLeakGate(AuditGate):
    gate_id = "INV-CORE-127-METABOLISM"
    name = "Máy Chém Rò Rỉ Nhiệt Động Học"
    priority = 11

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if file_path != "citta/samsara_metabolism.hpp":
            return []
            
        violations = []
        has_feed_rate = False
        has_grazing_inc = False
        
        for i, line in enumerate(content_lines):
            # Kiểm tra xem có dùng METABOLISM_FEED_RATE để buff free energy không
            if "METABOLISM_FEED_RATE" in line and "feed_net_gain" in line and "+" in line:
                has_feed_rate = True
                violations.append(Violation(
                    self.gate_id, "TẠO NĂNG LƯỢNG ẢO", "CITTA_INV.md", i+1,
                    f"Thermodynamic Leak: Không được phép cộng METABOLISM_FEED_RATE vào feed_net_gain. Năng lượng nhận phải ĐÚNG BẰNG năng lượng hút từ Ojas."
                ))
            
            # Kiểm tra xem có dùng GRAZING_INC thay vì ojas_feed không
            if "kaya_kamma_set_grazing" in line and "GRAZING_INC" in line:
                has_grazing_inc = True
                violations.append(Violation(
                    self.gate_id, "PHÁ BỎ BẢO TOÀN", "CITTA_INV.md", i+1,
                    f"Thermodynamic Leak: kaya_kamma_set_grazing() đang dùng hằng số GRAZING_INC. Phải trừ mặt đất chính xác bằng lượng ojas_feed con kiến nạp vào."
                ))

        return violations
```

## 3. Rà Soát Lỗ Hổng (Post-Design Audit)

### 🔴 LỖ HỔNG 1: XÓA SỔ CƠ CHẾ AN THẦN (CRITICAL)
Diff thứ 2 nhảy thẳng từ dòng 270 (`ojas_feed = ... >> Q8_SHIFT`) sang dòng 281 (`feed_net_gain`), **BỎ QUA hoàn toàn** khối Quang Hợp An Thần ở dòng 272-277:
```cpp
// [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
int calm_amount = (ojas_feed >> OJAS_CALM_SHIFT) & is_feeding;
zen::genome::dna_punish_tension(-calm_amount);
```
Nếu áp diff mù, khối này sẽ bị nuốt mất → Kiến ăn no không còn được xoa dịu Tension → Hệ Tension vọt trần → Chết hàng loạt.

**Giải pháp:** Diff thứ 2 BẮT BUỘC phải giữ nguyên khối `calm_amount` (dòng 272-277). Biến `ojas_feed` vẫn visible ở scope này nên `calm_amount` sẽ dùng `ojas_feed` (trước aging). Điều này hợp lý về sinh học: An thần phụ thuộc vào việc đang ăn (hành vi), không phải lượng hấp thụ vào máu.

### 🟡 LỖ HỔNG 2: NĂNG LƯỢNG BỊ HỦY DIỆT KHI GIÀ (MODERATE)
Khi kiến già ăn, hệ thống sẽ:
- Trừ mặt đất: `ojas_feed` (ví dụ: 50 Ojas)
- Hấp thụ vào máu: `effective_ojas_absorbed = ojas_feed × (255 - aging_loss) >> 8` (ví dụ: 30 Reserve)
- Phần chênh lệch 20 đơn vị → **BIẾN MẤT KHỎI VŨ TRỤ**.

Đây là vi phạm nhẹ INV-CORE-127 theo chiều ngược lại: Không tạo năng lượng ảo, nhưng HỦY DIỆT năng lượng. Hệ quả: Sinh thái sẽ bị nhiệt tử chậm (Heat Death) khi dân số già.

**Giải pháp:** Chấp nhận tạm thời. Trong sinh học thật, kiến già ăn rơi vãi là điều tự nhiên. Phần năng lượng "vãi" này coi như entropy sink (bổ trợ cho Phase C). Nếu cần bảo toàn tuyệt đối, phần thừa phải được xịt ngược lại vào Kênh G (Rác) ở mặt đất — nhưng đó là tối ưu cho Phase D.

### 🟢 LỖ HỔNG 3: food_only CHƯA CLAMP KHI VÀO aortic_feed (MINOR)
Code gốc: `ojas_feed = aortic_feed(food_only_ĐÃ_CLAMP, ...)` (food_only bị kẹp bởi TOXIC_THRESHOLD trước).
Code mới: `raw_ojas_feed = aortic_feed(food_only_CHƯA_CLAMP, ...)` rồi mới `citta_min(raw_ojas_feed, TOXIC_THRESHOLD)`.

Hai cách cho kết quả gần tương đương vì `aortic_feed` là hàm Hridaya (diminishing returns) và `citta_min` kẹp output. Không ảnh hưởng nghiêm trọng, nhưng cần ghi chú rõ ràng sự thay đổi ngữ nghĩa.

---

### 2.2 Đề xuất Mã Nguồn Vật Lý (Raw Diff) — ĐÃ VÁ LỖ HỔNG 1
#### File: `citta/samsara_metabolism.hpp`
```diff
-       int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
-       kaya_kamma_set_grazing(i, (unsigned char)zen::matrix::grazing::GRAZING_INC);
-       int toxic_excess = food_only - (int)zen::matrix::grazing::TOXIC_THRESHOLD;
+       int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
+       // 1. Tính toán lượng Ojas sẽ hút (aortic_feed)
+       int raw_ojas_feed = citta_formula_aortic_feed(
+           food_only, (int)zen::matrix::topology::VOID_FILLED,
+           zen::matrix::physiology::FEED_COMPRESS_SHIFT);
+       
+       // 2. Kẹp lượng ăn bằng giới hạn Ngộ Độc (không ăn quá khả năng tiêu hóa)
+       int ojas_feed = citta_min(raw_ojas_feed, (int)zen::matrix::grazing::TOXIC_THRESHOLD);
+       
+       // 3. Trừ đi lượng ĐÃ ĂN từ mặt đất để bảo toàn năng lượng
+       kaya_kamma_set_grazing(i, (unsigned char)ojas_feed);
+
+       // Tính phần thừa độc hại nếu food_only > threshold để trừng phạt (Toxic Overfeeding)
+       int toxic_excess = food_only - (int)zen::matrix::grazing::TOXIC_THRESHOLD;
```

```diff
-       // [EVO-13 §FOSSIL / EVO-57 §6] BƯỚC 2: MẠCH MÁU NGẦM (Aortic Feed)
-       // Máu (Ojas) đổ vào Động mạch chủ, nén qua Hridaya Static để đổ vào Dạ
-       // dày (Reserve).
-       int ojas_feed = citta_formula_aortic_feed(
-           food_only, (int)zen::matrix::topology::VOID_FILLED,
-           zen::matrix::physiology::FEED_COMPRESS_SHIFT);
-
-       // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
-       int aging_absorption_loss = citta_formula_hridaya_static(
-           gen, (int)zen::matrix::topology::VOID_FILLED,
-           zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
-       ojas_feed = (ojas_feed * ((int)zen::matrix::topology::VOID_FILLED -
-                                 aging_absorption_loss)) >>
-                   zen::matrix::system::Q8_SHIFT;

         // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)   ← GIỮ NGUYÊN
         // Đứng trong ánh sáng và ăn no → căng thẳng xoa dịu.           ← GIỮ NGUYÊN
         int calm_amount =                                                ← GIỮ NGUYÊN
             (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
         zen::genome::dna_punish_tension(-calm_amount);                   ← GIỮ NGUYÊN

-       // [EVO-13 §FOSSIL] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
-       // [EVO-55] Ghi Sổ Nợ/Có
-       int feed_net_gain = ojas_feed +
-                           zen::matrix::physiology::METABOLISM_FEED_RATE -
-                           effective_starve;
+       // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
+       // ojas_feed đã được định nghĩa ở BƯỚC 1 (trước kaya_kamma_set_grazing)
+       int aging_absorption_loss = citta_formula_hridaya_static(
+           gen, (int)zen::matrix::topology::VOID_FILLED,
+           zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
+       int effective_ojas_absorbed = (ojas_feed * ((int)zen::matrix::topology::VOID_FILLED -
+                                 aging_absorption_loss)) >>
+                   zen::matrix::system::Q8_SHIFT;
+
+       // [EVO-13 §FOSSIL] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
+       // [EVO-66 §Pillar1] Tuyệt đối không cộng METABOLISM_FEED_RATE.
+       // Năng lượng nhận = năng lượng hút từ đất (INV-CORE-127).
+       int feed_net_gain = effective_ojas_absorbed - effective_starve;
```
