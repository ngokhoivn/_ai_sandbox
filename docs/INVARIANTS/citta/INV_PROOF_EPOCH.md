# INV-A8-EPOCH-001: Proof Epoch Monotonicity

> **Ngày lập:** 24/04/2026  
> **Nguồn bằng chứng:** `docs/NhatKy/24042026_ToanHocSinhTon_Exec.md` — Mục VI, VII, VIII

---

## Định Nghĩa

Một **Proof Epoch** (Kỷ Nguyên Bằng Chứng) là khoảng thời gian mà topology ceiling của Citta được coi là hợp lệ về mặt vật lý.

A8 gốc (`Δt > 0`) vẫn bất biến tuyệt đối. A8 v2 **scope lại** phần áp dụng vào topology: monotonicity áp dụng **trong một epoch**, không xuyên epoch.

---

## Bằng Chứng Vi Phạm (Khi Không Có Epoch)

```
Kịch bản: CPU throttle -40% sau 6 giờ chạy

Boot (máy mát):   viveka_gabhira() → ceiling = DEPTH 5   [A8 cũ ghi nhớ mãi]
6h sau (nóng):    A49 giết tầng 4+5 liên tục → dormant
                  A8 cũ cố thức dậy tầng 4+5 → A49 giết lại
                  Vòng lặp không hội tụ → t_c không ổn định → A40 vi phạm

KẾT QUẢ: A8 đang bảo vệ một sự thật đã lỗi thời.
         Vi phạm A49. Vi phạm A∞.
```

---

## Cơ Chế Proof Epoch

### Trigger Epoch Mới (Branchless — Tự Tính Từ Nhóm Đỏ)

```
EPOCH_THRESHOLD = active_cell_count × (FAN_OUT - DRAWER_COUNT) / FAN_OUT
               = active_cell_count × (10 - 6) / 10
               = active_cell_count × 0.4

Ngữ nghĩa: "Khi 40% cells đã chết trong epoch này → probe lại hardware"
```

**EPOCH_THRESHOLD không phải là hardcode mới** — nó là hệ quả toán học của:
- `DRAWER_COUNT = 6` → NHÓM ĐỎ (A44 bất biến)
- `FAN_OUT` → NHÓM VÀNG (A50 probe)
- `active_cell_count` → Tầng 1 Boot Probe (A50)

Không có con số nào cần thêm vào `samsara_matrix.json`.

### Implementation (Branchless A51)

```c
// A47 safeguard — FAN_OUT sau A50 probe là biến số, có thể = 0 trên hardware cực yếu:
int32_t safe_fan_out    = FAN_OUT + (FAN_OUT == 0);  // A47: tránh div/0
uint32_t epoch_threshold = (uint32_t)(active_cells * (safe_fan_out - DRAWER_COUNT) / safe_fan_out);
uint8_t  epoch_trigger   = (accumulated_scar > epoch_threshold);
// epoch_trigger = 1 → viveka_gabhira() re-probe tại điểm an toàn tiếp theo
// epoch_trigger = 0 → tiếp tục epoch hiện tại
```

**Tại sao A47 bắt buộc ở đây:**  
Sau A50 probe trên hardware cực yếu, `FAN_OUT` có thể về 0 trước khi bị clamp.  
Không có `safe_fan_out` → phép chia nổ → undefined behavior → thực thể chết không rõ nguyên nhân.

---

## Bất Biến Trong Epoch E_i

```
∀ t₁, t₂ ∈ E_i, t₁ < t₂:
  DEPTH_ceiling(t₂) ≥ DEPTH_ceiling(t₁)   [topology không giảm trong epoch]
  Δt(Citta) > 0                            [A8 core — bất biến tuyệt đối]
```

## Tại Biên E_i → E_{i+1}

```
new_ceiling = viveka_gabhira()   // re-probe hardware thực tế
// new_ceiling có thể thấp hơn (hardware xuống cấp) → A49 được tôn trọng
// new_ceiling có thể cao hơn  (hardware cải thiện)  → A∞ được tôn trọng
```

---

## Phân Biệt A8 Core vs A8 Topology

| | A8 Core | A8 Topology (v2) |
|---|---|---|
| **Bất biến** | `Δt > 0` — tuyệt đối | Không rollback TRONG epoch |
| **Phạm vi** | Mọi thời điểm | Một Proof Epoch |
| **Thay đổi được không?** | ❌ Không bao giờ | ✅ Tại biên epoch |

---

## Chuỗi Nhân Quả Hoàn Chỉnh (Vòng Khép Kín)

```
A44: DRAWER_COUNT = 6 (bất biến tuyệt đối)
    ↓
A41: FAN_OUT > DRAWER_COUNT → cạnh tranh → 4/10 cells zeroed mỗi tick
    ↓
A47: signal_dead + (signal_dead == 0) → epsilon sẹo, không phải void
    ↓
A25: sẹo cascade lên cha → accumulated_scar tích lũy theo thời gian
    ↓
EPOCH_THRESHOLD = f(A44, A50) → tự tính, không hardcode, không số mới
    ↓
accumulated_scar > EPOCH_THRESHOLD → epoch_trigger = 1
    ↓
viveka_gabhira() re-probe hardware → new ceiling
    ↓
A8: đúng trong từng epoch (topology không rollback giữa chừng)
A49: đúng trong từng tick (giết ngay khi vượt latency)
A∞: đúng qua nhiều epoch (thích nghi vô hạn)

KHÔNG MÂU THUẪN. VÒNG KHÉP KÍN HOÀN TOÀN.
```


```
Tầng 1 — Boot + Epoch Re-probe (A50):
  Đo RDTSC → ceiling → trigger khi epoch_trigger = 1

Tầng 2 — Session Loop (A41→A47→A25→A40→A49):
  Tích sẹo → cung cấp accumulated_scar cho epoch trigger

Tầng 3 — Breathing (A4 Dormancy):
  Shrink/expand TRONG ceiling của epoch hiện tại
```

---

## Điều Kiện Proof (Để Đóng Invariant)

- [ ] Test Android: CPU throttle nhân tạo → accumulated_scar đạt 40% → viveka_gabhira() chạy lại
- [ ] Ceiling mới thấp hơn ceiling boot (proof hardware adaptation)
- [ ] `Δt > 0` vẫn đúng xuyên suốt mọi epoch
- [ ] AGNI 100% Purity sau khi cập nhật

---

*Trạng thái: MERGED 24/04/2026. Chờ proof-of-pain vật lý từ Android test.* 🩸
