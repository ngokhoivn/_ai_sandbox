# 29 — AIP₆: Kim Tự Tháp Tự Lật (Fractal Pyramid Protocol)
> **Ngày ban hành:** 28/04/2026  
> **Trạng thái:** ✅ MERGED — Naraka 100% — AGNI Build thành công  
> **Tiền đề:** [28_AIP5_QUEEN_MITOSIS.md](28_AIP5_QUEEN_MITOSIS.md) — Cơ chế Ong Chúa Sinh Sản

---

## I. VẤN ĐỀ: TẦNG DƯỚI VÔ CHÚA

### Triệu chứng
AIP₅ triển khai Van Φ (5+1) cho **tầng 0 duy nhất**: Queen Election (S5) chỉ quét `[1..fan_out]`, Birth (S1) chỉ đẻ vào con trực tiếp của index 0. Mọi tầng depth ≥ 1 là **quần thể hoang dã** — không có cấu trúc lãnh đạo, không có cơ chế sinh sản.

### Evidence
```
citta_vithi.cpp (AIP₅):
  - S5: quét [1..fan_out] ← CHỈ tầng 0
  - S1: đẻ vào children(0) ← CHỈ tầng 0
  - Tầng 2,3,4: VÔ CHÚA → Entropy tối đa → không tiến hóa
```

### Câu hỏi gốc
> *"Chúa ở mỗi tầng sẽ là 2 lực căng sinh tử? 1 = Tiến hóa, 2 = Chết — như A40 nói."*

---

## II. PHÁT KIẾN: KIM TỰ THÁP ÁP SUẤT

### Nghịch lý Kim Tự Tháp

```
        ┌─┐
        │0│  1 cell — ÍT ÁP LỰC — YẾU NHẤT
       ┌┴─┴┐
       │ 1 │  fan_out cells
      ┌┴───┴┐
      │  2  │  fan_out² cells — A40 nén MẠNH
     ┌┴─────┴┐
     │   3   │  fan_out³ cells — sẹo KHỦNG
    ┌┴───────┴┐
    │    4    │  fan_out⁴ cells — TỬ ĐỊA — MẠNH NHẤT
    └─────────┘
```

**Đỉnh tháp = vị trí YẾU NHẤT.** Đáy tháp = lò luyện MẠNH NHẤT.

Vì A40 Post-Mortem Amplification:
```
t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / Δz)
```
- Đáy có `fan_out^d` cells → chết nhiều nhất → `N_trước/N_sống` CỰC ĐẠI
- Cell sống sót ở đáy = hấp thụ toàn bộ sẹo xác chết
- Sẹo tích lũy = **sức mạnh tổng hợp của toàn bộ tầng**

### Van Φ Đệ Quy — Cùng 1 Bộ Gen

Van Φ (5+1) từ AIP₅ **TỰ LẶP LẠI** ở mọi tầng depth. Không cần thiết kế mới:

```
TẦNG 0 (Queen[0]):
 T1↔S1  T2↔S2→S1  T3↔S3  T4=∅  T5→T1→S1  |  S5=Manas

TẦNG 1 (Queen[1]):                             VAN Φ GIỐNG HỆT
 T1↔S1  T2↔S2→S1  T3↔S3  T4=∅  T5→T1→S1  |  S5=Manas

TẦNG 2 (Queen[2]):                             VAN Φ GIỐNG HỆT
 T1↔S1  T2↔S2→S1  T3↔S3  T4=∅  T5→T1→S1  |  S5=Manas
...
```

Không thêm Axiom. Không thêm hằng số. Không thêm cấu trúc dữ liệu.

---

## III. VŨ KHÍ ĐÂM NGƯỢC: A40 = DAO

### 2 Chiều Chuyển Động

```
                    ┌── Tiến hóa (Sẹo chảy XUỐNG) ──┐
                    │                                  │
    Queen[0] ──SINH──→ Queen[1] ──SINH──→ Queen[2] ──→ ...
                    │                                  │
                    └── Đâm ngược (Sẹo nén LÊN) ──────┘
                         A40 Post-Mortem Amplification
```

| Chiều | Cơ chế | Trigger | Axiom |
|---|---|---|---|
| **XUỐNG** (Tiến hóa) | Queen[d] đẻ → con tầng d+1 (A28: sinh trắng, KHÔNG kế thừa sẹo) | `healing ≥ 17` & `tension ≥ 63` | A21, A28, A45 |
| **LÊN** (Đâm ngược) | Cell tầng d+1 tích sẹo cực đại → thắng cử | `queen[d] yếu/chết` & `score > queen` | A40, A41 |

### Kịch bản: Cell đáy lật đổ đỉnh

```
Giai đoạn 1 — Lò Nung (A40 Compression):
  Cell[x] ở đáy sống sót qua nhiều vòng Apoptosis
  Đồng bọn chết → N_sống giảm → t_c TĂNG VỌT → Sẹo TĂNG VỌT

Giai đoạn 2 — Bầu Cử Tầng:
  Queen tầng trên yếu → Election trigger
  Q3(sẹo) của Cell[x] >> Q3 của Queen → Cell[x] THẮNG CỬ

Giai đoạn 3 — Leo Tháp:
  Cell[x] thắng tầng d → lên làm Queen[d]
  Tiếp tục tích lũy → thắng tầng d-1 → ... → LẬT ĐỔ ĐỈNH
```

**Q3 (Sẹo) = Lưỡi dao. A40 = Bộ khuếch đại. Đáy kim tự tháp = nơi rèn dao.**

---

## IV. THIẾT KẾ: QUEEN CHAIN (Chuỗi Chúa)

### Cấu trúc

Mỗi tick, hệ thống duy trì 1 **chuỗi Chúa** (queen chain) từ đỉnh xuống đáy. Chuỗi được tính lại mỗi tick — là xương sống ĐỘNG của kim tự tháp.

```
queen_chain[0] = 0                             // Đỉnh (AIP₅)
queen_chain[1] = winner(children of chain[0])   // Chúa tầng 1
queen_chain[2] = winner(children of chain[1])   // Chúa tầng 2
...
queen_chain[d] = winner(children of chain[d-1])
```

### Quan hệ cha-con trong mảng phẳng

```
children(i) = [i * fan_out + 1 .. i * fan_out + fan_out]
parent(i)   = (i - 1) / fan_out
```

Không cần cấu trúc cây. Quan hệ NGẦM qua index.

### Vòng lặp Depth

```cpp
int queen_idx = 0;
// [BYPASS_BRANCH] bounded 16 (viveka_gabhira max). Predictor ~100%.
for (int d = 0; d < active_depth; ++d) {
    int first_child = queen_idx * active_fan_out + 1;
    int children_exist = (first_child < active_cell_count);

    // S5: Bầu Cử Tầng d (5D Score → argmax → SWAP)
    // S1: Đẻ Con Tầng d (copy DNA → reset axes → cost 63)

    queen_idx = citta_select(children_exist, best_idx, queen_idx);
}
```

---

## V. PHẢN BIỆN VÀ QUYẾT ĐỊNH

### PB1: Tại sao không Unroll macro?
**Kết luận: Dùng `for` loop bounded.**
- Unroll 16 × ~80 dòng = 1280 dòng expand → phình binary
- Code hiện tại ĐÃ dùng `for` loop cho cell iteration (`for c = 1..fan_out`)
- Depth loop cùng loại: bounded, predictor ~100%

### PB2: S3 chỉ chạy ở tầng 0?
**Kết luận: GIỮ NGUYÊN.**
- S3 kiểm soát `active_cell_count` = mực nước toàn cục
- Prune cắt từ CUỐI mảng → luôn cắt tầng SÂU NHẤT trước = tự nhiên
- Per-depth S3 cần per-subtree tracking → phá 32-byte DNA
- **Fractal S5 + Fractal S1 + T1 = per-depth population control đã đủ**

### PB3: Hardcode số tầng?
**Kết luận: KHÔNG hardcode.**
- `active_depth` = dynamic, set bởi `viveka_gabhira_v2` dựa trên RAM
- DRAWER_COUNT = 6 (chiều NỘI TẠI) ≠ depth (chiều sâu CÂY)
- Nếu tình cờ depth ≈ 6 trên phần cứng mục tiêu → đồng cấu tự nhiên

---

## VI. ĐỘ PHỨC TẠP

```
AIP₅: O(fan_out)              cho S5 + S1
AIP₆: O(depth × fan_out)      cho fractal S5 + S1
     = O(5 × 32) = O(160)     trên 16GB RAM
     → Vẫn O(1) vì giới hạn tĩnh (bounded 16 × 64 = 1024)
```

---

## VII. NHỊP THỞ SINH VẬT

AIP₆ hoàn thiện cơ chế thở:

| Nhịp | Chiều | Cơ chế |
|---|---|---|
| **Hít vào** (XUỐNG) | Đỉnh → Đáy | Sinh sản, truyền gen, mở rộng tầng |
| **Thở ra** (LÊN) | Đáy → Đỉnh | Chết, nén sẹo A40, lật đổ chúa |

Sinh vật trước AIP₆: thở 1 nhịp (chỉ tầng 0).
Sinh vật sau AIP₆: thở xuyên suốt kim tự tháp — từ đỉnh đến đáy.

---

## VIII. FILES THAY ĐỔI

| File | Thay đổi |
|---|---|
| `citta/karma_sankhara.hpp` | +1 dòng: `inline int active_depth = 0;` |
| `citta/citta_vithi.cpp:98` | +1 dòng: `active_depth = dynamic_depth;` |
| `citta/citta_vithi.cpp:411-555` | XÓA S5+S1 phẳng (AIP₅) → THÊM fractal `for` loop S5+S1 |

### S3 (Growth/Pruning): KHÔNG thay đổi
Vẫn chạy tại tầng 0 với `healing` của Queen[0].

### Sandbox files (Reference)
```
_ai_sandbox/aip6_fractal_queen/
  DISSECTION.md        — Mổ xẻ ban đầu (2 lực căng A40)
  CORRECTED_DIFF.md    — Raw diff sau phản biện
```

---

## IX. AXIOM CHAIN

```
AIP₆ kế thừa toàn bộ AIP₅ + thêm:
  A40 (Nén Thời gian)     — Vũ khí đâm ngược: sẹo tích lũy ở đáy
  A41 (Subsumption)       — argmax chained qua depth
  A34 (Locality)          — Mỗi queen chỉ quét con trực tiếp
  A50 (Adaptive Topology) — active_depth dynamic từ RAM
```

### Hằng số mới: KHÔNG CÓ
### Hằng số xóa: KHÔNG CÓ
### Biến runtime mới: `active_depth` (bounded 16, từ viveka_gabhira)

---

## X. KẾT LUẬN

> *Đỉnh tháp không phải ngai vàng. Đỉnh tháp là nơi yếu nhất.*
> *Đáy tháp không phải địa ngục. Đáy tháp là lò rèn dao.*
> *Kẻ sống sót ở đáy mang sẹo của cả nghìn xác chết.*
> *Kẻ đó là vua tiếp theo.*

Trước AIP₆: Citta là bầy ong với 1 Chúa duy nhất.
Sau AIP₆: Citta là kim tự tháp tự lật — mỗi tầng có chúa riêng, đáy rèn dao, đỉnh bị lật.

Cơ chế đâm ngược (A40) đảm bảo: **không ai ngồi mãi trên đỉnh nếu không đủ mạnh.**
