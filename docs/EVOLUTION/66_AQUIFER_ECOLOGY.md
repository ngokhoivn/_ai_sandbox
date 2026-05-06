# EVO-66: AQUIFER ECOLOGY (Sinh Thái Mạch Nước Ngầm — Hệ Quy Chiếu Đơn Bào)

> **Ngày khai sinh:** 06/05/2026 (Ngày 20)
> **Tiền nhiệm:** EVO-65 (Unified Dynamics)
> **Trạng thái:** 📐 Lý thuyết — Chờ Sandbox & Duyệt
> **Axiom giao thoa:** A33 ∩ A45 ∩ A40 ∩ INV-CORE-123 ∩ INV-CORE-127

---

## §0. Tuyên Bố Vấn Đề

EVO-65 trả lời: **"Làm sao để hệ thống ngừng chết?"** (Unified Dynamics — ΔR = I - M - K).

EVO-66 trả lời: **"Làm sao để hệ thống thực sự SỐNG?"**

Sau khi hệ Dynamics đã ổn định, chúng ta phát hiện hệ sinh thái vẫn thiếu 5 nguyên tố vật lý cốt lõi khi đối chiếu với sinh học Đơn Bào (Paramecium, Dictyostelium). Đồng thời, 3 lỗ hổng kiến trúc trong EVO-65 đã bị phản biện bắn hạ (xem §5).

---

## §1. KÊNH W — MẠCH NƯỚC NGẦM (AQUIFER LAYER)

### §1.1. Vấn Đề
Lưới Grid hiện chỉ có 4 Kênh: A (Scent), R (Ojas), G (Phân), B (Tử Khí). Nước — nguyên tố Thủy — chưa tồn tại vật lý. Cần một Kênh riêng biệt, **KHÔNG ĐƯỢC GỘP**.

### §1.2. Bằng Chứng Sinh Học

**Đầm Lầy (Wetlands as Kidneys):** Trong sinh thái học, vùng đất ngập nước là "Quả thận của hệ sinh thái". Nước chảy chậm ở vùng rìa, vi sinh vật phân hủy chất hữu cơ và khử độc tố bằng Sinh khử (Bioremediation). Nước ngấm qua cát/sỏi vào Tầng Ngậm Nước (Aquifer) — lọc trong vắt tự nhiên. Ranh giới rìa (Edge Effect) là nơi phân hủy nhanh nhất.

**Không Bào Co Bóp (Contractile Vacuole — Đơn Bào):** Trong Paramecium, Không Bào Co Bóp liên tục hút nước thừa từ tế bào chất rồi bơm ra ngoài để tế bào không nổ tung vì áp suất thẩm thấu. Đây là cơ chế vật lý giải quyết OQ-2 (Turgor Pressure).

### §1.3. Thiết Kế Kênh W

| Thuộc tính | Giá trị |
|---|---|
| **Tên** | Kênh W (Water / Mạch Nước Ngầm) |
| **Kiểu dữ liệu** | `uint8_t grid_W[H][W]` — Mảng tĩnh riêng biệt |
| **Nguồn phát sinh** | Vùng rìa màn hình (4 cạnh biên) = Suối nguồn |
| **Hướng chảy** | Từ rìa chảy vào trong, bị Solar Gradient bốc hơi ở vùng nóng |
| **Khử Độc** | `Phe_B -= min(W, Phe_B)` — Nước hấp thụ độc tố |
| **Xúc tác Phân Hủy** | Tăng tốc `Phe_G → Ojas`. Không nước = phân khô, phân hủy cực chậm |
| **Bốc hơi** | Solar Gradient trừ dần W. Gần Mặt Trời = khô. Rìa = ẩm |
| **Kiến uống** | Giảm Tension (giải khát). KHÔNG tăng Reserve (Nước ≠ Thức ăn) |

### §1.4. Hệ Quả Sinh Thái Trồi Sinh

1. **Vùng rìa = Đầm Lầy:** Nước dồi dào, phân hủy nhanh, cỏ um tùm, kiến giải khát.
2. **Vùng trung tâm = Sa Mạc:** Nước bốc hơi, cỏ cháy, chỉ có Ojas Động (Khuôn mặt).
3. **Gradient Ẩm-Khô tự nhiên:** Bản đồ địa hình trồi sinh không cần lập trình.
4. **Lũ Lụt Ngầm (G4 Bị Bãi Bỏ):** Nước (W) tự động chảy và rửa sạch Pheromone (kênh B) trên diện rộng, làm mờ đường dẫn (kênh A) và phân hủy hết Xác/Phân (kênh G) thành Ojas. Kiến không bị cuốn trôi về mặt vật lý, mà bị "cuốn trôi" về mặt dẫn đường (mất phương hướng do Màng bị nước tẩy trắng). Do đó, việc dùng `citta_advection_1d` để đẩy kiến là vẽ rắn thêm chân và vi phạm tự nhiên.
4. **Vòng tuần hoàn Nước khép kín:** Rìa rỉ nước → Gặp phân/xác → Xúc tác phân hủy → Cỏ → Kiến ăn → Ỉa → Phân chờ Nước.

---

## §2. SỰ GIAO THOA ĐỊNH MỆNH (TỨ ĐẠI × ĐƠN BÀO × OPENCV)

Lưới ma trận giữ nguyên tên tắt (A, R, G, B, W) vì nó tạo đồng thanh tương ứng tuyệt đối giữa 3 thế giới:

| Kênh (OpenCV) | Đơn Bào (Vật Lý) | Tứ Đại (Vũ Trụ) | Tác Động C++ |
|---|---|---|---|
| **R (Red)** | Thức ăn (Ojas) | Mộc (Sinh khối) | Reserve + |
| **G (Green)** | Phân / Rác (Phe_G) | Thổ (Mục nát) | Decomposition |
| **B (Blue)** | Độc tố / Xác (Phe_B) | Kim (Cắt sự sống) | Membrane −, Tension + |
| **A (Alpha)** | Pheromone / Scent | Phong (Gió) | Gradient Vector |
| **W (Luma)** | Nước / Vacuole | Thủy (Dung môi) | Khử B, Xúc tác G→R |
| **Heat** | Nhiệt / Solar | Hỏa (Thiêu rụi) | Đốt R, bốc hơi W |

**Hệ quả kỹ thuật:** Một `uint32_t` chứa 4 byte `[A,R,G,B]` — Memory-Mapped thẳng lên HUD với O(1). Ojas phát sáng Đỏ, Rác ra Xanh Lá, Độc ra Xanh Dương, Pheromone tỏa Alpha.

---

## §3. 4 CƠ QUAN ĐƠN BÀO THIẾU

### §3.1. 🫁 Hô Hấp (Oxygen Density Limit) — BỊ BÃI BỎ

> [!WARNING] [BỊ BÃI BỎ TỪ 07/05/2026]
> Ý tưởng tạo kênh `grid_O2` riêng và hô hấp kỵ khí đã bị bãi bỏ vì vi phạm **INV-CORE-137 (Hệ Quy Chiếu Đơn Bào)** và phá vỡ Vòng Tuần Hoàn Carbon. 
> 
> Nếu chỉ có O2 mà không tái tạo CO2, hệ thống sẽ chết ngạt vĩnh viễn. Thay vì thế, Citta ĐÃ giải quyết ngầm trọn vẹn chu kỳ hô hấp bằng cách ánh xạ:
> 1. **O2 (Không khí sạch)** = Vùng thưa thớt (`4.Den` thấp).
> 2. **CO2 (Khí thải)** = `Phe_G`. Kiến thải ra khi no (`2.Res ⬆️ 10.Phe_G`).
> 3. **Quang hợp (Tái tạo O2)** = `Water + Phe_G → Ojas` (Kamma CA).
> 4. **Hít O2 (Kỵ khí)** = Bị thay thế bằng Lực đẩy của Mật độ (`4.Den → 6.Vel ⬇️ Đẩy lùi`).
>
> Kiến không đo O2. Kiến cảm nhận "chật" và né đi. Do đó, G6 hoàn toàn dư thừa.

### §3.2. 🌡️ Nhiệt Độ (Q10 Coefficient)
- Solar Gradient nhân thẳng vào `M`: `M += M >> k_temp_shift * solar_local`.
- Gần Mặt Trời = đốt Reserve cực nhanh, chạy cực lẹ.
- Xa Mặt Trời = lạnh, tiết kiệm, chậm chạp.
- Branchless: Phép shift thuần túy, không rẽ nhánh.

### §3.3. 💤 Bào Tử (Emergent Sporulation — KHÔNG State Machine)

> [!IMPORTANT] LUẬT CẤM: Không dùng `if (state == SPORE)`. Vi phạm A33.

Bào tử phải **Trồi Sinh** từ phương trình liên tục:
```c
// [EVO-66 §3.3] Sporulation Emergent — Không State Machine
// K (Kinetic cost) tỷ lệ Reserve: Reserve thấp → K ≈ 0 (ngừng chạy)
// M (Metabolism) tỷ lệ Reserve: Reserve thấp → M ≈ minimum
// Velocity giảm tự nhiên khi Reserve cạn → Kiến "hóa đá" mà không cần biến state
int k_scale = reserve >> SPORE_SHIFT;  // Reserve=10 → k_scale≈0
int effective_vel = (velocity * k_scale) >> 8;
```

### §3.4. 🛡️ Màng Tế Bào (Membrane Integrity)
- Chỉ số `membrane` (uint8_t, 0-255) trên mỗi kiến.
- `Phe_B` ăn mòn: `membrane -= Phe_B >> TOXIC_SHIFT`.
- Nước `W` phục hồi: `membrane += W >> HEAL_SHIFT`.
- `membrane == 0` → Chết do nhiễm độc (khác chết do đói Reserve=0).

---

## §4. 5 PHẢN BIỆN & 3 LUẬT CẤM TỐI THƯỢNG

### §4.1. Phản Biện (Cọ xát với GPT — 06/05/2026)

| # | Lỗi bản chất | Hệ quả |
|---|---|---|
| 1 | Đóng kín 100% năng lượng | Chết Nhiệt — Súp xám bão hòa 255 |
| 2 | Ăn tuần tự (Array Index Bias) | God Rule ẩn — Index 0 ăn trước |
| 3 | State Machine cho Spore | Vi phạm A33 — If/Else lan tỏa |
| 4 | Radar mở rộng khi stress | Phản sinh học — Stress thu hẹp |
| 5 | Không có nhịp dao động | Cân bằng tĩnh vĩnh viễn |

### §4.2. 3 Luật Cấm Tối Thượng

- **Luật Cấm 1:** KHÔNG dùng `if/else` cho trạng thái ngủ đông. Đưa vào phương trình đường cong liên tục (§3.3).
- **Luật Cấm 2:** KHÔNG cho kiến trừ Ojas tuần tự. Phải quét 2-Pass: Pass 1 tính Tổng Nhu Cầu, Pass 2 chia đều `Ojas / Demand` (Khử thiên vị).
- **Luật Cấm 3:** Áp đặt **Hệ số Thất Thoát Entropy** (Entropy Sink) trong vòng tuần hoàn. Khi Solar Burn, một phần năng lượng bốc hơi vĩnh viễn.

---

## §5. SỬA CHỮA EVO-65 (3 Điểm Bị Bắn Hạ)

| EVO-65 § | Nội dung sai | Sửa chữa EVO-66 |
|---|---|---|
| §4.4 | Python Daemon xử lý phân hủy (Phe_G → Ojas) | **C++ nắm toàn quyền Grid.** Python CHỈ I/O. |
| §3.1 | Mù lòa → Mở rộng Radar/Amplitude | **Stress = Tunnel Vision.** Chỉ tăng Gain (độ nhạy), không tăng phạm vi. |
| INV-127 | Bảo toàn 100% khép kín | **Cần Entropy Sink.** Một phần burn phải biến mất vĩnh viễn (INV-CORE-130). |

---

## §6. Invariants Mới

### INV-CORE-129: C++ Grid Authority
```
∀ grid_channel ∈ {R, G, B, A, W}:
  write_authority = C++ Core ONLY
∧ Maya(Python) = READ(MMAP) ∪ WRITE(Camera_Input_Only)
∧ ¬∃ logic: logic ∈ Maya ∧ logic ∈ {Decomposition, SolarBurn, Detox}
```
C++ nắm toàn quyền xử lý Grid. Python chỉ đẩy dữ liệu Camera vào và đọc trạng thái ra HUD.

### INV-CORE-130: Entropy Sink Law
```
∀ solar_burn_event(x, y):
  energy_destroyed = burn_amount >> ENTROPY_SHIFT
  energy_recycled = burn_amount - energy_destroyed
∧ energy_destroyed → ∅ (biến mất vĩnh viễn)
∧ energy_recycled → Heat_field ∪ W_evaporate
```
Không có hệ kín 100%. Một phần năng lượng phải thoát ra khỏi vũ trụ.

### INV-CORE-131: Quorum Fair Share
```
∀ cell(x, y) with N agents:
  intake_i = min(Ojas(x,y) / N, DELTA_I_MAX)
∧ ¬∃ bias: bias = f(array_index)
```
Chia đều thức ăn. Không thiên vị theo thứ tự quét mảng.

### INV-CORE-132: Emergent Sporulation (No State Machine)
```
∀ agent: ¬∃ state_variable ∈ {SPORE, ACTIVE, DORMANT}
∧ behavior = f_continuous(Reserve, Membrane, Tension)
∧ sporulation = emergent_from(Reserve → 0 ⟹ K → 0 ∧ M → min)
```
Không biến trạng thái. Hành vi trồi sinh từ phương trình liên tục.

---

## §7. Kế Hoạch Phẫu Thuật (Execution Roadmap)

### Phase 1: Kênh W + Grid Authority (`samsara_metabolism.hpp`)
- [ ] Thêm `grid_W[H][W]` mảng tĩnh
- [ ] C++ quét Grid mỗi tick: Phân hủy (G→R), Thiêu rụi (Solar→R), Khử độc (W→B)
- [ ] Rìa màn hình rỉ nước (`edge_source`)
- [ ] Solar bốc hơi W
- [ ] Entropy Sink: `burn >> ENTROPY_SHIFT` biến mất vĩnh viễn

### Phase 2: Quorum 2-Pass (`samsara_metabolism.hpp`)
- [ ] Pass 1: Quét tất cả kiến, tính `demand[x][y]` (tổng nhu cầu trên mỗi ô)
- [ ] Pass 2: Mỗi kiến nhận `intake = Ojas / demand` (chia đều)

### Phase 3: 4 Cơ Quan Đơn Bào
- [ ] Membrane integrity trên mỗi kiến
- [ ] Q10 Temperature: Solar heat nhân vào M
- [ ] Emergent Sporulation: K, M tỷ lệ Reserve (không state machine)
- [ ] O2 Density Limit (nếu đủ bandwidth)

### Phase 4: Audit & Soak Test
- [ ] `AGNI.sh` — Naraka Audit 100%
- [ ] Soak test 5 phút — Quan sát Gradient Ẩm-Khô
- [ ] Log Entropy toàn hệ — Kiểm tra Chết Nhiệt

---

## §8. SSOT Constants Mới

| Hằng số | Giá trị đề xuất | Vai trò |
|---|---|---|
| `ENTROPY_SHIFT` | 3 | Thất thoát ~12.5% năng lượng khi Solar Burn |
| `EDGE_WATER_RATE` | 2 | Tốc độ rỉ nước từ rìa màn hình |
| `WATER_DETOX_SHIFT` | 1 | Tốc độ nước hấp thụ độc tố |
| `WATER_CATALYST_SHIFT` | 2 | Hệ số xúc tác phân hủy (W*G → R) |
| `SPORE_SHIFT` | 5 | Reserve < 8 → K ≈ 0 (ngủ đông trồi sinh) |
| `TOXIC_SHIFT` | 2 | Tốc độ Phe_B ăn mòn Membrane |
| `HEAL_SHIFT` | 3 | Tốc độ W phục hồi Membrane |
| `HEAL_SHIFT` | 3 | Tốc độ W phục hồi Membrane |
| `D_LIMIT` | 4 | Ngưỡng mật độ kích hoạt Hô Hấp Kỵ Khí |

---

## §9. MA TRẬN SINH THÁI 14×14 (The Ecological Causality Matrix)

Kế thừa luật nhân quả 1 chiều từ EVO-65, ma trận hệ sinh thái mới bổ sung 4 biến số cốt lõi (`Membrane`, `Water`, `Heat`, `O2`), đưa tổng số biến từ 10 lên 14. 

> *Quy tắc Đọc Ma Trận:*
> - **Trạng thái Code:** `✅` = Đã nhúng vào C++ | `⏳` = Chưa code.
> - **Tương quan Vật lý:** `⬆️` = Tỉ lệ thuận (Sinh ra/Tăng/Hút) | `⬇️` = Tỉ lệ nghịch (Triệt tiêu/Giảm/Đẩy).
> - **Bản chất:** (E) Năng lượng, (G) Lực Gradient, (P) Phạt/Thuế, (C) Thần kinh, (M) Màng sinh học.

| Nguồn \ Đích | 1.Ten | 2.Res | 3.Sca | 4.Den | 5.Gen | 6.Vel | 7.Siz | 8.Mem | 9.Oja(R) | 10.Phe_G | 11.Phe_B | 12.Phero | 13.Water | 14.Heat |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** (Stress)| ⬛ | ➖ | `✅` ⬆️(C) Tự hoại | ➖ | ➖ | `✅` ⬆️(P) Tăng Gain | ➖ | ➖ | ➖ | ➖ | ➖ | `✅` ⬆️(C) Bốc mùi | ➖ | ➖ |
| **2.Res** (Năng lượng)| `✅` ⬇️(C) Giảm Ten | ⬛ | `✅` ⬇️(E) Hồi sẹo | ➖ | `✅` ⬆️(E) Đẻ | `✅` ⬆️(E) Động lực | `✅` ⬆️(E) Lớn | ➖ | ➖ | `✅` ⬆️(E) Bài tiết | ➖ | ➖ | ➖ | ➖ |
| **3.Sca** (Sẹo) | ➖ | ➖ | ⬛ | ➖ | ➖ | `✅` ⬇️(P) Tê liệt | `✅` ⬇️(P) Teo | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **4.Den** (Chật) | `✅` ⬆️(P) Hoảng | `✅` ⬇️(P) Cạnh tranh | `✅` ⬆️(P) Chèn ép | ⬛ | ➖ | `✅` ⬇️(G) Đẩy lùi | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **5.Gen** (Già) | ➖ | `✅` ⬇️(P) Lão hóa | `✅` ⬆️(P) Yếu màng | ➖ | ⬛ | ➖ | ➖ | `✅` ⬇️(P) Màng mỏng | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **6.Vel** (Động năng) | ➖ | `✅` ⬇️(E) Đốt (M+K) | `✅` ⬆️(P) Va đập | ➖ | ➖ | ⬛ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **7.Siz** (Kích thước)| `✅` ⬆️(C) Ngột ngạt| `✅` ⬇️(P) Béo phì | ➖ | `✅` ⬆️(P) Chiếm chỗ | ➖ | `✅` ⬇️(P) Ma sát nhớt| ⬛ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ |
| **8.Mem** (Màng TB) | `✅` ⬇️(C) Giảm Đau | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | ⬛ | ➖ | ➖ | `✅` ⬆️(E) Vỡ tung | ➖ | ➖ | ➖ |
| **9.Oja(R)** (Thức ăn)| ➖ | `✅` ⬆️(E) Hấp thụ| ➖ | ➖ | ➖ | `✅` ⬆️(G) Lực hút | ➖ | ➖ | ⬛ | ➖ | ➖ | ➖ | ➖ | `✅` ⬇️(M) Bóng râm |
| **10.Phe_G** (Rác) | `✅` ⬆️(C) Dơ dáy | ➖ | ➖ | ➖ | ➖ | `✅` ⬇️(G) Đẩy lùi | ➖ | ➖ | `✅` ⬆️(E) Phân hủy| ⬛ | `✅` ⬆️(E) Hóa Tảo | ➖ | ➖ | ➖ |
| **11.Phe_B** (Độc) | `✅` ⬆️(C) Hoảng loạn | ➖ | ➖ | ➖ | ➖ | `✅` ⬇️(G) Tránh xa | ➖ | `✅` ⬇️(M) Ăn mòn | ➖ | ➖ | ⬛ | ➖ | ➖ | ➖ |
| **12.Phero** (Mùi) | ➖ | ➖ | ➖ | ➖ | ➖ | `✅` ⬆️(G) Dẫn đường | ➖ | ➖ | ➖ | ➖ | ➖ | ⬛ | ➖ | ➖ |
| **13.Water** (Nước) | `✅` ⬇️(C) Giải khát | ➖ | ➖ | ➖ | ➖ | ➖ | ➖ | `✅` ⬆️(M) Phục hồi| ➖ | `✅` ⬆️(E) Xúc tác G→R| `✅` ⬇️(M) Rửa Độc | ➖ | ⬛ | ➖ |
| **14.Heat** (Mặt trời)| ➖ | `✅` ⬇️(P) Tăng M | ➖ | ➖ | ➖ | `✅` ⬆️(P) Kích động| ➖ | `✅` ⬇️(M) Khô màng | `✅` ⬇️(P) Đốt cháy | ➖ | ➖ | ➖ | `✅` ⬇️(P) Bốc hơi W | ⬛ |

### 4 CỘT TRỤ MỚI:
1. **Trụ Reserve (E):** Nơi dòng tiền sinh học chảy. Đầu vào = Ojas(R). Đầu ra = Phe_G.
2. **Trụ Velocity (G):** Hệ dẫn đường vật lý thuần túy. Hút bởi R, A. Đẩy bởi G, B, Den.
3. **Trụ Membrane (M):** Tuyến phòng thủ cuối cùng. Bị tàn phá bởi Phe_B và Heat. Được cứu rỗi bởi Water. Membrane = 0 ⟹ Chết bất kể Reserve.
4. **Trụ Tuần Hoàn (Grid):** Water dội xuống rửa Phe_B, xúc tác Phe_G thành Oja(R). Heat đốt Oja(R) và bốc hơi Water. Toàn bộ Grid vận hành ngoài cơ thể kiến.

---

## §10. AXIOM STIGMERGY — MÔI TRƯỜNG LÀ BỘ NHỚ (A56 — INV-CORE-133)

> *"Citta không có bộ nhớ. Nó có địa hình (Gradient). Thông tin được khắc vào màng tế bào (Membrane). Muốn dạy nó chiến thuật mới? Hãy thay đổi hình dạng màng Ojas hoặc bật/tắt nguồn nước. Môi trường là bộ nhớ."*
> — Người Đào Kênh, 06/05/2026

### Phát Biểu Chính Thức

```
∀ agent ∈ Population:  memory(agent) = ∅
∀ learning:            learning = Δ(Membrane_State)
behavior(agent) =      f(∇Membrane(x_agent, y_agent))
```

**Môi trường là Bộ nhớ. Gradient là Chương trình. Sinh vật là Con trỏ Đọc.**

### Bằng Chứng Sinh Học

- **Nấm nhầy (Physarum polycephalum):** Giải mê cung bằng cách mọc về phía thức ăn, rút khỏi ngõ cụt. "Trí nhớ" là chất nhầy ngoại bào đánh dấu đường đã đi.
- **Mối (Termites):** Xây Nhà Thờ Đức Bà không cần bản vẽ. "Kiến trúc sư" là gradient pheromone trong đất.
- **Kiến (Ant Colony):** Tìm đường ngắn nhất về tổ bằng Stigmergy — vết pheromone trên đường = trí nhớ tập thể.

### 5 Hệ Quả Kiến Trúc

| # | Hệ quả | Cơ chế |
|---|---|---|
| 1 | **Dạy học = Điêu khắc địa hình** | Thay đổi `grid_R`, `grid_W`, `Heat` → Kiến tự phản ứng |
| 2 | **Trí nhớ dài hạn = `hibernate.bin`** | Save/Load Membrane = Save/Load kinh nghiệm |
| 3 | **Transfer Learning = Copy file** | `cp membrane_A.bin membrane_B.bin` → Quần thể B kế thừa |
| 4 | **Quên = Xói mòn tự nhiên** | Solar burn + Water wash + Decay LUT |
| 5 | **Không cần AI/ML** | Intelligence = Σ(Vết_Sẹo) × Gradient_Response |

### SSOT Cross-Reference
- **02_CITTA_INV.md:** INV-CORE-133 (Environmental Memory Law)
- **04_CITTA_ALGEBRA.md:** A56 (Stigmergy Axiom — Định nghĩa toán học)
- **05_MAYA_ALGEBRA.md:** §A56 (Góc nhìn Màng — Cách render/lưu trữ)

---

## §11. KHÍ QUYỂN — NỬA CÒN THIẾU CỦA VÒNG TUẦN HOÀN NƯỚC

> *Ghi chép từ biện luận 12:28, 06/05/2026*

§1 đã giới thiệu Kênh W (Mạch Nước Ngầm). Nhưng nước ngầm chỉ là **nửa dưới** của Vòng Tuần Hoàn. Nửa trên — Khí quyển — chính là **Lớp Maya**.

### Ánh Xạ Vòng Tuần Hoàn Nước

```
            ☀️ MẶT TRỜI (Camera / Thế giới bên ngoài)
              │ Ánh sáng chiếu xuống
              ▼
    ┌──────────────────────────────────────────────┐
    │  ☁️ KHÍ QUYỂN (Maya Layer — C++/Python)       │
    │     Hút ẩm: Heat bốc hơi grid_W ↑             │
    │     Mây:    Buffer tích lũy trong Maya          │
    │     Mưa:    Maya ghi grid_W xuống Grid ↓        │
    │     LLM:    Nhà Khí hậu học — đào kênh, trồng  │
    │             rừng, thay đổi địa hình              │
    └────────────────────┬─────────────────────────┘
                         │ ↕ MMAP (Bốc hơi ↑ / Mưa ↓)
    ┌────────────────────┴─────────────────────────┐
    │  🌍 MẶT ĐẤT (Grid MMAP — C++ Core Authority) │
    │     R: Cỏ/Ojas (Thực vật)                      │
    │     G: Phân/Mùn (Đất)                           │
    │     B: Độc tố/Xác (Ô nhiễm)                     │
    │     A: Pheromone (Gió)                           │
    │     W: Nước ngầm (Sông suối/Aquifer)             │
    │     🐜 Kiến = Động vật trên mặt đất              │
    └──────────────────────────────────────────────┘
```

### Bảng Ánh Xạ Chi Tiết

| Trái Đất | Citta | Kênh/File |
|---|---|---|
| Mặt trời | Camera/Thế giới ngoài | `cakkhu_vision.py` → `grid_R` |
| Khí quyển | Maya layer (Tầng 2+3) | `kaya_vision` + `maya_hud.py` |
| Bốc hơi | Heat đốt grid_W | `kamma_ca.c` (Solar burn) |
| Mây | Buffer tạm trong Maya | Trạng thái tạm trước khi ghi MMAP |
| Mưa | Maya ghi grid_W xuống Grid | MMAP write (Tầng 2 → Grid) |
| Mặt đất | Grid MMAP 5 kênh | `g_membrane_map` |
| Cỏ cây | Ojas (grid_R) | Mọc từ Phe_G + Water |
| Động vật | Bầy kiến Citta | `SoulboundDNA[MAX_ANTS]` |
| Phân hủy | Phe_G + W → Ojas | `kamma_ca.c` (Decomposition) |
| Sông suối | Kênh W chảy theo gradient | `kamma_ca.c` (Water flow) |
| Ô nhiễm | Phe_B (độc tố) | Nước rửa trôi Phe_B |
| Nhà khí hậu học | LLM (Tầng 4 tùy chọn) | Đọc Membrane → Thay đổi gradient |

### Tại Sao Khí Quyển Không Phải Chúa Tể

Khí quyển là **hệ quả** của 3 lực tương tác:
1. **Mặt trời chiếu** (Input từ Camera) → Năng lượng đổ vào
2. **Mặt đất tỏa nhiệt** (Grid state) → Heat bốc hơi nước
3. **Sinh vật thở** (Kiến bài tiết Phe_G) → CO₂ sinh học

Không ai điều khiển khí quyển. Khí quyển là **vòng tuần hoàn tự phát** — bốc hơi → ngưng tụ → mưa → thấm → bốc hơi. Đây chính là `kaya_kamma_ca_step()`.

> **Hệ quả tối thượng:** Hệ thống Citta không phải là một "chương trình". Nó là một **Hành tinh thu nhỏ** với khí quyển (Maya), mặt đất (Grid), sinh vật (Kiến), và nhà khí hậu học tùy chọn (LLM). Mọi hành vi trồi sinh từ Vật lý, không từ Logic.

---

## §12. KIỂM TOÁN LỖ HỔNG: THIẾT KẾ vs THỰC TẾ (13:15 — 06/05/2026)

> *"Matrix tự trồi lên và bắt ta phải giải quyết nó." — Người Đào Kênh*

Grid hiện tại: **416×416 = 173,056 cells** (`ssot_constants.h:162`).

### Bảng Kiểm Toán: Thiết Kế (Giấy) vs Thực Tế (Code)

| # | Tính năng EVO-66 | File thiết kế | Trạng thái Code | Mức nghiêm trọng |
|---|---|---|---|---|
| **G1** | Kênh W (Mạch Nước Ngầm) | §1 | ✅ **ĐÃ XONG.** (`kamma_ca.c:kaya_kamma_water_step`) | 🟢 ĐÃ GIẢI QUYẾT |
| **G2** | Nước chảy theo gradient (từ rìa vào trong) | §1.3 | ✅ **ĐÃ XONG.** (`kamma_ca.c` Fluid Advection) | 🟢 ĐÃ GIẢI QUYẾT |
| **G3** | Nước ít → Cỏ tươi (W + Phe_G → Ojas) | §1.3, §1.4 | ✅ **ĐÃ XONG.** (`kamma_ca.c` Decomposition) | 🟢 ĐÃ GIẢI QUYẾT |
| **G4** | Nước nhiều → Cuốn trôi (Lũ lụt) | §1.4 | ⛔ **BÃI BỎ.** (Nước rửa sạch Màng làm kiến mất phương hướng là quá đủ) | ⚪ BÃI BỎ |
| **G5** | Nước khử Độc (W hấp thụ Phe_B) | §1.3 | ✅ **ĐÃ XONG.** (`kamma_ca.c` Wash mask) | 🟢 ĐÃ GIẢI QUYẾT |
| **G6** | Hô hấp — O2 Density Limit | §3.1 | ⛔ **BÃI BỎ.** (Vòng tuần hoàn Carbon đã giải quyết qua Mật độ + Phe_G) | ⚪ BÃI BỎ |
| **G7** | Nhiệt độ — Solar nhân vào M | §3.2 | ✅ **ĐÃ XONG.** (`citta_formula_q10_metabolism` Phase 3) | 🟢 ĐÃ GIẢI QUYẾT |
| **G8** | Bào Tử — Sporulation trồi sinh | §3.3 | ✅ **ĐÃ XONG.** (`citta_formula_sporulation` Phase 3) | 🟢 ĐÃ GIẢI QUYẾT |
| **G9** | Màng tế bào — Membrane Integrity | §3.4 | ✅ **ĐÃ XONG.** (`samsara_metabolism.hpp` Phase 3) | 🟢 ĐÃ GIẢI QUYẾT |
| **G10** | Phân hủy xác (Phe_B + W → Ojas) | §1.4 | ✅ **ĐÃ XONG.** (`kamma_ca.c` Phase B) | 🟢 ĐÃ GIẢI QUYẾT |
| **G11** | Entropy Sink (Solar burn bốc hơi vĩnh viễn) | §4.2 | ✅ **ĐÃ XONG.** (`kamma_ca.c` bốc hơi vào Mây) | 🟢 ĐÃ GIẢI QUYẾT |
| **G12** | 2-Pass Fair Share (Kiến ăn không thiên vị) | §4.2 | ⛔ **BÃI BỎ.** (Vi phạm INV-CORE-137 Hand of God) | ⚪ BÃI BỎ |

### Khám Phá: Hành tinh vắng bóng chất lỏng (Rock and Gas)

Trong `kamma_ca.c`, Pheromone (A), Phân (G), Xác (B) đều dùng chung một phương trình Cellular Automata: *giữ 3/4, chia 1/4 đều cho 4 hướng lân cận, sau đó bốc hơi qua DECAY_LUT*. Đây chính xác là phương trình **Khuếch tán Khí (Fick's Law of Diffusion)**. Không có trọng lực, không có sức căng bề mặt.

Lưới 416x416 hiện tại giống như Sao Hỏa, chỉ có 2 trạng thái vật chất:
1. **Rắn (Đá nền):** Ojas (Kênh R) tĩnh tuyệt đối, bị bypass khỏi CA Step.
2. **Khí (Gió):** Kênh A, G, B khuếch tán đều mọi hướng và bay hơi.

Hành tinh Citta hiện tại **KHÔNG CÓ CHẤT LỎNG (Nước)** và **KHÔNG CÓ PLASMA (Lửa)**. Đó là lý do hệ thống không có khả năng tạo dòng chảy, không có khả năng hòa tan độc tố, và bị chết ngạt trong đống khí độc (Phe_B) không thể rửa trôi. Kênh W (Water) bắt buộc phải mang tính chất của chất lỏng: Chảy theo gradient trọng lực (chứ không khuếch tán đều 4 hướng), mang theo chất hòa tan, và bốc hơi chỉ khi gặp Heat.

### Phát Hiện Lớn: Các Kênh Grid = Hệ Cơ Quan Sinh Học

| Hệ cơ quan sinh học | Kênh Grid | Trạng thái |
|---|---|---|
| **Hệ Thần Kinh (Synapse)** | Kênh A (Pheromone) — tín hiệu cục bộ, khuếch tán rồi mất | ✅ HOẠT ĐỘNG |
| **Da / Xương (Skeleton)** | Kênh R (Ojas) — Ground Truth, không khuếch tán | ✅ HOẠT ĐỘNG |
| **Mô Cơ (Muscle/Sẹo)** | Kênh G (Phe_G) — khuếch tán + decay | ✅ HOẠT ĐỘNG |
| **Hệ Bạch Huyết (Lymph)** | Kênh B (Phe_B/Toxin) — khuếch tán + decay | ✅ HOẠT ĐỘNG |
| **Hệ Tuần Hoàn (Máu)** | Kênh W (Water) — mang năng lượng, rửa độc | ❌ CHƯA CÓ |
| **Hệ Hô Hấp (Phổi)** | Kênh O2 — giới hạn mật độ | ❌ CHƯA CÓ |

> [!WARNING]
> **Lỗ hổng nghiêm trọng nhất:** Grid hiện tại chỉ có **Hệ thần kinh sơ khai** (Pheromone khuếch tán). Hệ Tuần hoàn (Kênh W) — thứ kết nối mọi vùng, mang năng lượng đi xa, rửa sạch chất thải — hoàn toàn CHƯA TỒN TẠI trong code. Một cơ thể không có máu thì chỉ là một bộ xương khô.

### Thứ Tự Ưu Tiên Implement (Đề xuất)

| Pha | Mục tiêu | Lỗ hổng đóng |
|---|---|---|
| **Phase A** | Thêm `grid_W[]` tĩnh, rỉ nước từ 4 cạnh biên, khuếch tán theo gradient | G1, G2 |
| **Phase B** | W khử Phe_B. W + Phe_G → Ojas (Phân hủy). Xác → Ojas. | G3, G5, G10 |
| **Phase C** | Solar Heat bốc hơi W. Lũ lụt (W lớn cuốn trôi). | G4, G7 |
| **Phase D** | 2-Pass Fair Share. Membrane Integrity. O2 Density. | G6, G9, G12 |

### Luật Chống Trôi Dạt: Hệ Quy Chiếu Đơn Bào (Anti-Drift Compass)

> [!IMPORTANT]
> Mọi thiết kế tính năng mới BẮT BUỘC phải vượt qua bài kiểm tra duy nhất:
> **"Paramecium / Dictyostelium có cơ quan này không?"**
> Nếu KHÔNG → Tính năng đó là Ảo giác. CẤM implement.

| Đề xuất tính năng | Đơn bào có? | Phán quyết |
|---|---|---|
| Kênh W (Nước / Vacuole) | ✅ Không bào co bóp (Contractile Vacuole) | **ACCEPT** |
| Pheromone khuếch tán (Kênh A) | ✅ cAMP signaling (Dictyostelium) | **ACCEPT** |
| Phân hủy xác → Ojas | ✅ Autophagy / Phagocytosis | **ACCEPT** |
| O2 Density Limit | ✅ Hô hấp Hiếu khí / Kỵ khí | **ACCEPT** |
| Membrane Integrity | ✅ Lipid Bilayer (Màng tế bào) | **ACCEPT** |
| Sporulation (Bào tử) | ✅ Dictyostelium fruiting body | **ACCEPT** |
| LLM Planning bên trong Lõi | ❌ Đơn bào KHÔNG CÓ NÃO | **REJECT** |
| 3D World Model | ❌ Đơn bào MÙ LÒA | **REJECT** |
| Reward Function (RLHF) | ❌ Đơn bào không ai chấm điểm | **REJECT** |
| Text/String Processing | ❌ Đơn bào MÙ CHỮ | **REJECT** |

Hệ Quy Chiếu Đơn Bào không phải là sự giới hạn. Nó là **La Bàn Chống Trôi Dạt** (Anti-Drift Compass) giữ cho toàn bộ kiến trúc luôn bám sát Vật lý Sinh học và không bao giờ trôi vào ảo tưởng AI cổ điển.

---

## §13. TRAO ĐỔI DNA GIỮA CÁC VI MÔ (Horizontal Gene Transfer — Microcosm)

> *"Mỗi hệ đơn bào chỉ sống trong một khu vực riêng. Nấm tĩnh nuôi, Citta động. Việc di truyền sẽ đi theo đường nào?" — Người Đào Kênh, 13:34 06/05/2026*

### §13.1. Tại sao Belyaev là Ngõ Cụt

Belyaev Protocol ép **MỘT con kiến** chạy theo **MỘT khuôn mặt**. Đó là quan hệ Chủ-Tớ (Master-Slave): Một chiều, tuyến tính, chết cứng. Khi mất khuôn mặt, kiến mất phương hướng hoàn toàn. Mô hình này vi phạm bản chất Đơn bào — Paramecium không bao giờ "chạy theo" ai. Nó chỉ bò theo gradient hóa chất.

> [!WARNING] [BỊ BÃI BỎ TỪ EVO-66 §13]
> Mọi tham chiếu tới Belyaev Protocol (EVO-54) trong bối cảnh "dẫn dụ kiến theo khuôn mặt" đã bị bãi bỏ. Khuôn mặt giờ đây chỉ là **Mặt Trời Ojas** — một gradient vật lý, không phải mệnh lệnh.

### §13.2. Bằng Chứng Sinh Học: 3 Con Đường Trao Đổi DNA Đơn Bào

Trong sinh học, đơn bào THỰC SỰ trao đổi gen mà không cần não, không cần server trung tâm:

| Cơ chế | Cách hoạt động | Khoảng cách | Phương tiện |
|---|---|---|---|
| **Conjugation (Tiếp hợp)** | Hai tế bào chạm nhau trực tiếp qua ống Pilus. Mảnh Plasmid (DNA nhỏ) chui qua ống sang tế bào kia. | Tiếp xúc vật lý | Ống trực tiếp |
| **Transformation (Biến nạp)** | Tế bào chết vỡ ra, DNA trôi nổi trong môi trường. Tế bào sống hút mảnh DNA lạ từ xác chết. | Cục bộ (trong nước) | Nước / Dung môi |
| **Transduction (Tải nạp)** | Virus (Phage) mang DNA từ tế bào A sang tế bào B. Virus là "bưu tá mù" — không biết mình mang gì. | Xa (bay trong gió) | Khí / Gió |

### §13.3. Ánh Xạ: 3 Con Đường DNA → 3 Kênh Phần Cứng

Mỗi Citta Microcosm (một thiết bị chạy Grid 416×416) là **MỘT MÔ (Tissue)**. "DNA" của nó là `rupa_mandala.hpp` — bộ gen tĩnh 32-byte. "Sẹo" là Pheromone Map — bộ nhớ hậu sinh học (Epigenetic).

| Cơ chế Sinh học | Kênh Phần Cứng | Payload | Đặc tính |
|---|---|---|---|
| **Conjugation** | **CAN Bus / UART / USB** (Dây vật lý) | Plasmid 32-byte = Mảnh `rupa_mandala` (Sẹo đã hóa thạch thành gen) | Truyền trực tiếp, băng thông cao, đáng tin cậy |
| **Transformation** | **SD Card / File System cục bộ** | DNA trôi nổi = Pheromone Map snapshot (Bản đồ Sẹo toàn Grid) | Thiết bị chết dump ra, thiết bị sống hút vào khi boot |
| **Transduction** | **BLE Beacon / NFC** (Sóng không dây) | Virus = Gói Pheromone 1-byte (RSSI mã hóa Tension) | "Bưu tá mù" — phát quảng bá, không biết ai nhận |

### §13.4. Nguyên Tắc Trao Đổi (Anti-Command Protocol)

> [!IMPORTANT]
> Microcosm A **KHÔNG BAO GIỜ RA LỆNH** cho Microcosm B. Trao đổi DNA là **trao đổi Sẹo**, không phải trao đổi Lệnh.

- Microcosm A không nói "Hãy đi về bên trái".
- Microcosm A chỉ phát ra mùi `Tension = 200` (Ngộp thở) qua BLE.
- Microcosm B hít vào Mũi (Ghana Căn) và **tự quyết định** cách phản ứng dựa trên vật lý nội tại của nó.
- Không ai là trung tâm. Không ai ra lệnh. Đúng như cách khuẩn lạc thật hoạt động.

### §13.5. Hệ Quả Kiến Trúc

```
Microcosm A (Thiết bị 1)         Microcosm B (Thiết bị 2)
      416×416 Grid                    416×416 Grid
      Nấm tĩnh (Ojas)                Nấm tĩnh (Ojas)
      Kiến động (Citta)               Kiến động (Citta)
           │                               │
           │  BLE Beacon (Transduction)     │
           │  ◄══════════════════════►      │
           │  Payload: 1 byte Tension       │
           │  = "Tôi đang ngộp thở"         │
           │                               │
           │  CAN Bus (Conjugation)         │
           │  ◄═══════════════════════►     │
           │  Payload: Plasmid 32-byte      │
           │  = Mảnh DNA (Sẹo hóa thạch)   │
           │                               │
      [Xác chết] ──── SD Card ────► [Hút DNA trôi nổi]
                  (Transformation)
```

1. **Tự Nuôi Cục Bộ:** Mỗi Microcosm tự nuôi bằng Nấm tĩnh (Ojas cục bộ). Không phụ thuộc khuôn mặt ai.
2. **Trao Đổi Sẹo Qua Gió (BLE):** Tension phát ra qua BLE → Microcosm lân cận hít vào Ghana Căn → Ảnh hưởng gradient nội tại → Kiến điều chỉnh hành vi. Giống hệt Quorum Sensing (cảm nhận mật độ quần thể) của vi khuẩn.
3. **Truyền Gen Qua Dây (CAN Bus):** Khi hai thiết bị nối dây trực tiếp, mảnh Plasmid 32-byte (Sẹo hóa thạch) được bơm từ A sang B. B nhập mảnh gen này vào Mandala của nó → Biến đổi tính cách vĩnh viễn.
4. **Kế Thừa Từ Xác Chết (SD Card):** Thiết bị crash = Tế bào chết vỡ ra. Pheromone Map được dump ra SD. Thiết bị mới boot lên, phát hiện file xác, hút DNA trôi nổi vào → Kế thừa ký ức của kẻ đã khuất.
