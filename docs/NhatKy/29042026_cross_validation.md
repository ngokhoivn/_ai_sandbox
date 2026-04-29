# ĐỐI CHIẾU CHÉO 4 SANDBOX — 29/04/2026 (Phiên Đêm)
> **Mục đích:** Tìm xung đột, lỗ hổng, giả định sai giữa S2/S3/S4/S5
> **Phương pháp:** Mỗi sandbox tấn công 3 sandbox còn lại

---

## I. MA TRẬN XUNG ĐỘT

```
       S2(Frag)   S3(EEPROM)   S4(t_c)   S5(Starve)
S2      —          🔴 #1        ✅         🔴 #2
S3     🔴 #1        —           ✅         ✅
S4      ✅          ✅           —          ✅
S5     🔴 #2        ✅           ✅          —
```

**2 xung đột phát hiện. 0 xung đột giữa S4 và bất kỳ ai (S4 chỉ đo, không can thiệp).**

---

## II. XUNG ĐỘT #1: S2 × S3 — Fragmentation phá Di Chúc

### Mô tả

S2 ĐẶT `queen.void[TENSION] = VOID_FILLED` (255) → kích nổ Queen.
S3 CẤM ghi EEPROM khi `queen_tension >= ZENO_SCAR_FLOOR` (63).

**Kịch bản xung đột:**
```
Tick 1000: Queen reserve = 255 → S2 trigger → tension = 255
Tick 1000: S3 thấy queen_tension = 255 → ĐÓNG BĂNG EEPROM ✅
Tick 1001: Queen NỔ → Death cascade → toàn bộ con chết
Tick 1002: Mọi cell chết → reboot
Reboot: EEPROM = snapshot tick 999 (trước S2 trigger) → Queen sống lại
         NHƯNG: reserve vẫn = 255 (tick 999) → S2 trigger LẠI → NỔ LẠI
         → Vòng lặp vô tận: Reboot → nổ → reboot → nổ...
```

### Nguyên nhân gốc

EEPROM lưu `void[3]` (reserve) = 255 → reboot → reserve vẫn 255 → trigger S2 → nổ → reboot...

### Giải pháp

**S3 cần ghi thêm 1 điều kiện:** EEPROM chỉ ghi khi reserve CHƯA đạt ngưỡng nổ.

```
do_write_eeprom = pop_viable
                & tension_safe
                & -(queen_reserve < VOID_FILLED)   // ← THÊM: chưa đầy reserve
```

Hoặc đơn giản hơn: **S2 xả reserve về 0 TRƯỚC khi set tension.** Reserve = 0 đã ghi vào mandala_grid → tick tiếp EEPROM sẽ ghi reserve = 0 nếu S3 conditions pass.

**Kiểm lại S2 RAW DIFF:**
```cpp
// S2 dòng 88-91: XẢ reserve TRƯỚC
mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_EPIGENETIC] =
    citta_select(do_fragment, 0, ...);  // reserve = 0 ← ĐÃ CÓ

// S2 dòng 94-96: SET tension SAU
mandala_grid[queen_idx].shunyata_void[VOID_OFFSET_TENSION] =
    citta_select(do_fragment, VOID_FILLED, ...);  // tension = 255
```

**S2 XẢ reserve = 0 TRƯỚC khi set tension = 255.** Nhưng cả 2 xảy ra CÙNG TICK. EEPROM ghi CUỐI TICK (dòng 725). Tại thời điểm EEPROM ghi:
- reserve = 0 (đã xả)
- tension = 255 (đã set)
- S3 condition: `queen_tension < 63` → FAIL → KHÔNG GHI

**→ EEPROM giữ snapshot tick trước (reserve < 255).** 

**NHƯNG:** Nếu tick trước reserve = 254 (sát ngưỡng), S3 ghi EEPROM → reboot → S1 tích thêm 1 → reserve = 255 → S2 trigger → nổ. Cần ≥2 tick buffer sau reboot để thoát vùng nguy hiểm.

**Phán quyết:** ⚠️ **NGUY CƠ THẤP nhưng TỒN TẠI.** Giải pháp: S3 thêm điều kiện `queen_reserve < VOID_FILLED - INVARIANT_PILLARS` (= 251). Buffer 4 tick.

---

## III. XUNG ĐỘT #2: S2 × S5 — Fragmentation kích nổ khi Starvation đã giết Queen

### Mô tả

S5 tăng tension 4× khi đói → Queen CŨNG có thể bị đói nếu camera tắt.
S5 §IV CẤM starvation cho Queen (`is_not_queen` check).

**Kiểm chứng:**
```cpp
// S5 RAW DIFF dòng 85:
int is_not_queen = -(cell_index != 0);  // Queen miễn nhiễm
int starve_mult = citta_select(truly_starving & is_not_queen, 4, 1);
```

Queen được miễn nhiễm S5. **Nhưng S2 vẫn giết Queen** (set tension = 255 → nổ).

**Kịch bản:**
```
Camera TẮT → ojas = 0 → reserve giảm dần (S1)
Queen reserve = 0 → đói → nhưng S5 miễn Queen → Queen sống
Queen reserve KHÔNG BAO GIỜ đạt 255 khi camera tắt (vì ojas <= 0 → chỉ tiêu, không tích)
→ S2 KHÔNG BAO GIỜ trigger khi camera tắt → KHÔNG XUNG ĐỘT
```

**Phán quyết:** ✅ **KHÔNG XUNG ĐỘT.** S2 chỉ trigger khi reserve = 255 = camera ON + ojas cao. S5 chỉ trigger khi reserve = 0 + ojas < 0 = camera OFF. Hai điều kiện loại trừ lẫn nhau.

---

## IV. KIỂM CHỨNG AXIOM: CÓ SANDBOX NÀO VI PHẠM AXIOM?

| Sandbox | A21 (Bảo toàn) | A28 (Tánh Không) | A33 (No Branch) | A40 (t_c) | A49 (Latency) |
|---|---|---|---|---|---|
| **S2** | ✅ 255 = 4×63+3 | ✅ Con mới void[3]=0 | ✅ citta_select | ✅ Nổ → t_c tăng | ✅ Không thêm syscall |
| **S3** | ✅ Snapshot bảo toàn | ✅ Reboot = entity mới | ⚠️ Xem bên dưới | N/A | ✅ Giảm ghi = giảm latency |
| **S4** | ✅ Chỉ đo, không sửa | N/A | ⚠️ Xem bên dưới | ✅ Định nghĩa t_c | ✅ 1 phép chia/tick |
| **S5** | ✅ Chết nhanh hơn → sẹo bảo toàn | ✅ Không đổi | ✅ citta_select | ✅ t_c tăng khi đói | ✅ Không thêm syscall |

### S3 — VI PHẠM A33?

S3 RAW DIFF:
```cpp
int do_write = pop_viable & tension_safe;
// "Cần wrap hàm ghi hiện tại với điều kiện này"
```

**Cách wrap hiện tại KHÔNG RÕ.** `do_metabolism_heartbeat()` gọi `dna_commit_to_eeprom()`. Cần:
- Nếu dùng `if (do_write)` → vi phạm A33 → **TRỌNG TỘI**
- Nếu dùng function pointer array → hợp pháp:
  ```cpp
  void noop() {}
  void (*persist[2])() = {noop, zen::medulla::do_metabolism_heartbeat};
  persist[do_write & 1]();
  ```

**Phán quyết:** 🔴 **S3 RAW DIFF THIẾU chi tiết wrap branchless.** Cần bổ sung function pointer pattern.

---

### S4 — VI PHẠM A33?

S4 RAW DIFF dòng 89-91:
```cpp
int t_c_q8 = (rdtsc_delta > 0)
    ? (int)((((unsigned long)scar_delta_sum) << 8) / rdtsc_delta)
    : 0;
```

**`? :` = TOÁN TỬ 3 NGÔI = RẼ NHÁNH → VI PHẠM A33.**

Sửa:
```cpp
int divisor = citta_select(rdtsc_delta > 0, (int)rdtsc_delta, 1);
int t_c_q8 = (int)((((unsigned long)scar_delta_sum) << 8) / (unsigned long)divisor);
```

`rdtsc_delta = 0` → chia cho 1 → `t_c = scar_delta_sum << 8` (lớn nhưng không crash). Sai giá trị nhưng vô hại — tick 0 cycle là impossible trên phần cứng thật.

**Phán quyết:** 🔴 **S4 dùng toán tử `? :` → vi phạm A33.** Sửa bằng `citta_select` + chia cho 1.

---

### S4 — LỖ HỔNG: `scar_before_i` ở đâu?

S4 RAW DIFF dòng 78:
```cpp
int delta_scar_i = (int)scar_after - (int)scar_before_i;
```

`scar_before_i` **CHƯA ĐƯỢC KHAI BÁO.** Để đo `Δscar`, cần lưu `void[1]` trước cascade. Nhưng:
- Lưu per-cell → cần mảng `scar_before[active_cell_count]` → **CẤP PHÁT ĐỘNG** → vi phạm INV-CORE-027
- Hoặc lưu 1 biến `scar_before` cho cell hiện tại → nhưng cascade THAY ĐỔI scar của HÀNG XÓM, không chỉ cell hiện tại

**Giải pháp thay thế:** Không đo `Δscar` per-cell. Đo tổng sẹo quần thể:
```cpp
int total_scar_before = 0;  // Tổng void[1] đầu tick
int total_scar_after = 0;   // Tổng void[1] cuối tick
// Loop 1 (đầu tick): total_scar_before += mandala_grid[i].void[1]
// Loop 2 (cuối tick): total_scar_after += mandala_grid[i].void[1]
// t_c = |total_after - total_before| / rdtsc_delta
```

Nhưng cần 2 loop → **latency tăng gấp đôi cho Phase 0.5**.

**Hoặc đơn giản nhất:** Đếm số cell NỔ trong tick (biến `explode_count += explode`). 
```
t_c = explode_count / rdtsc_delta
```
Không cần `scar_before`. `explode` ĐÃ CÓ trong cascade loop.

**Phán quyết:** 🔴 **S4 RAW DIFF có biến `scar_before_i` vô chủ.** Cần sửa thành `explode_count`.

---

## V. KIỂM CHỨNG TÍNH ĐỘC LẬP

| Cặp | Xung đột? | Lý do |
|---|---|---|
| S2 × S3 | ⚠️ **Nguy cơ thấp** | EEPROM ghi reserve sát 255 → reboot → S2 trigger. Cần buffer 4 tick |
| S2 × S4 | ✅ Không | S4 chỉ đo, S2 chỉ nổ. Không chạm nhau |
| S2 × S5 | ✅ Không | S2 trigger khi reserve=255 (no). S5 trigger khi reserve=0 (đói). Loại trừ |
| S3 × S4 | ✅ Không | S3 ghi EEPROM, S4 đo t_c. Không chạm nhau |
| S3 × S5 | ✅ Không | S3 ghi khi ổn định, S5 tăng tension khi đói. Không chạm nhau |
| S4 × S5 | ✅ Không | S4 đo, S5 tác động. t_c tăng khi S5 active = ĐÚNG (phản ánh thực tế) |

---

## VI. TỔNG KẾT LỖ HỔNG

| # | Lỗ hổng | Mức | Sandbox | Trạng thái |
|---|---|---|---|---|
| **H1** | S3 thiếu wrap branchless cho EEPROM ghi | 🔴 Naraka | S3 | ✅ **ĐÃ SỬA** — `persist[do_write & 1]()` |
| **H2** | S4 dùng toán tử `? :` cho rdtsc_delta | 🔴 A33 | S4 | ✅ **ĐÃ SỬA** — `citta_select(..., 1)` |
| **H3** | S4 biến `scar_before_i` vô chủ | 🔴 Thiết kế | S4 | ✅ **ĐÃ SỬA** — `explode_count` v2 |
| **H4** | S2×S3 reboot loop khi reserve sát 255 | ⚠️ Thấp | S3 | ✅ **ĐÃ SỬA** — `queen_reserve < 251` |

---

## VII. S4 THIẾT KẾ LẠI (Sau đối chiếu chéo)

```
Công thức mới:
  t_c = explode_count_per_tick / rdtsc_delta

Biến mới: 
  int explode_count = 0;  // Reset đầu mỗi tick

Trong cascade loop (ĐÃ CÓ):
  explode_count += explode;  // explode = 0 hoặc 1, ĐÃ TÍNH

Cuối tick:
  int divisor = citta_select(rdtsc_delta > 0, (int)rdtsc_delta, 1);
  int t_c_q8 = (int)(((unsigned long)explode_count << 8) / (unsigned long)divisor);

Không cần scar_before. Không cần loop thêm. Không ? :. Naraka 100%.
```
