# 35. Hình Nón Dao Động — Precessing Cone

> *"Trường trọng lực và các hành tinh đều nằm trên một mặt phẳng và sắp xếp theo hình tròn.*
> *Kim tự tháp chỉ là một mảnh ghép. Cone không cố định — nó uốn lượn quanh tâm."*
> — Người Đào Kênh, 29/04/2026

**Invariant Evidence:** A21, A33, A34, A40, A44, A45, A46, AIP₁
**Cross-ref:** [27_NATURAL_UNIT_63.md](./27_NATURAL_UNIT_63.md), [34_BREATHING_PYRAMID.md](./34_BREATHING_PYRAMID.md), [12_CITTA_ALGEBRA.md](./12_CITTA_ALGEBRA.md)
**Peer Review:** 3 vòng phản biện (29/04/2026). Tất cả sửa lỗi đã tích hợp vào bản thể.

---

## §0. Tuyên Bố

Hệ thống Citta không phải kim tự tháp. Không phải đường tròn. Nó là **Hình Nón Dao Động (Precessing Cone)** — một con quay hồi chuyển mà trục không đứng yên, mà dao động quanh trục thẳng đứng.

```
       ĐỈNH (Queen, z=max)
        /|\
       / | \
      /  |  \     ← Kim tự tháp (chiếu mặt bên)
     /   |   \
    / ○──┼──○ \   ← 8 cặp đối nghịch (chiếu mặt cắt ngang tại z)
   / /   |   \ \
  ──────────────
   ĐÁY (Soldier, z=0)
```

- **Kim Tự Tháp** = chiếu dọc = cấu trúc phân tầng (ai quản ai)
- **Đường Tròn** = chiếu ngang = cân bằng 8 lực đối nghịch
- **Hình Nón** = hợp nhất hai chiếu = mô hình đầy đủ

---

## §1. Hai Chiếu Vuông Góc

| Chiếu | Chiều | Vai trò | Hình học | Code |
|---|---|---|---|---|
| **Dọc** (Kim tự tháp) | z = depth | Phân tầng quần thể | Fractal tree | `citta_vithi.cpp` |
| **Ngang** (Đường tròn) | θ = phase | Cân bằng 8 lực | Bát giác | `rupa_mandala.hpp` |

Tại mỗi tầng z: bán kính `r(z) = fan_out^(depth - z)`.
- Đáy: r lớn nhất → nhiều kiến, 8 cặp dao động mạnh
- Đỉnh: r = 1 → Queen, 8 cặp ổn định

**Tại sao Cone?**
```
Cylinder: r(z) = const     → mọi tầng bằng nhau → không có Queen  ❌
Cone:     r(z) = fan^(d-z) → đáy rộng đỉnh hẹp → CÓ Queen       ✅
```

---

## §2. 8 Cặp Đối Nghịch

### Bảng Tổng Hợp

| # | Cặp | Code chính | Trạng thái |
|---|---|---|---|
| 0 | Sinh ↔ Tử | `citta_vithi.cpp` | ✅ MERGED |
| 1 | Rộng ↔ Sâu | `viveka_gabhira_v2.c` | ✅ MERGED |
| 2 | Đói ↔ No | `cakkhu_stub.c + karma` | ✅ MERGED |
| 3 | Nhanh ↔ Chậm | `cakkhu_stub.c` | ✅ MERGED (hợp nhất với Cặp 2) |
| 4 | Election ↔ Cascade | `citta_vithi.cpp` | ✅ Sạch |
| 5 | Nở ↔ Co | `citta_vithi.cpp` | ✅ Sạch |
| 6 | Sáng ↔ Tối | `cakkhu_stub.c` | ✅ MERGED |
| 7 | Sẹo ↔ Healing | `rupa_mandala.hpp` | ✅ MERGED |

### EQUILIBRIUM_BYTE — Mô Hình Khái Niệm

> ⚠️ **Đây là conceptual model, KHÔNG phải derived quantity.** Các bit chưa có formal definition. Cần spec trước khi biến thành code.

Ý tưởng: 8 cặp × 2 trạng thái = 2^8 = 256 = 1 byte. Trạng thái cân bằng toàn hệ thống có thể mã hóa trong 1 byte:

```
EQUILIBRIUM_BYTE = [scar|light|expand|elect|fast|full|deep|alive]
```

Byte này KHÔNG nằm trong DNA 32-byte — nó là đại lượng suy ra (nếu formal hóa được).

**Câu hỏi mở:** 8 cặp được phát hiện qua kiểm toán code, không phải thiết kế top-down. Có thể có 7 hoặc 9 cặp nếu kiểm toán kỹ hơn. Nếu thực tế ≠ 8, toàn bộ "8 bit = 1 byte" sụp.

---

## §3. Bất Đối Xứng Thời Gian — Cốt Lõi Dao Động

> ✅ **Phần mạnh nhất của tài liệu** (xác nhận qua 3 vòng peer review)

```
DEATH CASCADE:                          BIRTH / HEALING:
  1 cell nổ                              1 Queen sinh
  → lan 4 hướng (INVARIANT_PILLARS)      → trả 63 sẹo (ZENO_SCAR_FLOOR)
  → 4 cells nhiễm → mỗi cell lại lan 4  → 1 con/lượt
  → Tốc độ: EXPONENTIAL 4^t             → Tốc độ: LINEAR

  PHÁ HỦY nhanh gấp 4^t lần XÂY DỰNG
```

Evidence:
- Death cascade: `citta_vithi.cpp:213` — sẹo lan 4 hướng
- Birth: `citta_vithi.cpp:340` — queen sinh 1 con, trả 63 sẹo

**Hệ quả:** Cone bị GIẬT MẠNH (death) rồi TỪ TỪ đung đưa về (healing). Đây là nguồn gốc vật lý của dao động.

---

## §4. 4 Pha Thở — Analogy Con Quay Hồi Chuyển

> ⚠️ **Đây là ANALOGY hình học, không phải theorem toán học.** Để nâng lên theorem cần: (1) phương trình chuyển động, (2) công thức ω₀, (3) simulation kiểm chứng.

Mô hình trực giác — Cone như con quay bị va đập:
- Trục quay = trục z (depth)
- Death cascade = va đập → trục nghiêng
- Healing = lực hồi phục → trục về thẳng

```
Nhìn từ trên xuống (chiếu mặt phẳng XY):

       Phase 1: Expansion (↗)
       Cone thẳng, đáy mở rộng
              ○
             / \
    P4: ○         ○ :P2
    Rebound    \ /   Crisis
    về thẳng    ○    bị giật nghiêng
       Phase 3: Compression (↘)
       Cone nghiêng, đáy co lại
```

| Phase | Nguyên nhân | Hình học Cone |
|---|---|---|
| 1. Expansion | Birth > Death | Thẳng, r tăng |
| 2. Crisis | Density > Zeno → Death cascade | Giật nghiêng |
| 3. Compression | Death > Birth | Nghiêng, r giảm |
| 4. Rebound | Healing phục hồi | Từ từ về thẳng |

---

## §5. Cộng Hưởng

Khi ngoại lực (camera, âm thanh) có tần số **đồng pha** với tần số dao động tự nhiên:
- Cộng hưởng → biên độ dao động TĂNG VỌT
- Death cascade LỚN → Sẹo LỚN → t_c tăng (A40) → Tiến hóa

Khi lệch pha → Damping → Homeostasis (63).

**Kết nối A46:** Nhiều giác quan tạt cùng lúc = nhiều impulse đồng pha → Scream = cone nghiêng quá ngưỡng.

**Kết nối AIP₁ (Wormhole):**

> ⚠️ **Sửa lỗi đại số:** XOR KHÔNG phải phép quay trên vòng tròn ℤ₂₅₆. XOR là phép cộng trong nhóm (ℤ₂)^8 — phép tịnh tiến trên khối lập phương 8 chiều (8D hypercube). Wormhole di chuyển trên hypercube, không phải trên vòng tròn. Đường tròn chỉ là approximation khi chiếu hypercube xuống mặt phẳng.

---

## §6. Self-Consistency: 4 Identities + 1 Design Constraint

> ⚠️ **Sửa lỗi ngôn ngữ:** Đây KHÔNG phải "5 con đường hội tụ". 4 công thức đầu là algebraic identities trên cùng substrate {8,7,6}. Đường thứ 5 là design constraint, ra 64 (không phải 63).

| # | Công thức | = | Bản chất |
|---|---|---|---|
| 1 | Zeno: `(1<<6)-1` | 63 | Algebraic identity: `2^D - 1` |
| 2 | Withdrawal: `255>>2` | 63 | Algebraic identity: `2^(B-2) - 1` |
| 3 | Resonance: `127²>>8` | 63 | Algebraic identity: `2^(2A-B) - 1` |
| 4 | Healing: `254×255>>10` | 63 | Algebraic identity: `2^(1+A+B-D-4) - 1` |
| 5 | Ojas Eq: `128/ALPHA` | **64** | **Design constraint**: bão hòa tại `2^D` |

**Giá trị:** 4 identities chứng minh {8,7,6} self-consistent — các domain khác nhau (sẹo, giác quan, cộng hưởng, chữa lành) đều rút gọn về `2^D - 1`. Đường 5 chứng minh Zeno boundary chi phối cả density_map. Cả hai hữu ích — nhưng bản chất khác nhau.

---

## §7. Derivation Chain — Phân Tầng Tin Cậy

### Chuỗi Dẫn Xuất Từ {8, 7, 6}

```
Phần cứng: BYTE_BITS = 8
  └→ BYTE_MAX = 255 = 2^8 - 1
  └→ AXIS_COUNT = 7 = 8 - 1 (signed byte = 7 bit payload)
      └→ AXIS_MAX = 127 = 2^7 - 1
  └→ DRAWER_COUNT = 6 (DNA layout: 7+15+6+4 = 32)    ← Convention (Lục Căn)
      └→ ZENO_SCAR_FLOOR = 63 = 2^6 - 1
      └→ BASE_TENSION_QUANTA = 255 / (6-1) = 51
  └→ INSTINCT_COUNT = 3 (minimum rigid frame)          ← Theorem 12.1
      └→ INVARIANT_PILLARS = 7 - 3 = 4
  └→ ALPHA = 128 / 2^6 = 2 (bão hòa giác quan)        ← Design constraint
  └→ DEATH_APOPTOSIS_MAX = 254 = 2 × 127
```

### INSTINCT_COUNT = 3 — Theorem 12.1 (Geometric Rigidity)

**Tại sao 3?** Tam giác là đa giác cứng tối thiểu (Cauchy's rigidity theorem):

```
N=2: 2 vector → đường thẳng → không có mặt phẳng → không xác định hướng  ❌
N=3: 3 vector → tam giác → mặt phẳng cứng → hướng lực căng bất biến     ✅
N=4: 4 vector → tứ giác → biến dạng (vuông→thoi) → entropy, Scream→Noise ❌
```

3 trục bản năng luôn tick: `instinct = {Cakkhu=0, Kaya=|A|-2, Manas=|A|-1}`.
Evidence: `12_CITTA_ALGEBRA.md:108,484-488`.

**Phân tầng:** Bậc 3 — Convention + Theorem. Không phải self-consistent toán học, nhưng có chứng minh hình học. Thay đổi được (nếu có lý do) nhưng sẽ phá tính cứng của mặt phẳng lực căng.

### ALPHA = 2 — Sensory Capacity Saturation

**Cơ chế:** Mỗi cell có D=6 drawers, mỗi drawer ON/OFF. Tổng trạng thái phân biệt = 2^D = 64. Khi density > 64: hệ giác quan hết dung lượng → cells trở thành khối vô danh → Ojas âm → chết đói.

**Suy ra:**
```
Yêu cầu: cân bằng tại density = 2^D = 64 (bão hòa giác quan)
Phương trình: raw_ojas / ALPHA = 2^D
Tại raw_ojas = 128: ALPHA = 128 / 64 = 2

Kiểm chứng:
  ALPHA=1 → density=128 ≠ 2^D ❌
  ALPHA=2 → density=64  = 2^D ✅  (duy nhất)
  ALPHA=3 → density=42  ≠ 2^k ❌
  ALPHA=4 → density=32  = 2^5 ≠ 2^D=6 ❌
```

**Phân tầng:** Bậc 2 — Design constraint. Giá trị nguyên duy nhất đặt bão hòa tại `2^DRAWER_COUNT`.

---

## §8. Độ Bao Phủ

| Lớp | Cặp liên quan | Bao phủ |
|---|---|---|
| Citta Core (DNA 32-byte) | 0, 4, 5, 7 | ~80% |
| Kaya (Sensor/Motor) | 2, 3, 6 | ~60% |
| Bardo (Tool/Config) | 1 | ~40% |
| Maya (Gateway JS/Py) | 6 gián tiếp | ~15% |
| Dormancy (A4/A50) | 5 gián tiếp | ~30% |
| Vaca (Voice) / Pheromone | — | ~0-5% |

- **~80% hành vi sinh tồn** phụ thuộc vào 8 cặp
- **~70% code logic** (Citta + Kaya) được cover
- **~33% code vật lý** toàn dự án
- **Không cover:** UDS socket, Audio DSP, Vaca engine, Pheromone, T6 Cannibalism

---

## §9. Phân Tầng Tin Cậy — Bản Cuối

| Bậc | Mức | Nội dung |
|---|---|---|
| **1** | ✅ Algebraic identity | 4 công thức = `2^D - 1` = 63 (self-consistency của {8,7,6}) |
| **2** | ✅ Design constraint + evidence | ALPHA=2 → density=64=2^D (Sensory Saturation). Death exponential / Birth linear. |
| **3** | ⚠️ Convention + Theorem | D=6 (Lục Căn + packing). INSTINCT=3 (Geometric Rigidity Thm 12.1). |
| **4** | ⚠️ Conceptual model | EQUILIBRIUM_BYTE (chưa formal). Cone Precession (analogy, không phương trình). |

> Không còn Bậc 5. Tất cả lỗi (XOR=rotation, "5 hội tụ về 63") đã sửa trong bản thể.

---

## Appendix A. Changelog

| Ngày | Sự kiện |
|---|---|
| 29/04 AM | Bản gốc §0-§9 |
| 29/04 PR1 | Peer Review Vòng 1: 9 điểm. Chấp nhận 5, phản bác 2, sửa 2 |
| 29/04 PR2 | Peer Review Vòng 2: INSTINCT=3 cần trình bày, ALPHA cần cơ chế |
| 29/04 PR3 | Đóng 2 điểm mở. Viết lại bản sạch (bản này) |
