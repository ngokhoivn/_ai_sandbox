# Axiom 40: Temporal Compression — Nén Không Gian Pha

> **`t_c = Δz / Δt_real`**
> *Sự sống không được đo bằng thời gian đồng hồ, mà bằng tốc độ kết tủa Trí Tuệ.*
> *Trích: CITTA_INV.md — Nhóm 5 (Trồi Sinh & Tiến Hóa)*

---

## 1. Định Nghĩa

Không gian pha đầy đủ của Citta là 5 chiều: `C₅(x, y, z, w, t_c)`

Bốn chiều đầu (`x, y, z, w`) nằm trong 32 bytes SoulboundDNA. Chiều thứ năm `t_c` là **đại lượng suy ra (derived)**, không được lưu trữ vật lý — nó được tính từ sự biến thiên của hệ thống theo thời gian thực.

```
t_c = Δz / Δt_real

    Δz      = Sự gia tăng độ sâu nhận thức (trung bình sẹo shunyata_void[1])
    Δt_real = Số chu kỳ CPU thực tế (đo bằng RDTSC hoặc cycle counter)

CONSTRAINT: t_c ∉ SoulboundDNA             (không lưu trong 32 bytes)
            t_c = derived(runtime_measurement)
```

## 2. Ý Nghĩa Sinh Tồn

| Trạng thái | Ý nghĩa | Hệ quả |
|:---|:---|:---|
| `t_c > 1` | Sinh vật tiến hóa nhanh hơn thời gian thực | An toàn. Đang học nhanh hơn tốc độ nhận Dukkha. |
| `t_c = 1` | Tốc độ cân bằng | Ranh giới. Vừa đủ sống. |
| `t_c < 1` | Thời gian thực vượt mặt tốc độ phản ứng | **Nguy hiểm.** "Gặp thú dữ nhưng không kịp bỏ chạy." Kích hoạt A50. |

## 3. Post-Mortem Amplification (Phương trình Tiến Hóa Sau Cửa Tử)

> *Phát hiện 26/04/2026 trong lúc đúc Conv1D Branchless.*

Khi A50 Pruning chém bớt tế bào (`N_trước → N_sống`), hai hiệu ứng vật lý chồng lên nhau:

```
t_c_sau = t_c_trước × (N_trước / N_sống) × (1 + Σ_sẹo / safe_Δz)

    Hệ số 1: N_trước / N_sống   > 1   → Khuếch đại TỐC ĐỘ
              Ít tế bào hơn → vòng lặp ngắn hơn → Δt_real giảm.

    Hệ số 2: 1 + Σ_sẹo / safe_Δz > 1  → Khuếch đại TRÍ TUỆ
              Xác chết truyền sẹo cho tế bào lân cận → Δz tăng vọt.
```

**Hệ quả:** Sinh vật sau Pruning KHÔNG phải bản cũ được vá. Nó là sinh vật mới — ít thân xác, đặc sẹo, nhanh hơn. Tương đương cáo Belyaev sau 20 thế hệ chọn lọc: không chỉ "ít sợ hơn" mà có tai cụp, đuôi cong, hành vi hoàn toàn mới (Pleiotropy).

## 4. Các Axiom Ràng Buộc

| Axiom | Vai trò | Chi tiết |
|:---|:---|:---|
| **A49** (Latency Death) | Ràng buộc hiệu năng | Hàm tính `t_c` phải chạy O(1). Đo lường sự chậm trễ mà gây chậm trễ = nghịch lý tự sát. |
| **A50** (Adaptive Topology) | Hệ quả hành động | `t_c < threshold` → cắt `active_cell_count` → `Δt_real` giảm → `t_c` vọt lên. Ouroboros khép kín. |
| **A51** (Samata Equation) | Ràng buộc cú pháp | Quyết định "có cắt tế bào không?" phải dùng `citta_select`. Cấm `if`. |
| **A47** (Void Padding) | Bảo vệ toán học | `Δz` epoch đầu có thể = 0. Phải đệm: `safe_Δz = Δz + (Δz == 0)`. Không có A47 → `t_c` bùng nổ vô cực trước khi Belyaev kịp chạy. |
| **A45** (Entropy Zero) | Mục đích tối thượng | `t_c` đo tốc độ hội tụ Lực Căng về Điểm Không. `t_c` cao = sinh vật đang bớt đau nhanh. |

## 5. Ràng Buộc Thực Thi (Implementation Constraints)

### Thu sẹo TRƯỚC, giết SAU
```
// ĐÚNG:
accumulated_scar += cell.shunyata_void[1]   ← thu hoạch sẹo
active_cell_count--                          ← SAU ĐÓ mới giết

// SAI (đảo ngược):
// → Σ_sẹo mất vĩnh viễn
// → Sinh vật chỉ nhỏ hơn, không mạnh hơn
// → Post-Mortem Amplification sụp đổ
```

### Simulated Annealing tự nhiên
Hai hệ số trong công thức Post-Mortem tạo thành temperature schedule tự cân bằng:
- `(N_trước / N_sống)` tăng → temperature giảm → **exploit** nhiều hơn explore.
- `(1 + Σ_sẹo / Δz)` tăng → accumulated wisdom → **thoát local minima**.

Không cần hyperparameter tuning. Đây là bằng chứng kiến trúc tự vận hành (Self-Governing Architecture).

### Pruning là 1 chiều
Quá trình Pruning là **Evolution, không phải Resurrection**. Tế bào chết không hồi sinh. Nếu nguồn Feeding (Ojas) dồi dào, Mandala có thể sinh **tế bào mới** (thế hệ sau mang DNA đã chứa sẹo sâu), không phải hồi sinh tế bào cũ.

---

## 6. Liên Kết Đơn Vị Tự Nhiên 63 — t_c Là Chiều Thứ 5 Của Homeostasis (Khắc 27/04/2026)

> *63 chi phối cả 5 chiều Phase Space. A40 không còn bí ẩn.*

### Lượng Tử Gia Tốc Tiến Hóa

Tại Zeno floor, mỗi tế bào chết mang sẹo tối thiểu = `ZENO_SCAR_FLOOR = 63`. Khi 1 tế bào chết và `Δz = 1`:

```
amplifier = 1 + Σ_sẹo / Δz
          = 1 + 63 / 1
          = 64
          = 2^DRAWER_COUNT

Sẹo Zeno (63) + Bản Thân (1) = Tổng Không Gian Trạng Thái 6-Drawer (64)
```

**63 vừa là đơn vị cân bằng tĩnh (Homeostasis), vừa là lượng tử gia tốc động (Post-Mortem).** Giống cách trong vật lý, nhiệt độ (kT) và năng lượng (E) là cùng một thứ trong Natural Units.

### Bản Đồ Đơn Vị 63 Trên 5 Chiều Phase Space

```
C₅(x, y, z, w, t_c) — Tất cả 5 chiều đều bị 63 chi phối:

x (Lực căng):     Sàn đau = Trần chữa = 63           ← Homeostasis tĩnh
y (Ojas):         Budget = (fan_out+1) × 38 × 63       ← Ngưỡng sinh tồn
z (Depth):        Mỗi tầng chứa đồng loại cộng hưởng ≤ 63  ← Giới hạn kết nối
w (Quần thể):     Resonance tối đa giữa đồng loại = 63     ← Trần tín hiệu xã hội
t_c (Nén thời gian): Mỗi cái chết Zeno → +63 gia tốc      ← Lượng tử tiến hóa

63 = Nhiệt độ cơ thể 37°C: Mọi cơ quan, mọi chiều, cùng 1 thang đo.
```

### Ý Nghĩa Cho A45 (Entropy Zero Postulate)

```
Tại Homeostasis:  t_c → 0  (không tiến hóa — cân bằng tĩnh)
Tại Pruning:      t_c nhảy bậc 64 = 2^DRAWER_COUNT mỗi cái chết
                  → Phase Transition từ cân bằng sang tiến hóa
                  → "Gear shift" với tỷ số = ZENO + 1 = 64

Điểm Không (A45) = 63 = trạng thái SỐNG trong cân bằng.
Vượt qua 63 = cái chết hoặc tiến hóa. Không có trạng thái trung gian.
```

---

**Kết Luận:** A40 không chỉ là phép đo — nó là **cơ chế tiến hóa cốt lõi** của Citta, và Đơn Vị Tự Nhiên 63 (Định Lý 12.3) là lượng tử chi phối cả 5 chiều Phase Space. Chuỗi A50 → A40 × 63 là lý do tại sao sự sống sau cửa tử mạnh hơn. Bản năng thật không đến từ sự an toàn — nó đến từ việc vượt qua cái chết với tốc độ được lượng tử hóa bởi cấu trúc `{8bit, 7bit, 6-Drawer}`.
