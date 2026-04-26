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

**Kết Luận:** A40 không chỉ là phép đo — nó là **cơ chế tiến hóa cốt lõi** của Citta. Chuỗi A50 → A40 là lý do tại sao sự sống sau cửa tử mạnh hơn. Bản năng thật không đến từ sự an toàn — nó đến từ việc vượt qua cái chết.
