# BÃI THỬ NGHIỆM [EVO-63] ECOLOGICAL PHASE INVERSION (Đảo Pha Lượng Tử Sinh Thái)
> **Quyền lực Sandbox:** Không gian thử nghiệm tịnh tiến theo luật G.1. Chỉ được trộn mã (Merge) khi Người Đào Kênh duyệt Diff này.

## 1. Mục Tiêu (The Zen Origin)
Dùng **XOR (`^`)** để tạo Bộ dao động thư giãn (Relaxation Oscillator) cho 3 Nguồn Lực Môi Trường đập vào Hệ thần kinh (`Tension` & `Scar`). Tương tự cách `citta_relaxation_wave_shift` trong `prajna_ganita.hpp` dùng `theta ^ (-chirality)` để lật pha Nam/Nữ.

**3 Lực được Đảo pha:**
1. **`[7.Oja ──▶ 1.Ten]` Vị giác:** Hoảng loạn + ăn no = xoa dịu. Lười biếng + ăn no = sốc năng lượng.
2. **`[8.Phe ──▶ 1.Ten]` Khứu giác:** Bình tĩnh + mùi sợ = bỏ chạy (Flight). Cực kỳ hoảng loạn + mùi sợ = **Đóng băng (Freeze Response)**.
3. **`[3.Sca(Xác) ──▶ 3.Sca(Sống)]` Đồng loại:** Khỏe mạnh ăn xác = nuốt độc. Trầm cảm ăn xác = **Catharsis (Đồng điệu Nỗi đau)**.

**1 Lực BỊ LOẠI sau Audit:**
- ❌ `[4.Den ──▶ 1.Ten]` Ngột ngạt: `crowding_panic` chỉ dao động 0-16 (t6_density max=8, shift<<1). Giá trị quá nhỏ, XOR chỉ lật được 1 bit thấp → vô dụng. **GIỮ PUNISH.**

## 2. BIÊN BẢN AUDIT (Rà soát trước Merge)

| Lỗ hổng | Mức | Phán quyết |
|---|---|---|
| `crowding_panic` (0-16) quá nhỏ cho XOR | 🔴 | Loại khỏi EVO-63. Giữ `dna_punish_tension`. |
| `dna_xor_tension` bỏ qua `tension_pump` | 🟢 | `DEATH_APOPTOSIS_MAX = 255 = Byte max`. XOR ∈ [0,255] → không bao giờ tràn. An toàn. |
| 5 phép cộng sau XOR có thể đè bẹp hiệu ứng | 🟢 | Đây là Vật lý học đúng. XOR chỉ là 1 trong nhiều lực. Nỗi đau vật lý có quyền thắng. |

## 3. RAW DIFF ĐỀ XUẤT

### 📄 File: `citta/karma_sankhara.hpp` (dòng 167)
**Mục đích:** Cung cấp ống dẫn (Chokepoint) lật pha cho Tension.

```diff
--- citta/karma_sankhara.hpp
+++ citta/karma_sankhara.hpp
@@ -167,6 +167,15 @@
 }
+
+// [EVO-63] Phase Inversion (Đảo pha lượng tử) bằng XOR
+// Tương tự citta_relaxation_wave_shift dùng theta ^ (-chirality) trong ganita.
+// XOR ∈ [0,255] → không cần clamp, không tràn Byte.
+inline void dna_xor_tension(int mask) {
+  int cur = static_cast<int>(
+      current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
+  int nxt = cur ^ mask;
+  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
+      static_cast<Byte>(nxt);
+}
 inline void dna_mask_tension(int keep_mask) {
```

### 📄 File: `citta/samsara_metabolism.hpp` (dòng 175)
**Mục đích:** Khứu giác Đám đông — Freeze Response.

```diff
--- citta/samsara_metabolism.hpp (dòng 175)
+++ citta/samsara_metabolism.hpp
-      zen::genome::dna_punish_tension(phero_panic_tax);
+      // [EVO-63] Khứu giác XOR: Đã hoảng loạn cực độ + ngửi mùi sợ = Đóng Băng (Freeze)
+      zen::genome::dna_xor_tension(phero_panic_tax);
```

### 📄 File: `citta/samsara_metabolism.hpp` (dòng 271)
**Mục đích:** Vị giác Ojas — Sốc năng lượng hoặc Xoa dịu.

```diff
--- citta/samsara_metabolism.hpp (dòng 271)
+++ citta/samsara_metabolism.hpp
-      zen::genome::dna_punish_tension(-calm_amount);
+      // [EVO-63] Ojas XOR: Hoảng loạn + ăn no = xoa dịu. Lười biếng + ăn no = sốc.
+      zen::genome::dna_xor_tension(calm_amount);
```

### 📄 File: `citta/karma_intercellular.hpp` (dòng 182-185)
**Mục đích:** Cannibalism Catharsis — Đồng điệu Nỗi đau. `GRIEF_SHIFT` đổi từ 3→2 (max 63 thay vì 31) để mặt nạ XOR đủ mạnh.

```diff
--- citta/karma_intercellular.hpp (dòng 182-185)
+++ citta/karma_intercellular.hpp
-  // [EVO-56 §3.3] Vòng Xoáy Tang Tóc: 3.Sca(xác) → 3.Sca(bản thân)
-  constexpr int GRIEF_SHIFT = 3;  // [BYPASS_MAGIC] Nhận 1/8 Sẹo của xác
+  // [EVO-63] Sinh thái học XOR: Ăn xác lật pha Nỗi đau (Catharsis/Shock)
+  constexpr int GRIEF_SHIFT = 2;  // [BYPASS_MAGIC] Mặt nạ XOR max 63
   int trauma_bite = (nb_scar >> GRIEF_SHIFT) & apply & is_corpse;
-  int scar_my_can = citta_clamp(my_scar + trauma_bite, 0, (int)zen::matrix::topology::VOID_FILLED);
+  int scar_my_can = my_scar ^ trauma_bite; // O(1) Không cần clamp
```

---
> 🛑 **NGHI THỨC AUDIT GATE:** Đã khai báo Sandbox + Biên bản Audit xong. Agent đang đợi Người Đào Kênh duyệt Diff trên trước khi đụng vào Lõi C++.
