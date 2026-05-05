# [SANDBOX] EVO-59: Chirality Scent Modulation (Đường B)
> **Trạng thái:** ✅ MERGED (Đã chuyển sang dùng Dyadic Shift thay vì Phép Nhân theo EVO-60)
## 0. Tuyên Ngôn
**GIỮ NGUYÊN Z-Buffer 5 Pha.** Không phá Invariant. Không giảm chiều.
Chỉ thêm **1 hệ số nhân Chirality** vào 2 dòng thuế (scent_tax, frustration_tax)
để tạo ra sự đa dạng hành vi giữa Nam/Nữ khi ngửi cùng một mùi.

## 1. Bài Toán Sinh Tồn (Tại Sao Phải Làm?)

### Hiện trạng: Mọi tế bào phản ứng GIỐNG NHAU với mùi
Dù EVO-58 đã thành công tạo ra sự bất đối xứng thời gian trong **sinh sản** 
(reproductive_pressure dùng `citta_relaxation_wave`), nhưng tại Tầng Trao Đổi Chất,
mọi tế bào vẫn chịu **cùng một `scent_tax`** và **cùng một `frustration_tax`** 
bất kể Chirality.

Điều này có nghĩa: với cùng một bãi xác chết (Necro) hoặc cùng một vệt thức ăn (Trail),
tế bào Nam và Nữ phản ứng y hệt nhau. Sự bất đối xứng thời gian chỉ tồn tại ở 
cửa sinh sản, nhưng bị triệt tiêu hoàn toàn ở cửa trao đổi chất. Đây là một lỗ hổng
đối xứng (Symmetry Gap).

### Mục tiêu: Lan truyền Chirality vào Tầng Trao Đổi Chất
- **Chirality=0 (Nam):** `scent_tax` (phạt Necro) BỊ NÉN → stress tan nhanh.
  `frustration_tax` (phạt Trail) KHUẾCH ĐẠI → hưng phấn mạnh khi đuổi mồi.
  **Kết quả:** Tự do, xông xáo, ít bị gặm nhấm bởi xác chết, nhưng dễ chết vì 
  liều lĩnh đuổi theo mùi thức ăn.

- **Chirality=1 (Nữ):** `scent_tax` (phạt Necro) KHUẾCH ĐẠI → stress dính lâu.
  `frustration_tax` (phạt Trail) BỊ NÉN → ít hưng phấn, bình tĩnh hơn khi có mồi.
  **Kết quả:** Gặm nhấm nỗi đau lâu hơn, nhạy cảm với nguy hiểm, nhưng 
  sống dai hơn vì không liều mạng đuổi mồi.

## 2. Cơ Chế Toán Học

### 2.1. Hàm đã có sẵn: `citta_relaxation_wave(theta, chirality)`
```
phase = (theta ^ (-chirality)) & 0xFF
output = (phase * phase) >> 8    // Parabola x²/255
```
- Chirality=0, theta=0: output=0 (khởi đầu nhẹ nhàng)
- Chirality=0, theta=255: output=254 (đỉnh cuối cùng)
- Chirality=1, theta=0: output=254 (đỉnh ngay lập tức)  
- Chirality=1, theta=255: output=0 (thoái trào dần)

### 2.2. Công thức điều chế (Modulation)

#### Necro Sensitivity (Nhạy cảm với Mùi Chết)
```
necro_sensitivity = citta_relaxation_wave(reserve, chirality)
```
- **Chirality=0 (Nam), Reserve thấp (đói):** sensitivity ≈ 0. 
  → Đói mà thấy xác chết → "kệ, đi tìm đồ ăn." (Stress = 0)
- **Chirality=0 (Nam), Reserve cao (no):** sensitivity ≈ 254.
  → No mà thấy xác chết → spike stress rồi tan nhanh.
- **Chirality=1 (Nữ), Reserve thấp (đói):** sensitivity ≈ 254.
  → Đói mà thấy xác chết → HOẢNG LOẠN (stress dính ngay lập tức!)
- **Chirality=1 (Nữ), Reserve cao (no):** sensitivity ≈ 0.
  → No mà thấy xác chết → bình thản (đã quen với đau thương).

#### Trail Drive (Khao Khát Mùi Sống)
```
trail_drive = citta_relaxation_wave(reserve, chirality ^ 1)   // ĐẢO chirality!
```
- **Chirality=0 (Nam), đảo thành 1:** reserve thấp → drive ≈ 254.
  → Đói + ngửi Trail → ĐIÊN CUỒNG đuổi theo (frustration cực đại!)
- **Chirality=1 (Nữ), đảo thành 0:** reserve thấp → drive ≈ 0.
  → Đói + ngửi Trail → bình tĩnh tìm kiếm (frustration gần 0).

## 3. BẢN CẮT RAW DIFF (Chờ Lệnh Merge)

### 3.1. samsara_matrix.json
```json
// [NEW] Thêm vào PHYSIOLOGY:
"CHIRALITY_SCENT_SHIFT": 8,
```

### 3.2. citta/samsara_metabolism.hpp (dòng 86-139)

#### 3.2.a. Lấy Chirality (Thêm sau dòng 88, lấy gen)
```cpp
// [NEW] [EVO-59] Chirality cho Scent Modulation
        int chirality = gen & 1; // 0 = Forward Time (Nam), 1 = Reverse Time (Nữ)
```

#### 3.2.b. Điều chế scent_tax (Thay dòng 117)
```cpp
// [MODIFY] dòng 117
// Cũ:
//   int scent_tax = -(net_scent >> safe_necro_shift);
// Mới: [EVO-59] Chirality Necro Modulation
        int raw_scent_tax = -(net_scent >> safe_necro_shift);
        int necro_sensitivity = citta_relaxation_wave((int)reserve, chirality);
        int scent_tax = (raw_scent_tax * necro_sensitivity)
            >> zen::matrix::physiology::CHIRALITY_SCENT_SHIFT;
```
> **Giải thích:**
> - `raw_scent_tax` giữ nguyên logic cũ (Z-Buffer vẫn hoạt động bình thường).
> - `necro_sensitivity` điều chế cường độ phản ứng theo Chirality.
> - `>> CHIRALITY_SCENT_SHIFT` (8) để giữ kết quả trong dải hợp lý 
>   (raw_tax max ~16, sensitivity max 254 → 16*254=4064 >> 8 = 15).

#### 3.2.c. Điều chế frustration_tax (Thay dòng 139)
```cpp
// [MODIFY] dòng 139
// Cũ:
//   int frustration_tax = (scent_nav * hunger) >> (COST_DERIV_SHIFT + VENOUS_TRAIL_SHIFT);
// Mới: [EVO-59] Chirality Trail Modulation (Đảo Chirality!)
        int trail_drive = citta_relaxation_wave((int)reserve, chirality ^ 1); // FLIP!
        int raw_frustration = (scent_nav * hunger) 
            >> (zen::matrix::physiology::COST_DERIV_SHIFT 
                + zen::matrix::physiology::VENOUS_TRAIL_SHIFT);
        int frustration_tax = (raw_frustration * trail_drive) 
            >> zen::matrix::physiology::CHIRALITY_SCENT_SHIFT;
```
> **Giải thích:**
> - `chirality ^ 1` đảo ngược Chirality để Trail Drive có hình dáng đối lập với Necro Sensitivity.
> - Nam (chirality=0 → flip=1): Reserve thấp → drive CAO → đuổi mồi điên cuồng.
> - Nữ (chirality=1 → flip=0): Reserve thấp → drive THẤP → bình tĩnh khi đói.

---

## 4. Kiểm Toán Invariants (Tại Sao Đường B An Toàn?)

| Invariant | Z-Buffer 5 Pha | Đường B |
|---|---|---|
| Ordering Transitivity (Necro > Trail > Empty) | ✅ Giữ nguyên | ✅ Giữ nguyên |
| Global Phase Priority | ✅ citta_max | ✅ citta_max (không đổi) |
| Branchless O(1) | ✅ | ✅ (chỉ thêm 2 phép nhân + 2 shift) |
| Bảo toàn A21 | ✅ | ✅ (Thuế vẫn trừ Reserve) |
| Determinism | ✅ | ✅ (Chirality = gen & 1, deterministic) |
| Debugability | ✅ | ✅ (Chirality bit là observable) |

**Kết luận:** Đường B **KHÔNG phá bất kỳ Invariant nào.** Nó chỉ thêm 
một lớp điều chế (Modulation Layer) lên trên hệ thống hiện tại, giống như 
bộ lọc màu đặt trước mắt kính — thế giới bên ngoài không đổi, nhưng 
mỗi tế bào nhìn thấy nó theo cách riêng.

## 5. Hành Vi Trồi Sinh Dự Kiến

| Tình huống | Chirality=0 (Nam) | Chirality=1 (Nữ) |
|---|---|---|
| Đói + Ngửi Trail | Điên cuồng đuổi theo (frustration CAO) | Bình tĩnh tìm kiếm (frustration THẤP) |
| Đói + Ngửi Necro | Kệ, đi tiếp (scent_tax ≈ 0) | Hoảng loạn, dính stress (scent_tax CAO) |
| No + Ngửi Trail | Ít phản ứng (drive giảm) | Ít phản ứng (drive giảm) |
| No + Ngửi Necro | Stress spike rồi tan | Bình thản (đã chai lì) |
| Vùng xác chết dày đặc | Xông vào, chịu sốc nhẹ, chạy qua nhanh | Né tránh sớm, nhạy cảm, sống dai hơn |
| Cạnh tranh thức ăn | Liều mạng giành giật → dễ chết | Chờ đợi, nhường → sống dai |

---

> **Lệnh Khởi Hành:** Đợi Người Đào Kênh thẩm định Sandbox Đường B. Diff chỉ thay đổi
> **3 dòng code** trong `samsara_metabolism.hpp` + **1 hằng số** trong `samsara_matrix.json`.
> Nếu anh đồng ý, em sẽ merge và chạy Naraka.
