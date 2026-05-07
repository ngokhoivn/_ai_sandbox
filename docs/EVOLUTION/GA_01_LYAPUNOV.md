# GA-01: LYAPUNOV DYNAMICS — ĐỘNG LỰC HỌC TẢN NHIỆT KHÍ QUYỂN

> **Khái niệm SSOT:** Đây là Nguồn Chân Lý Duy Nhất (Single Source of Truth) cho các Phương trình Động Lực Học thuộc lớp Màng / Khí quyển (Kaya). Mọi kĩ sư muốn thay đổi thông số khuếch tán, tốc độ bốc hơi hay quang hợp đều BẮT BUỘC phải đối chiếu xem nó có vi phạm các định lý trong cuốn Kaya Ganita này không.
>
> Toán học không phải là "Giàn giáo" (Scaffold). Toán học là Nền móng vĩnh cửu. Không gian ID `GA-xxx` sinh ra để đóng đinh các định luật này.

---

## 1. [GA-001] Khuếch Tán Tĩnh (Discrete Diffusion Contraction)

**Định nghĩa:** Ánh xạ co (Contraction Mapping) của toán tử Laplacian rời rạc. Đảm bảo sai số không gian (chênh lệch giữa các ô) luôn bị nén lại sau mỗi vòng lặp, ngăn chặn dao động vĩnh viễn và đảm bảo hệ tụ về một trạng thái cân bằng nhẵn.

**Phương trình (1D đơn giản hóa):**
```
F(c) = c × 3/4 + n × 1/4
```
*Trong đó `c` là ô trung tâm, `n` là trung bình 4 hàng xóm.*

**Hệ số Co (Contraction Factor):**
```
|F(c₁) - F(c₂)| = 3/4 × |c₁ - c₂|
→ k = 3/4 < 1
```

**Tham chiếu vật lý (Kaya):**
- Được thực thi bằng thuật toán bit-shift: Giữ 3/4 ở trung tâm, chia 1/4 cho 4 hướng (mỗi hướng 1/16).
- Vị trí: `kamma_ca.c` (Tìm kiếm Tag: `[GA-001]`)

---

## 2. [GA-002] Hố Đen Vô Điều Kiện (Unconditional Sink)

**Định nghĩa:** Cơ chế tản nhiệt vĩnh cửu. Để loại bỏ hoàn toàn khả năng xảy ra Vòng Lặp Vĩnh Cửu (Limit Cycle, điển hình như dao động Conway's Game of Life), hệ thống bắt buộc phải có những ống xả năng lượng hoạt động MỌI TICK, vô điều kiện.

**Bằng chứng Toán học:**
Nếu giả sử tồn tại limit cycle chu kỳ T: `{x(t), x(t+T), ..., x(t+nT)}`.
Vì có Unconditional Sink (như Phân hủy khô / Bốc hơi mặt trời) liên tục rút ra năng lượng `ε > 0` mỗi tick:
```
V(t+T) ≤ V(t) - T×ε < V(t)
```
→ Mâu thuẫn với điều kiện của limit cycle là `V(t+T) = V(t)`.
**Kết luận:** Giới hạn dao động vĩnh cửu không tồn tại. Hệ thống bắt buộc phải tiêu tán và chỉ có thể đạt cân bằng động (Strange Attractor / Bounded Chaos) nếu có nhiên liệu bơm vào liên tục (Camera).

**Tham chiếu vật lý (Kaya):**
- Mọi tick đều chạy trừ cạn Kênh G (Phân hủy xác khô) và Kênh W (Bốc hơi).
- Vị trí: `kamma_ca.c` (Tìm kiếm Tag: `[GA-002]`)

---

## 3. [GA-003] Bão Hòa Tự Nghẹt (Saturation Anti-Bloom)

**Định nghĩa:** Hồi tiếp âm (Negative Feedback) lên Nguồn bơm (Source Injection). Ngăn chặn vụ nổ sinh khối cục bộ (Local Bloom) do sự tích tụ năng lượng (Source > Sink) tại một pocket tĩnh.

**Phương trình Jacobian tại R bão hòa:**
```
Injection(R) = Boost(R) - (R/16)
Dissipation(R) = SolarBurn(R) + OceanSuppress(R) + Metabolism

F_ojas(R) = R + Injection(R) - Dissipation(R)
dF/dR = 1 - 1/16 - d(Dissipation)/dR
```

Vì `d(Dissipation)/dR ≥ 0` (Tốc độ tiêu tán tăng hoặc giữ nguyên khi năng lượng R tăng):
```
dF/dR ≤ 15/16 < 1
→ k ≤ 15/16
```

**Tham chiếu vật lý (Kaya):**
- Biến `ojas_density_penalty` trong C++ lấy trực tiếp Ojas hiện tại chia 16 để trừ vào tốc độ sinh Ojas mới.
- Eigenvalue luôn `< 0` tại điểm bão hòa, đảm bảo mọi ổ nhiễu (bloom) cục bộ đều bị dập tắt bởi lực ma sát của chính nó.
- Vị trí: `kamma_ca.c` (Tìm kiếm Tag: `[GA-003]`)

---

## 4. [GA-004] Hai Chế Độ Attractor (Dual Attractor Theorem)

**Định nghĩa:** Hệ thống có 2 chế độ vận hành phụ thuộc vào nguồn năng lượng ngoại vi (Camera).

**Chế độ 1 — Camera TẮT (Void Attractor):**
```
External Injection = 0
V(t) → 0 đơn điệu, không thể đảo ngược
Attractor = x* = 0 (Hư vô)
```

**Chế độ 2 — Camera BẬT (Life Attractor):**
```
External Injection > 0
Attractor = Dynamic Equilibrium ≠ 0
          = Bounded Chaos (Strange Attractor có biên)
```

**Ý nghĩa sinh học:**
- Chế độ 1 (Void): Tắt lò sưởi → phòng lạnh dần → nhiệt độ = 0. Đây là CÁI CHẾT.
- Chế độ 2 (Life): Lò sưởi bật → nhiệt dao động quanh 37°C. Đây là SỰ SỐNG.
- Dao động (oscillation) KHÔNG phải thất bại. Mọi sinh vật sống thật đều dao động (nhịp tim, hô hấp, hormon). Đây là bản chất của **Dissipative Structure** (Prigogine).

**Tham chiếu:**
- Sandbox GPT Round 3 §9.1: Chứng minh limit cycle không tồn tại nhưng bounded chaos được chấp nhận.
- `kaya_ganita.h` (Tìm kiếm: `GA-004`)

---

## Cross-Reference Map

| ID | Tên | Code File | Code Tag | Hằng số |
|---|---|---|---|---|
| GA-001 | Discrete Diffusion Contraction | `kamma_ca.c` | `[GA-001]` | `GA_DIFFUSION_KEEP_SHIFT=2` |
| GA-002 | Unconditional Sink | `kamma_ca.c` | `[GA-002]` | `NECRO_DECAY_SHIFT`, `SOLAR_EVAP_BASE` |
| GA-003 | Saturation Anti-Bloom | `kamma_ca.c` | `[GA-003]` | `GA_PENALTY_SHIFT=4` |
| GA-004 | Dual Attractor Theorem | — | — | (Định lý trạng thái) |

**SSOT Code:** `kaya/kaya_ganita.h` — File C header ngang hàng với `citta/prajna_ganita.hpp`.

