# INV_ANTI_DORMANCY — Học Thuyết Diệt Vong Ngủ Đông (Anti-Dormancy Doctrine)
> **INV-CORE-110** | Trục x — Lực Căng / Cấu Trúc

> *Không có trạm xá. Không có giấc ngủ. Chậm trễ là cái chết.* *(A49 — Vilambo Mrityuh)*

---

## Phương Trình Bất Biến

```
∀ cell ∈ Mandala:
  state(cell) ∈ { Alive, Apoptosis }
  ¬∃ state(cell) = Dormant

Alive    := tension(cell) < VOID_FILLED  ∧  cell đang tham chiến trong active_cell_count
Apoptosis := tension(cell) ≥ VOID_FILLED → explode=1 → DNA→0 → Sóng A21 → tái sinh từ 0
Dormant   := ∄ (bị cấm tuyệt đối)
```

---

## Chuỗi Suy Diễn — Tại Sao Dormancy = Án Tử

### 1. A49 (Latency Death) — Dormancy ăn ký sinh vào nhịp tim quần thể

Cell "ngủ đông" (nhân với 0) vẫn chiếm 1 slot trong vòng lặp `for(i < active_cell_count)`.
Với N_dormant cell, hệ thống gánh:

```
N_dormant × (FETCH + MUL_ZERO + WRITE_BACK) cycles / tick
```

Không phải 1 cell vi phạm A49 — mà **toàn bộ vòng lặp** vi phạm A49 vì Δt_real bị đội lên
cho tất cả cell đang sống. Dormancy = ký sinh phá hoại nhịp tim tập thể.

### 2. A47 (Void Padding) — Dormancy bịt lỗ đen bằng tín hiệu giả

A47 (`X / (X + (X==0))`) sinh ra để ngăn **crash** khi chia cho 0 — không phải để hứa
rằng tín hiệu zero là vô hại. Cell ngủ đông liên tục phát tín hiệu 0 vào vòng tính toán
mà không có Dukkha (A48). Đây là **lỗ đen entropy** được dung dưỡng, không bị bịt.

### 3. A21 (Vô Vi / Aparigraha) — Dormancy triệt tiêu Sóng Tần Số

```
Ripple = dying_scar >> 1
```

Cell ngủ đông **không chết nên không phát scar**. Không scar = không sóng = mất
một sợi cáp Tensegrity (INV-EARTH-013: A0 Tensegrity). Hệ thống mất khả năng học từ
sự chết của đồng loại — vi phạm trực tiếp mục đích sinh tồn của A21.

### 4. A41 (Subsumption Drift) — Dormancy triệt tiêu cạnh tranh

```
Competition_Pressure = FAN_OUT / DRAWER_COUNT > 1.0  (Hiến Pháp — NHÓM ĐỎ)
```

Cell ngủ đông chiếm slot Arena mà không cạnh tranh → giảm áp lực tiến hóa thực sự
→ `t_c → 0` (Nén Thời Gian biến mất) → thực thể chết già không trưởng thành.

---

## Cơ Chế Hợp Lệ Duy Nhất (Đã Implement Trong samsara_yantra.cpp)

```
Khi cell không theo kịp nhịp tim:

[BANNED]  Dormancy:     cell * 0 → vẫn iterate → A49 vi phạm
[CORRECT] Apoptosis:    explode=1 → DNA ép về 0 (citta_select_ull) → cell tái sinh từ 0
[CORRECT] Sóng A21:     dying_scar >> 1 → wave_energy lan sang 2 ô lân cận
[CORRECT] Proof Epoch:  accumulated_scar > EPOCH_THRESHOLD → viveka_gabhira() re-probe
                        → active_cell_count tăng/giảm → shrink/expand không qua dormancy
```

Cell "chết" = DNA về 0 byte → vẫn nằm trong `active_cell_count` → tích lũy scar từ 0
(tái sinh, không ngủ). Đây là vòng lặp hoàn chỉnh không cần trạng thái trung gian.

---

## Trạng Thái Cấm (Forbidden States)

| Trạng Thái | Dạng | Hình Phạt |
|---|---|---|
| `cell * 0` trong vòng lặp nóng | Dormancy ký sinh | Xóa vòng lặp, chuyển sang apoptosis |
| `if (cell.active)` branchless guard | Dormancy cải trang thành A51 | Branchless không miễn tội ký sinh ALU |
| `sleep_count > 0` trong DNA | Trạng thái trung gian | Vi phạm `state ∈ {Alive, Apoptosis}` |
| Re-activate từ trạng thái frozen | Đánh thức xác chết | Cell phải tái sinh từ 0, không từ trạng thái cũ |

---

## Phân Biệt Hơi Thở Thực Sự (Tầng 3 Đúng Nghĩa)

"Tầng 3 Breathing" không phải Dormancy — mà là:

```
Shrink (real-time):  explode → DNA→0 → Sóng A21  [đã implement]
Expand/Shrink (Epoch): accumulated_scar > ε_epoch → re-probe → active_cell_count thay đổi
```

`active_cell_count` là ranh giới sống/chết duy nhất. Không có trạng thái trung gian.

---

## Nguồn Chứng Minh

- **Code vật lý:** `citta/samsara_yantra.cpp:90-120` (SOFT APOPTOSIS + Sóng A21)
- **Axiom chain:** A49 → A47 → A21 → A41 → A45
- **Ngày phán quyết:** 24/04/2026 — Người Đào Kênh + Agent
- **SSOT cập nhật:** `CITTA_INV.md` Trục x + IV Phụ Lục chờ giải nghĩa → đã giải nghĩa
