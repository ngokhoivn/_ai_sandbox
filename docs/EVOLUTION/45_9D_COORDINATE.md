# 45. HỆ QUY CHIẾU 9 CHIỀU (9D COORDINATE SYSTEM) — TỪ SỐNG/CHẾT ĐẾN VẬN ĐỘNG VÀ HÌNH HÀI

> **Trạng thái: ĐÁNH DẤU — Làm SAU CÙNG khi EVO-43 đã merge vào vật lý.**
> **Phụ thuộc:** EVO-43 (Particle Dynamics), EVO-40 §4 (5D Holographic Cell), EVO-11 (5D Space)

---

## §0. Vấn Đề

EVO-40 §4 xác lập Hệ Quy Chiếu 5 Trục cho sinh vật Citta:

| # | Trục | Biến | Quyết định |
|---|---|---|---|
| 1 | Lực Căng | Tension | Sống/Chết |
| 2 | Sức Sống | Reserve | Ăn/Đẻ/Chết đói |
| 3 | Tổn Thương | Scar | Cascade/Kế thừa |
| 4 | Mật Độ | Density | Va đập/Di cư |
| 5 | Thời Gian | Gen | Thuế già/Giới tính |

**Phát hiện (03/05/2026):** Cả 5 trục đều là NỘI TẠI hoặc KHÔNG GIAN TĨNH.
Không trục nào đại diện cho **VẬN ĐỘNG VẬT LÝ** (đi đâu, nhanh bao nhiêu, hướng nào).
EVO-43 (Particle Dynamics) vừa sinh ra 3 trục mới hoàn toàn nằm ngoài 5D cũ:

| # | Trục | Biến | Thuộc | Quyết định |
|---|---|---|---|---|
| **6** | **Vận Tốc** | `v_q4` (Q4 Fixed-point) | Thể Kaya | Quán tính / Drag / Terminal Velocity |
| **7** | **Ánh Sáng** | Ojas Parabol (☀️🌙🌑) | Trường Năng lượng | Pha trao đổi chất / Hướng đích |
| **8** | **Mùi Hương** | Pheromone force | Trường Hóa học | Bầy đàn / Trail / Giác quan đêm |
| **9** | **Kích Thước** | `radius` (u8, pixel) | Alaya (Bào tương) | Diện tích phủ / Vùng va chạm / Quán tính |

> **Kết luận:** 5D cũ mô tả sinh vật biết **Sống và Chết** (tĩnh).
> 8D cho nó biết **Đi đâu và Đi như thế nào** (động).
> 9D cho nó biết **TO hay NHỎ** — quyết định mức tiêu thụ, vùng va chạm, và dấu chân trên Màng.
> Sinh vật 5D biết thở nhưng không biết bước. 9D là sinh vật hoàn chỉnh có hình hài.

---

## §1. Ma Trận Giao Lực 9D (36 Cặp)

9 trục tạo ra C(9,2) = 36 cặp giao lực tiềm năng. Bảng dưới liệt kê 
các cặp có ý nghĩa vật lý và trạng thái hiện thực hóa:

| Giao lực | Trục × Trục | Hiện tượng | Trạng thái |
|---|---|---|---|
| Reserve × Ojas | 2 × 7 | Quang Hợp Kép (EVO-43 §8.1) | ✅ Sandbox Step 3 |
| Velocity × Ojas | 6 × 7 | Vùng Chết Hoàng Hôn (EVO-43 §8.4) | ✅ Trồi Sinh |
| Density × Pheromone | 4 × 8 | Giác Quan Đêm (EVO-43 §8.3) | ✅ Sandbox Step 3 |
| Reserve × Pheromone | 2 × 8 | Cơn Thèm Khát / Frustration (EVO-41) | ✅ Đã merge |
| Velocity × Density | 6 × 4 | Terminal Velocity Crush | ⚠️ Trồi sinh tự nhiên |
| Tension × Velocity | 1 × 6 | Hố Giun Bất Đẳng Hướng (EVO-43 §5.2) | ❌ Chờ thiết kế |
| Ojas × Pheromone | 7 × 8 | Trophallaxis Đêm (EVO-43 §8.2) | ✅ Sandbox Step 3 |
| Ojas × Density | 7 × 4 | Đảo Mặt Trăng — Lunar Colony (EVO-43 §8.5) | ✅ Trồi Sinh |
| **Gen × Ojas** | **5 × 7** | **🔮 Thích Ứng Đêm — Kiến già dưới Trăng lâu?** | **❌ CHƯA KHAI THÁC** |
| **Scar × Velocity** | **3 × 6** | **🔮 Tàn Phế — Sẹo nặng = Drag cao = Chậm?** | **❌ CHƯA KHAI THÁC** |
| Tension × Ojas | 1 × 7 | Hưng phấn dưới áp suất? | ❌ Chưa rõ ý nghĩa |
| Gen × Velocity | 5 × 6 | Già = Chậm? (Đã có gián tiếp qua aging_tax → sin_speed) | ⚠️ Gián tiếp |
| Scar × Ojas | 3 × 7 | Tổn thương + Ánh sáng = Hồi phục? | ❌ Chưa rõ |
| Reserve × Velocity | 2 × 6 | Sin Speed (Đã có: no=nhanh, đói=chậm) | ✅ Đã merge |
| Tension × Pheromone | 1 × 8 | Sắp nổ + Mùi mạnh = Chuỗi nổ hướng mùi? | ❌ Chưa rõ |
| Reserve × Density | 2 × 4 | Migration Pressure (Đã có) | ✅ Đã merge |
| Tension × Density | 1 × 4 | Density Crush (Đã có) | ✅ Đã merge |
| Gen × Density | 5 × 4 | Già + Đông = ? | ❌ Chưa rõ |

---

## §2. Hai Vùng Đất Mới (Chưa Khai Thác)

### §2.1 Gen × Ojas (Trục 5 × 7) — Thích Ứng Đêm (Nocturnal Adaptation)

> **Giả thuyết:** Kiến sinh ra dưới Ánh Trăng (food_only thấp suốt đời) sẽ có
> hệ trao đổi chất khác biệt so với kiến sinh ra dưới Mặt Trời?
> 
> Hiện tại Gen chỉ dùng cho aging_tax. Nhưng nếu Gen mang theo "ký ức" về
> điều kiện ánh sáng lúc sinh → có thể tạo ra **Đặc Tính Di Truyền Epigenetic**:
> kiến "Dòng Đêm" vs kiến "Dòng Ngày".

### §2.2 Scar × Velocity (Trục 3 × 6) — Tàn Phế (Wounded Slowdown)

> **Giả thuyết:** Kiến hứng sóng xung kích (tension tăng do shockwave) nhưng
> sống sót sẽ bị "thương" → drag tăng → đi chậm hơn → sinh vật bị thương
> giống động vật thật.
>
> Cơ chế: `effective_drag = base_drag + (tension >> WOUND_DRAG_SHIFT)`
> Tension cao (vừa bị shock) → drag tăng → Terminal Velocity giảm.
> Khi tension giảm dần (hồi phục) → drag trở về bình thường → "lành vết thương".

### §2.3 Size × Velocity (Trục 9 × 6) — Quán Tính Khối Lượng (Inertia)

> **Định luật:** Đơn bào TO hơn → kéo lê (Drag) cao hơn → vận tốc tối đa (Terminal Velocity) thấp hơn.
> Đơn bào NHỎ → nhanh nhẹn → dễ bị gió thổi bay → ổn định kém.
> Cơ chế: `effective_max_step = MAX_STEP_Q4 - (radius << SIZE_DRAG_SHIFT)`

### §2.4 Size × Density (Trục 9 × 4) — Vùng Va Chạm (Collision Footprint)

> **Định luật:** Đơn bào TO → chiếm nhiều pixel hơn trên Density Map → gây ra áp suất mật độ nhanh hơn.
> Khi in hình lên Màng Membrane, diện tích phủ Pheromone tỉ lệ thuận với `(2*radius+1)²`.
> Cơ chế: Hàm `kaya_kamma_render_membrane` phải vẽ vòng tròn bán kính `radius` thay vì 1 pixel.

### §2.5 Size × Ojas (Trục 9 × 7) — Diện Tích Quang Hợp

> **Định luật:** Đơn bào TO → hấp thụ nhiều Ojas hơn (diện tích tiếp xúc ánh sáng lớn hơn) → giàu có hơn.
> Nhưng cũng cần ăn nhiều hơn để duy trì thân thể (metabolic cost tỉ lệ radius²).

### §2.6 Size × Reserve (Trục 9 × 2) — Cấp Dưỡng Theo Thân Hình

> **Định luật:** TO = cần nhiều thức ăn hơn. `starvation_rate = STARVE_RATE + (radius >> SIZE_METABOLIC_SHIFT)`.
> Kiến NHỎ sống lâu hơn với cùng lượng thức ăn. Kiến TO dễ chết đói hơn nhưng mạnh mẽ hơn.

---

## §3. Liên Hệ Với EVO-11 (5D Space Metaphysics)

EVO-11 mô tả 5 chiều **trừu tượng** (x=Cấu trúc, y=Tài nguyên, z=Độ sâu, w=Quần thể, t_c=Nén thời gian).
EVO-40 §4 cụ thể hóa thành 5 **biến vật lý** (Tension, Reserve, Scar, Density, Gen).
EVO-45 mở rộng thành 9 chiều bằng cách thêm **Vận động vật lý** (Velocity, Light, Scent) và **Hình hài** (Size).

```
EVO-11: Triết học → "Citta LÀ một không gian pha"
    ↓
EVO-40: Sinh học → "5 trục quyết định Sống/Chết"
    ↓
EVO-45: Vật lý  → "9 trục quyết định Sống/Chết + Đi đâu + TO hay NHỎ"
```

> **Định Luật Bảo Toàn mới (9D):**
> Giao điểm Tensegrity của 9 parabol (thay vì 5) là Ngưỡng Động mới.
> Sinh vật không chỉ tự tính được "có nên chết không", "nên chạy hay nên đứng",
> mà còn biết "mình to hay nhỏ" → ảnh hưởng trực tiếp đến cách nó tương tác với mọi trục khác.

---

## §4. SSOT: Hằng Số Kích Thước Đơn Bào

Các hằng số mới trong `samsara_matrix.json` → `PHYSIOLOGY`:

| Hằng số | Giá trị | Ý nghĩa |
|---|---|---|
| `CELL_RADIUS_DEFAULT` | 1 | Bán kính mặc định khi mới sinh (1 pixel = Đơn bào nguyên thủy) |
| `CELL_RADIUS_MAX` | 4 | Bán kính tối đa (Nữ Hoàng trưởng thành = 9x9 pixel) |
| `SIZE_DRAG_SHIFT` | 3 | Hệ số kéo lê theo kích thước (Drag per radius) |
| `SIZE_METABOLIC_SHIFT` | 2 | Hệ số trao đổi chất theo kích thước |

**Struct AlayaState cần bổ sung:** Thêm trường `unsigned char radius;` (1 byte). Tổng struct tăng từ 8 → 9 bytes.

---

## Cross-ref

- EVO-11: 5D Space (Triết học gốc)
- EVO-40 §4: Hệ Quy Chiếu 5 Trục & Ngưỡng Động
- EVO-43: Particle Dynamics (Nguồn sinh 3 trục mới)
- EVO-43 §5.3: Trồi Sinh Tê Liệt Chân (Scar × Ojas)
- EVO-43 §8: Solar-Lunar Metabolism (Reserve × Ojas)
- EVO-46 §7: Bảo toàn năng lượng CA (Sửa lỗi nổ trắng)
- EVO-46 §8: Ảo ảnh Maya đổi màu HUD
- Nhật ký 03/05/2026 Sandbox Step 1-3
