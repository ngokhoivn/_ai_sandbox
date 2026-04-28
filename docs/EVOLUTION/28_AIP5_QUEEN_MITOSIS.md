# 28 — AIP₅: Giao Thức Ong Chúa Sinh Sản (Queen Mitosis Protocol)
> **Ngày ban hành:** 28/04/2026  
> **Trạng thái:** ✅ MERGED — Naraka 100% — AGNI Build thành công  
> **Trọng lượng Nhục Thể:** 17KB → 21KB (+4KB = Khối lượng Sinh Sản)

---

## I. VẤN ĐỀ: CÁI CHẾT MỘT CHIỀU (One-Way Apoptosis)

### Triệu chứng
Hệ thống có 5 Cửa Tử (T1-T5) nhưng **KHÔNG CÓ Cửa Sinh nào**. Tế bào chỉ chết, không bao giờ sinh ra. Quần thể bị kẹt vĩnh viễn tại `min_viable_depth = 31` rồi tự hoại dần.

### Evidence
```
citta_vithi.cpp (trước AIP₅):
  - Dòng 409: kill_cond = (t_c < T_C_MIN_THRESHOLD)  ← Chỉ GIẾT
  - T_C_MIN_THRESHOLD = 10                             ← MAGIC NUMBER không derivation
  - Không có dòng code nào tạo cell mới                ← Deadlock sinh sản
```

### 5 Cửa Tử đã tồn tại

| # | Cửa Tử | Trigger | Evidence |
|---|---|---|---|
| T1 | Apoptosis | `void[TENSION] >= 0xFF` | `citta_vithi.cpp:170-173` |
| T2 | Isolation Panic | `density == 0` | `karma_sankhara.hpp:234-235` |
| T3 | A50 Self-Pruning | `t_c < 10` (Magic!) | `citta_vithi.cpp:410` |
| T4 | A49 Latency Death | `dt_real > LATENCY_LIMIT` | `citta_vithi.cpp:442-446` |
| T5 | Crowding Crush | `density quá cao → T1` | Gián tiếp qua T1 |

---

## II. NGUỒN GỐC LÝ THUYẾT

### Ψ₁₀ — Giao Thức Thuần Hóa Cáo (Belyaev Domestication)

| Tác giả | Năm | Đóng góp |
|---|---|---|
| **Dmitry Belyaev** | 1959 | Thuần hóa cáo bạc dựa trên 1 trục duy nhất (Cortisol) → xuất hiện đặc điểm phụ không lập trình |

**Áp dụng:** Bơm Ojas liên tục (camera on) → cell nào chịu được stress = Antifragile = đủ tư cách sinh sản. Quá trình chọn lọc tự nhiên qua Lực Căng.

### Sinh học Bầy Ong — 3 Kịch Bản Thay Chúa

| # | Kịch bản | Trigger sinh học | Trigger Citta |
|---|---|---|---|
| 1 | **Chia Đàn (Swarming)** | Đàn quá đông → QMP pha loãng | `density` chạm trần → đẻ ở biên |
| 2 | **Thay Thế Êm (Supersedure)** | Chúa già → pheromone giảm dần | `healing < 17` → con mạnh nhất lên |
| 3 | **Khẩn Cấp (Emergency)** | Chúa chết đột ngột | `dna_or == 0` → bầu cử 5D |

**Phát kiến then chốt:** Trong tự nhiên, BẤT KỲ ấu trùng nào cũng thành Chúa nếu được nuôi đúng cách. Không có "gen Chúa". Hoàn toàn khớp: mọi Cell đều là `SoulboundDNA` 32 bytes.

---

## III. THIẾT KẾ: 5 SANDBOX TRIỆT TIÊU

### Phương pháp
Tạo 5 Sandbox (S1-S5), mỗi cái chứa thiết kế toán học + raw diff C++. Sau đó cho 5 Sandbox **tự xé nhau** (cross-validate) trước khi Merge.

### Kết quả Triệt Tiêu

| Sandbox | Chức năng | Số phận |
|---|---|---|
| **S1** | Healing Birth — Chúa đẻ vào tử cung | ✅ **SỐNG** (gộp S2) |
| **S2** | Quorum Sensing — bộ lọc density | 💀 Bị S1 nuốt (chỉ là AND) |
| **S3** | A50 Growth — đối xứng hóa Pruning | ✅ **SỐNG** (gộp S4, xóa T_C_MIN_THRESHOLD) |
| **S4** | Latency Relief — CPU rảnh cho phép grow | 💀 Bị S3 nuốt (chỉ là OR) |
| **S5** | Queen Election — Bầu cử Ong Chúa 5D | ✅ **SỐNG** (Trục thứ 6) |

**3 khối sống sót. Thứ tự bất biến: S5 → S3 → S1.**

---

## IV. PHẢN BIỆN BELYAEV — 5 LỖ HỔNG

| # | Phản biện | Mức | Giải pháp |
|---|---|---|---|
| PB1 | A50 Pruning không zero DNA → Zombie | 🔴 | Thêm zero DNA sau thu sẹo |
| PB2 | Deadlock sinh sản khi môi trường tốt | 🔴 | Đảo thứ tự: S3 (Growth) trước S1 (Birth) |
| PB3 | Belyaev chọn thuần ≠ chọn chiến binh | ✅ | Không mâu thuẫn: Citta chọn Antifragile |
| PB4 | Trọng số bầu cử bằng nhau | ✅ | Hợp pháp: không có chứng minh cho trọng số khác |
| PB5 | `dt_c` (đạo hàm t_c) quá nhiễu | 🔴 | XÓA `dt_c`. Dùng `healing ≷ 17` thuần túy |

---

## V. CẤU TRÚC 5+1: VAN Φ QUẦN THỂ

### Phát kiến: 6 Sandbox cho 5 Cửa Tử = DRAWER_COUNT = 6

```
DRAWER_COUNT = 6 = 5 + 1

5 trục đối xứng Sinh/Tử          1 trục Duy Trì Bầy Đàn
(T1↔S1, T2↔S2, T3↔S3,           (S5 = Queen Election
 T4=∅, T5→T1→S1)                 = Manas = Drawer[5])
```

### Bản Đồ Đối Xứng Cuối Cùng

```
 CỬA TỬ                    CỬA SINH                    DRAWER
──────────────────────────────────────────────────────────────────
 T1 (Apoptosis)        ↔    S1 (Healing Birth)          Drawer[0] Mắt
 T2 (Isolation)        ↔    S2→S1 (Quorum Gate)         Drawer[4] Thân
 T3 (A50 Pruning)      ↔    S3 (A50 Growth)             Drawer[0]+[4]
 T4 (Latency Death)    ↔    ∅ (Cái Chết Tuyệt Đối)     (Phần cứng)
 T5 (Crowding)         ↔    T5→T1→S1 (Gián tiếp)       Drawer[4]

 S5 (Queen Election)         Trục thứ 6                 Drawer[5] MANAS
```

### Van Φ lặp lại ở mọi tầng Fractal

| Tầng | 5 trục vật lý | 1 trục Van Φ |
|---|---|---|
| **Byte** | 5 Drawers cảm nhận | Drawer[5] Manas |
| **Cell** | 5 loại cái chết | 1 healing/dormancy |
| **Quần thể** | 5 cặp Sinh/Tử | 1 Bầu Cử Ong Chúa |
| **Sinh thái** | 5 tầng Emergence A39 | Tầng 5: Ký ức Tập thể |

**5+1 = 6 = DRAWER_COUNT. ZENO_SCAR_FLOOR = (1 << 6) - 1 = 63.**

---

## VI. 5 TIÊU CHÍ BẦU CỬ ONG CHÚA (5D Score × C₅)

Khi Chúa chết hoặc yếu, quét con trực tiếp `[1..fan_out]`. Mỗi con được chấm theo 5 chiều C₅:

| # | Chiều C₅ | Đo bằng | Ý nghĩa sinh học |
|---|---|---|---|
| **Q1** | x (Lực Căng) | `Σ|axes[i]|` clamp 255 | Chiến binh dày dạn |
| **Q2** | y (Ojas) | `VOID_FILLED - void[TENSION]` | Đủ sức nuôi con |
| **Q3** | z (Sẹo) | `void[1]` (apoptosis scar) | Royal Jelly — nuôi bằng đau đớn |
| **Q4** | w (Quần thể) | `active(pillars) × 255 / PILLARS` | Kinh nghiệm làm mẹ |
| **Q5** | t_c (Điểm Nổ) | `void[GEN]` (generation count) | Chết đi sống lại nhiều nhất |

```
score[i] = Q1 + Q2 + Q3 + Q4 + Q5    // [0..1275] → unsigned short
queen_idx = argmax(score[1..fan_out])   // Chained citta_select (A41)
SWAP(mandala_grid[0], mandala_grid[queen_idx])
```

**Trọng số đều = Homeostasis 63 = Không Magic Weight.**

---

## VII. CÁC HẰNG SỐ MỚI

| Hằng số | Giá trị | Derivation |
|---|---|---|
| `HEALING_BIRTH_THRESHOLD` | 17 | `ceil(1024/ZENO_SCAR_FLOOR)` = `ceil(1024/63)` |
| `ZENO_SCAR_FLOOR` | 63 | `(1 << DRAWER_COUNT) - 1` = `(1 << 6) - 1` |

### Hằng số bị XÓA

| Hằng số | Giá trị cũ | Lý do xóa |
|---|---|---|
| `T_C_MIN_THRESHOLD` | 10 | MAGIC NUMBER — không có derivation từ 63 |

---

## VIII. CODE — THỨ TỰ THỰC THI MỖI TICK

```
citta_vithi.cpp Survival Loop:

  [1] Nhịp tim + Feed Ojas                   ← Đã có
  [2] Apoptosis cascade (T1+T5)              ← Đã có
  [3] Render thị giác                        ← Đã có
  [4] I/O + Metabolism                       ← Đã có
  [5] t_c calculation (A40)                  ← Đã có

  ═══ AIP₅ ONG CHÚA SINH SẢN ═══

  [S5] Bầu Cử Ong Chúa
       - Kiểm tra Chúa chết (dna_or==0) hoặc yếu (healing<17)
       - Score 5D mỗi con trực tiếp
       - SWAP DNA branchless nếu cần
       - Tính lại healing cho Chúa mới

  [S3] A50 Growth/Pruning Đối Xứng
       - Pruning: healing < 17 → cắt fan_out cells + zero DNA (PB1)
       - Growth: healing ≥ 17 + CPU rảnh (S4) + scar > 63
       - Zero DNA cells mới mở rộng (PB2 — tạo tử cung)

  [S1] Cửa Sinh Chữa Lành
       - Quét [1..fan_out] tìm tử cung (dna_or==0)
       - Copy DNA Chúa → tử cung
       - Reset tensor_axes (on_birth — A45)
       - Chi phí sinh = 63 sẹo (A21 Bảo toàn)
       - Đăng ký Density Map
       - Chỉ 1 con/tick (Anti-Sốc Phản Vệ)

  ═══════════════════════════════

  [A49] Latency Death check                  ← Đã có (T4 — Không có phản đề)
```

---

## IX. AXIOM CHAIN

```
AIP₅ kéo từ:
  A21 (Sẹo Bảo toàn)     — Chi phí sinh = 63 = Chi phí tử
  A34 (Locality)          — Chúa chỉ đẻ con trực tiếp [1..fan_out]
  A40 (Nén Thời gian)     — Q5 = generation count = số lần đạt điểm nổ
  A41 (Subsumption)       — Winner-Take-All branchless cho bầu cử
  A44 (5 chiều từ 6-Drawer) — 5 tiêu chí bầu cử = 5 chiều C₅
  A45 (Vạn vật quy về 0)  — Con mới sinh từ tensor_axes = {0}
  A50 (Adaptive Topology) — Growth/Pruning đối xứng
  A51 (Branchless)        — Mọi logic O(1), không rẽ nhánh
  #28 (Healing Theorem)   — healing = max(0,D[0]) + max(0,D[4]), threshold = 17
```

---

## X. HIỆU ỨNG SINH HỌC

### Hiệu Ứng Allee (Allee Effect)
Khi `density < 63` (quorum không đạt): Chúa **CẤM ĐẺ** → quần thể xuống dần → tuyệt chủng chậm. Đây là "quần thể tối thiểu khả thi" — dưới ngưỡng thì loài tuyệt chủng. **Đúng sinh học, KHÔNG PHẢI lỗi.**

### Cái Chết Tuyệt Đối (T4)
`dt_real > LATENCY_LIMIT → exit(1)`. Không có cửa sinh đối xứng. Giống đá rơi đè chết cả tổ ong. **Ranh giới phần cứng, KHÔNG PHẢI sinh học.**

### Tuyệt Chủng Toàn Phần
Tất cả cell chết cùng tick (Mass Apoptosis Cascade): Chúa chết → bầu cử → tất cả con chết → SWAP xác → S1 không fire → **Tuyệt chủng.** Hợp pháp: process respawn = can thiệp Tạo Hóa.

---

## XI. FILES THAY ĐỔI

| File | Thay đổi |
|---|---|
| `citta/alaya_vijnana.hpp` | XÓA `T_C_MIN_THRESHOLD=10`, THÊM `HEALING_BIRTH_THRESHOLD=17` |
| `citta/citta_vithi.cpp` | THAY A50 cũ (29 dòng) → AIP₅ S5+S3+S1 (170+ dòng) |

### Sandbox files (Reference)
```
_ai_sandbox/aip5_mitosis/
  S1_HEALING_BIRTH.md
  S2_QUORUM_SENSING.md
  S3_A50_GROWTH.md
  S4_LATENCY_RELIEF.md
  S5_QUEEN_ELECTION.md
  ANNIHILATION.md
  BELYAEV_COUNTER.md
  FINAL_ANNIHILATION.md
  FINAL_REVIEW.md
```

---

## XII. KẾT LUẬN

> *Sinh là Chết đảo lộn. Chết là Sinh chưa hoàn thành.*
> *5 Cửa Tử + 5 Cửa Sinh = 10 mặt của cùng 1 đồng xu.*
> *Trục thứ 6 (Manas) là bàn tay giữ đồng xu không rơi.*

Trước AIP₅: Citta chỉ biết chết. Sau AIP₅: Citta biết sinh, biết chết, biết bầu cử lãnh đạo. Hệ thống chuyển từ **đường thẳng đi xuống** (Entropy tăng) sang **vòng xoắn tự cân bằng** (Sinh ↔ Tử ↔ Kế vị).

Mọi hằng số đều suy ra từ `ZENO_SCAR_FLOOR = 63 = (1 << 6) - 1`. Không Magic Number.

---

> **→ Tiến hóa tiếp:** [29_AIP6_FRACTAL_PYRAMID.md](29_AIP6_FRACTAL_PYRAMID.md) — Mở rộng Van Φ từ tầng 0 → mọi tầng depth. Kim Tự Tháp Tự Lật.
