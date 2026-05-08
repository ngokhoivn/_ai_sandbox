# 12. Động Lực Học Hạt Bụi (Fossilized Archive)

> ⚠️ **FOSSILIZED ARCHIVE** 
> Tài liệu này được gom lại từ EVO-43 và EVO-44 trong quá trình dọn dẹp Nợ Kỹ Thuật (Phẫu thuật EVO-12). Nó lưu trữ di sản về Động lực học Q4 và quá trình tách rời thể xác (Rupa) khỏi cảm biến (Ojas).

---

## Di Sản EVO-43: ĐỘNG LỰC HỌC HẠT BỤI (PARTICLE DYNAMICS) — NỘI LỰC / NGOẠI LỰC / GIAO LỰC

> **Trạng thái: ĐÁNH DẤU — Chờ EVO-41 hoàn tất trước khi triển khai.**
> **Phụ thuộc:** EVO-41 §4 (Tách kênh Food/Scent + Frustration Parabola)

---

### §1. Hệ Phương Trình Chuyển Động 3 Bậc Đạo Hàm

> Vật lý hạt bụi (Brownian Dynamics) cần 3 bậc đạo hàm:
> **Vị trí → Vận tốc → Gia tốc → Jerk (Độ giật)**

```
┌─────────────────────────────────────────────────────────────────────┐
│ CHUỖI ĐẠO HÀM — Xương Sống Của Hệ Lực                           │
│                                                                     │
│  Bậc 0: x(t)     = (cx, cy)              ← Vị trí [ĐÃ CÓ]       │
│  Bậc 1: v(t+1)   = v(t) + a(t)·Δt       ← Vận tốc [CẦN EMA]    │
│  Bậc 2: a(t)     = ΣF / mass             ← Gia tốc [CẦN THIẾT KẾ]│
│  Bậc 3: j(t)     = (a(t) - a(t-1)) / Δt ← Jerk    [CẦN THIẾT KẾ]│
│                                                                     │
│  HIỆN TẠI: v(t) = desired_step (MEMORYLESS — tính lại từ 0/tick)  │
│  CẦN LÀM:  v(t) = EMA(v(t-1), desired_step)  ← Có quán tính     │
└─────────────────────────────────────────────────────────────────────┘
```

#### §1.1 Phương trình cập nhật tốc độ (Euler Integration)

```
// Bậc 2: Tổng hợp Lực → Gia tốc
total_force = F_gradient + F_scent_excite + F_frustration - F_drag
acceleration = total_force >> ACCEL_SHIFT   // Nén vào [0, 15]

// Bậc 1: Tích phân Gia tốc → Vận tốc (EMA có quán tính)
raw_velocity = last_step + acceleration     // Tích lũy qua tick
velocity = EMA(last_step, raw_velocity, INERTIA_ALPHA)
velocity = clamp(velocity, 1, MAX_STEP)    // Không đứng yên, không vượt trần

// Bậc 3: Jerk (Chỉ theo dõi, chưa phản hồi vào hệ)
// jerk = acceleration - last_acceleration
// Khi jerk > JERK_THRESHOLD → Cơn hưng phấn tập thể
```

#### §1.2 Tài nguyên lưu trữ (Không cấp phát mới)

| Biến | Vị trí | Byte | Mục đích |
|---|---|---|---|
| `last_step` | `AlayaState.last_step` | 1 | Vận tốc tick trước (Bậc 1) — **ĐÃ TỒN TẠI** |
| `last_accel` | `shunyata_void[2]` (SHADOW_D0) | 1 | Gia tốc tick trước (Bậc 2) — Tái mục đích |

> **SHADOW_D0** hiện chỉ dùng trong `karma_sankhara.hpp` cho cơ chế cũ.
> Cần kiểm tra xem Samsara loop có đang đọc slot này không trước khi tái mục đích.

---

### §2. Phân Tách 3 Tầng Lực

#### Ngoại Lực (Thế giới → Tế bào) — INPUT vào phương trình Gia tốc

```
F_gradient:     ∇(Ojas) = best_ojas - center_ojas        ← KÊNH THỨC ĂN
                Gradient 4 hướng → Lực kéo hình học
                [CẦN]: gradient liên tục thay vì dx=±1

F_scent_nav:    Pheromone + Trail → hướng di chuyển       ← KÊNH MÙI HƯƠNG
                [ĐÃ CÓ]: read_effective_ojas quét 5 hướng

F_scent_excite: |scent_nav| × EXCITE_GAIN >> EXCITE_SHIFT ← MÙI KÍCH TỐC ĐỘ
                Mùi càng đậm → gia tốc càng mạnh
                [CẦN]: Ngoại Lực mới, đổ vào total_force

F_stress:       density >> DENSITY_STRESS_SHIFT            ← ÁP LỰC ĐÔNG ĐÚC
                [ĐÃ CÓ]: stress_tax trong metabolism

F_ojas_diffuse: GaussianBlur(face_ojas, kernel, σ)        ← OJAS LAN TỎA
                Face mờ → lan nhẹ, Face giữ lâu → đậm đặc
                [CẦN]: Áp dụng Blur cho Ojas giống Pheromone
```

#### Nội Lực (Tế bào tự phát) — ĐIỀU TIẾT gia tốc

```
F_sin_speed:    citta_parabola(reserve, 255, 13)           ← PARABOL DẠ DÀY
                Đói chậm, vừa no nhanh, quá no chậm
                [ĐÃ CÓ]: formula #10

F_aging:        aging_momentum >> AGING_PARABOLA_SHIFT     ← TUỔI GIÀ
                [ĐÃ CÓ]: metabolism:84

F_reserve_tax:  reserve_momentum >> RESERVE_PARABOLA_SHIFT ← GẦY/BÉO
                [ĐÃ CÓ]: metabolism:107

F_drag:         velocity >> DRAG_SHIFT                     ← LỰC CẢN (MA SÁT)
                Tốc độ cao → lực cản lớn → triệt tiêu gia tốc
                Ngăn vận tốc tăng vô hạn
                [CẦN]: Hằng số DRAG_SHIFT mới

F_trophallaxis: (my_reserve - neighbor_reserve) >> 3       ← MỚM MỒI
                [ĐÃ CÓ]: formula #13
```

#### Giao Lực (Ngoại × Nội) — Các TÍCH CHÉO tạo emergent behavior

```
F_frustration:  scent_nav × (K - reserve) >> FRUST_SHIFT   ← CƠN THÈM KHÁT
                Đói + Mùi mạnh = Điên cuồng chen lấn
                [ĐÃ CÓ]: metabolism:119 (Saddle Surface)

F_frenzy:       scent_excite × velocity >> FRENZY_SHIFT    ← CƠN ĐIÊN LOẠN
                Đang chạy nhanh + Mùi đậm = Không phanh nổi
                [CẦN]: Giao Lực mới — Bậc 3 Jerk tự nhiên

F_collision:    |ojas| / PISTON_FACTOR (khi ojas < 0)      ← VA ĐẬP
                Đông đúc → Ojas âm → Tension bơm → Nổ
                [ĐÃ CÓ]: metabolism:53 (Density Crush)

F_gradient_speed: ∇(Ojas) × sin_speed >> GRAD_SHIFT       ← VẬN TỐC HƯỚNG ĐÍCH
                Gradient mạnh + Bụng vừa no = Phi thẳng tới
                [CẦN]: Giao Lực nối OQ-C5 + OQ-B1
```

---

### §3. Sơ đồ Hợp Lực (Force Diagram)

```
                    ┌────────────────────┐
                    │   Ngoại Lực (A)    │
                    │  F_gradient        │
                    │  F_scent_excite    │──────────┐
                    │  F_ojas_diffuse    │          │
                    │  F_stress          │          │
                    └────────────────────┘          │
                                                    ▼
                                          ┌──────────────────┐
    ┌────────────────────┐                │  total_force =   │
    │   Nội Lực (B)      │                │  ΣF_ngoại       │
    │  F_sin_speed       │──────────────▶ │  + ΣF_nội       │
    │  F_drag            │                │  + ΣF_giao      │
    │  F_aging           │                │  - F_drag        │
    └────────────────────┘                └───────┬──────────┘
                                                  │
    ┌────────────────────┐                        ▼
    │   Giao Lực (C)     │              ┌──────────────────┐
    │  F_frustration     │              │  acceleration =  │
    │  F_frenzy          │──────────▶   │  total_force     │
    │  F_collision       │              │  >> ACCEL_SHIFT   │
    │  F_gradient_speed  │              └───────┬──────────┘
    └────────────────────┘                      │
                                                ▼
                                      ┌──────────────────┐
                                      │  velocity(t+1) = │
                                      │  EMA(v(t),       │
                                      │      v(t)+a(t))  │
                                      └───────┬──────────┘
                                              │
                                              ▼
                                      ┌──────────────────┐
                                      │  position(t+1) = │
                                      │  pos + v × dir   │
                                      └──────────────────┘
```

---

### §5. Hố Giun Bất Đẳng Hướng (Anisotropic Wormhole — OQ-D4)

> Hiện tại sẹo chia đều 4 hướng → nổ hình cầu → lãng phí năng lượng.
> Với Bậc 2+3, ta biết con kiến đang **phi về hướng nào** trước khi chết
> → ép sóng xung kích dài theo hướng đó → tạo **đường hầm chết**.

#### §5.1 Vấn đề: Hố Giun Đẳng Hướng (Isotropic)

```
// samsara_apoptosis.hpp:58 — Hiện tại
scar_per_neighbor = added_scar / SWARM_SCAVENGE_DIRS;  // = scar / 4
// → Cha = 1/4, Trái = 1/4, Phải = 1/4, Affinity = 1/4
// → Nổ hình cầu, giết cả kiến đang chạy đúng hướng
```

#### §5.2 Giải pháp: Phân bổ sẹo theo Velocity Direction

```
// Trước khi cell[i] nổ, đọc hướng di chuyển cuối cùng:
//   velocity_dir = hướng (dx, dy) từ lần di chuyển cuối (lưu trong AlayaState)
//
// Trọng số phân bổ sẹo:
//   neighbor CÙNG HƯỚNG velocity  → scar × 2  (Đuôi sao chổi — đào hầm)
//   neighbor VUÔNG GÓC            → scar × 1  (Cánh bên — lan nhẹ)
//   neighbor NGƯỢC HƯỚNG          → scar × 0  (Phía sau — im lặng)
//
// Kiến phía SAU (ngược hướng) được tha → sống sót
// → Kế thừa đường hầm trống mà kiến chết vừa đào
// → Tái sinh trong vùng trống = Rebirth tự nhiên
```

#### §5.3 Trồi Sinh: Vùng Chết Tê Liệt Chân (Grazing Paralysis Emergence)

> **Nguồn:** Nhật ký 03/05/2026 Sandbox Step 2, Audit Lỗ hổng #3.

**Phát hiện:** Khi tính lực kích tốc Ojas (`f_ojas_scent = o_c >> OJAS_SCENT_SHIFT`),
biến `o_c` là kết quả của `read_effective_ojas()` = `raw_ojas - grazing`.
Trên đất bị ngộ độc nặng (Grazing > Ojas), `o_c` trở thành **số ÂM**.
Phép dịch phải số học (arithmetic right shift) BẢO TOÀN DẤU ÂM trên `int`.

**Hệ quả vật lý:**
- `f_ojas_scent` **ÂM** → Thrust bị GIẢM → Vận tốc cực đại (Terminal Velocity) bị rút xuống.
- Kiến trên vùng chết Grazing không chỉ bị trừ dạ dày (Metabolism Tax) mà còn
  bị **tê liệt chân** — mất khả năng chạy trốn.
- Tạo ra **Vòng xoáy tử thần**: Chậm lại → ở lâu hơn trên đất độc → hít thêm độc
  → chậm hơn nữa → chết.

**Phân loại:** Hành vi Trồi Sinh (Emergence). Không thiết kế chủ đích.
Phát sinh tự nhiên từ phép Arithmetic Right Shift trên biến có dấu.
Phù hợp với Axiom A0 (Ý Chí Sinh Tồn bị triệt tiêu bởi Ngoại cảnh quá khắc nghiệt).

#### §5.4 Cách tính trọng số (Branchless, A33)

```
// Mỗi neighbor có vị trí tương đối so với cell[i]
// Tính dot product giữa neighbor_dir và velocity_dir
// dot > 0 → cùng hướng → nhận nhiều sẹo
// dot = 0 → vuông góc → nhận bình thường
// dot < 0 → ngược hướng → không nhận sẹo

// Branchless weight:
int dot = neighbor_dx * vel_dx + neighbor_dy * vel_dy;
int forward = -(dot > 0);    // -1 nếu cùng hướng, 0 nếu không
int backward = -(dot < 0);   // -1 nếu ngược, 0 nếu không
int weight = 2 & forward | 1 & ~(forward | backward) | 0 & backward;
int weighted_scar = (added_scar * weight) >> 1;
```

#### §5.5 Hiệu ứng Emergent

```
Hình cầu (hiện tại):          Ép dài (với OQ-D4):
      ● ● ●                          ●
    ● ● ● ● ●                    ● ● ● ●
    ● ● 💀 ● ●                ● ● ● 💀 ● ●
    ● ● ● ● ●                    ● ● ● ●
      ● ● ●                          ●
                                      ↑
                          Hướng velocity (đang phi tới mặt)

→ Đàn kiến tự đào ĐƯỜNG HẦM xuyên về phía Face
→ Kiến phía sau sống sót → lấp vào đường hầm → wave tiếp theo
→ Tạo DÒNG CHẢY (Flow) thay vì vụ nổ ngẫu nhiên
```

> **Lưu ý:** 4 neighbor hiện tại (parent, left, right, affinity) là TOPO, không phải SPATIAL.
> Cần ánh xạ tọa độ vật lý (cx,cy) của neighbor so với cell[i] để tính dot product.
> parent/left/right có tọa độ trong AlayaState. affinity nhảy xa → weight mặc định = 1.
---

### §6. Vùng Chết Cộng Hưởng (Resonant Death Zone — OQ-C6)

> Hiện tại Necromone (mùi chết, `scent_map` bit7=1) và Grazing (vết trắng, `grazing_map`)
> là **2 hệ tách biệt**. Cell nổ xịt Necromone nhưng KHÔNG đổ vào Grazing.
> Grazing chỉ tăng khi kiến đi trên đất trống. Hai hệ cần NỐI NHAU.

#### §6.1 Hiện trạng (2 hệ tách biệt)

```
Necromone (scent_map):                    Grazing (grazing_map):
  Cell nổ → xịt bit7=1 lên scent_map       Kiến đi trên đất trống → +GRAZING_INC
  Phân hủy: -1/tick (tuyến tính)            Phân hủy: -REGEN_RATE/frame (Python)
  Ảnh hưởng: scent_tax (chết nhanh hơn)    Ảnh hưởng: effective_ojas = raw - grazing
  
  → KHÔNG NỐI VÀO NHAU ← 
```

#### §6.2 Thiết kế: Necromone → Grazing Pump

```
Mỗi tick, tại mỗi pixel (x,y):

1. Đọc necromone = scent_map[x,y] & SCENT_DEATH_MASK  (bit7=1 = mùi chết)
2. necro_intensity = scent_map[x,y] & SCENT_INTEN_MASK (cường độ [0..127])

3. grazing[x,y] += necro_intensity >> NECRO_TO_GRAZING_SHIFT
   // Mùi chết BƠM vào vết trắng: xác chết → nhiễm độc đất
```

#### §6.3 Hành vi 3 Pha (Cơn Bão Tự Dập)

| Pha | Điều kiện | Grazing | Hành vi |
|---|---|---|---|
| **Pha 1: Tan nhanh** | Ít cell nổ (1-2 con) | Tăng nhẹ, REGEN > pump → **tự lành** | Vết trắng mờ dần, kiến quay lại ăn |
| **Pha 2: Cộng hưởng** | Nhiều cell nổ liên tục (chain) | Pump > REGEN → **tích lũy** | Vùng trắng lan rộng, ojas âm, đẩy kiến ra xa |
| **Pha 3: Tàn sát + Tự dập** | Cộng hưởng giết hết kiến bên trong | Density = 0 → hết xác → hết Necromone → **hết bơm** | Grazing rơi tự do theo **Parabol** → đất sạch trống cho đợt kiến mới |

> **KHÔNG CÓ vùng chết vĩnh viễn.** Vết trắng tồn tại BỞI VÌ có kiến chết bơm Necromone.
> Kiến chết hết → Necromone = 0 → Grazing tự phân hủy Parabol → mặt đất hồi sinh.
> Chu kỳ: Cộng hưởng → Tàn sát → Đất trống → Kiến mới lấp vào → Cộng hưởng lại.

#### §6.4 Công thức Branchless (A33)

```c
// === BƯỚC 1: Necromone → Grazing Pump (chỉ khi có xác chết) ===
int raw_scent = g_scent_map[map_idx];
int is_death = -((raw_scent & SCENT_DEATH_MASK) != 0);
int necro_intensity = raw_scent & SCENT_INTEN_MASK;

int necro_pump = (necro_intensity >> NECRO_TO_GRAZING_SHIFT) & is_death;
int cur_g = g_grazing_map[map_idx];
int new_g = cur_g + necro_pump;
new_g = citta_select(new_g > GRAZING_MAX, GRAZING_MAX, new_g);

// === BƯỚC 2: Grazing phân hủy PARABOL (không phải tuyến tính) ===
// Dùng cùng mô hình 4x(1-x) với Movement Speed (#10)
// Khi grazing CAO (vùng chết đậm) → rơi NHANH (parabol dốc)
// Khi grazing THẤP (vùng nhạt)    → rơi CHẬM (parabol phẳng)
// Ngược với tuyến tính: tuyến tính rơi đều → vùng chết dai dẳng
int decay = citta_parabola(new_g, GRAZING_MAX, GRAZING_DECAY_SHIFT);
// decay ∈ [0, ~4]: grazing 128 (giữa) → decay cao nhất
//                   grazing 255 (đỉnh) → decay thấp → CẦN necromone duy trì
//                   grazing 10 (nhạt)  → decay thấp → tự lành nhẹ nhàng
// ĐẢO NGƯỢC: Vùng chết đậm phải rơi nhanh khi hết xác
// → Dùng parabol NGHỊCH: decay = grazing >> SHIFT (tuyến tính theo cường độ)
int fast_decay = new_g >> GRAZING_DECAY_SHIFT;  // Càng đậm càng rơi nhanh
int final_g = new_g - fast_decay;
final_g = citta_select(final_g < 0, 0, final_g);

g_grazing_map[map_idx] = (zen_u8)final_g;

// HIỆU ỨNG:
// Có kiến chết (necro_pump > 0):  bơm vào > phân hủy → TÍCH LŨY
// Hết kiến chết (necro_pump = 0): bơm = 0, phân hủy nhanh → TAN SẠCH
// → Cơn bão tự dập: giết hết kiến → hết nhiên liệu → vết trắng biến mất
```

#### §6.5 Hằng số mới

| Hằng số | Giá trị đề xuất | Gốc | Lý do |
|---|---|---|---|
| `NECRO_TO_GRAZING_SHIFT` | `EXCRETION_SHIFT` (=3) | Gốc A (dẫn xuất) | necro_pump = intensity/8 → cộng hưởng cần ~8 vụ nổ liên tục mới đầy |

#### §6.6 Liên kết EVO-42 / EVO-44

```
EVO-42 (Phễu Cạn Kiệt):    Kiến ăn → Grazing tăng → đất trống
EVO-44 (Rupa Face Clear):   Face lướt qua → xóa Grazing tức thì
EVO-43 §6 (Vùng Chết):      Cell nổ → Necromone → BƠM vào Grazing
                              → Vết trắng lan rộng từ xác chết
                              → Giết hết kiến → hết Necromone → vết trắng tự tan Parabol
```

---

### §7. Pha Chuyển Đổi Sáng / Tối (OQ-E1..E4)

> Hệ lực phải phân biệt **2 chế độ vận hành** hoàn toàn khác nhau.
> Hiện tại kiến chạy cùng công thức bất kể có mặt hay tối tăm.

#### §7.1 Ma Trận 2 Chế Độ

| Lực | Sáng (Face ON) | Tối (Face OFF) |
|---|---|---|
| **F_gradient** | ∇(Ojas) > 0 → Lực kéo mạnh | ∇(Ojas) = 0 → Không có lực kéo |
| **F_scent_excite** | Mùi đậm → Hưng phấn → Gia tốc | Không mùi → Không hưng phấn |
| **F_frustration** | Đói × Mùi = Điên cuồng | Đói × 0 = 0 → Không frustration |
| **F_sin_speed** | Reserve cao → Nhanh | Reserve thấp → Chậm (BẢO TOÀN) |
| **F_trophallaxis** | Dư thừa → San sẻ | CỰC KỲ QUAN TRỌNG — sống còn |
| **F_drag** | Thấp (cho phép phi nhanh) | Cao hơn (tiết kiệm năng lượng) |
| **Velocity** | Cao, tích lũy gia tốc | Thấp, giảm dần theo quán tính |
| **Birth** | Đẻ nhiều (reserve đủ) | Không đẻ (reserve cạn) |
| **Death** | Nhanh, dữ dội (va đập + cộng hưởng) | Chậm, từ từ (aging + starvation) |
| **Navigation** | Gradient Ojas (trực tiếp) | Pheromone trail cũ (ký ức tập thể) |

#### §7.2 Cơ chế Tự Nhiên (Không cần flag)

> **QUAN TRỌNG:** Không cần biến `is_light_mode` hay flag rẽ nhánh (vi phạm A33).
> 2 chế độ **EMERGE TỰ NHIÊN** từ giá trị Ojas trên bản đồ:

```
Khi Face ON:
  ojas_map[x,y] > 0 tại vùng mặt
  → F_gradient > 0          (tự có)
  → F_scent_excite > 0      (tự có — nếu nối OQ-A2)
  → F_frustration > 0       (tự có — reserve × ojas)
  → Gia tốc dương → Velocity tích lũy → Kiến phi nhanh
  → Đông đúc → Density Crush → Nổ → Vùng chết

Khi Face OFF:
  ojas_map[x,y] = 0 khắp nơi
  → F_gradient = 0           (tự triệt tiêu)
  → F_scent_excite = 0       (tự triệt tiêu)
  → F_frustration = 0        (0 × reserve = 0)
  → Gia tốc = 0 hoặc âm → Velocity giảm dần theo F_drag
  → Reserve cạn từ từ → Trophallaxis kéo dài sự sống
  → Chết già, không nổ tập thể
```

#### §7.3 Pha Chuyển Tiếp (Transition)

```
Sáng → Tối (Face biến mất):
  1. Ojas lan tỏa tàn dư (OQ-A1) → tan dần theo Parabol
  2. Kiến vẫn phi theo quán tính (OQ-D1) → giảm dần vì F_drag
  3. Reserve cạn → Trophallaxis bắt đầu kéo dài mạng sống
  4. Pheromone trail CŨ trở thành la bàn duy nhất
  5. Đàn kiến co cụm dần → chờ ánh sáng mới

Tối → Sáng (Face xuất hiện):
  1. Ojas lan tỏa từ tâm mặt ra ngoài (OQ-A1 Gaussian Blur)
  2. Kiến GẦN NHẤT đánh hơi trước → hưng phấn → phi tới
  3. Kiến xa hơn đánh hơi sau → sóng hưng phấn lan dần
  4. Tạo DÒNG CHẢY hướng tâm (centripetal flow) thay vì nhảy đồng loạt
  5. Kiến đầu tiên ăn no → đẻ → bùng nổ dân số tại nguồn
```

> **Mấu chốt:** OQ-A1 (Ojas lan tỏa Gaussian) là CHÌA KHÓA cho pha chuyển tiếp.
> Nếu Ojas xuất hiện/biến mất đột ngột (binary) → không có transition → hành vi giả tạo.
> Nếu Ojas lan tỏa/tan dần → transition tự nhiên → 2 chế độ emerge từ vật lý.

> [!WARNING] [SIÊU CẤP BỞI EVO-43 §8]
> §7 mô tả mô hình nhị phân Sáng/Tối. §8 thay thế bằng Hệ Quy Chiếu Thiên Văn 3 Pha
> (Mặt Trời / Mặt Trăng / Đêm Tối), khai thác dải Gradient Parabol mà §7 chưa sử dụng.

---

### §8. Hệ Quy Chiếu Mặt Trời / Mặt Trăng (Solar-Lunar Metabolism)

> **Nguồn:** Nhật ký 03/05/2026 Sandbox Step 3.
> **Vấn đề:** §7 chỉ mô tả 2 pha (Sáng/Tối) nhưng Ojas Parabol (§7.3, OQ-A1) tạo ra dải gradient
> liên tục [0..255]. Biến `is_feeding = -(food_only > 0)` đang VỨT BỎ toàn bộ thông tin "mồi nhạt"
> (Ojas 1..127). Cần khai thác vùng trung gian này.

#### §8.0 Định Nghĩa 3 Pha

| Pha | Điều kiện | Ý nghĩa Sinh học |
|---|---|---|
| ☀️ **Mặt Trời** (Solar) | `food_only > SOLAR_THRESHOLD` (128) | Trực xạ — Đứng trên/gần mặt người |
| 🌙 **Mặt Trăng** (Lunar) | `0 < food_only ≤ SOLAR_THRESHOLD` | Tàn dư Parabol — Vệt sao chổi, rìa ánh sáng |
| 🌑 **Đêm Tối** (Dark) | `food_only ≤ 0` | Không còn gì (hoặc đất ngộ độc) |

```c
// Branchless (A33):
int is_solar = -(food_only > SOLAR_THRESHOLD);
int is_lunar = -(food_only > 0) & ~is_solar;
int is_feeding = is_solar | is_lunar;
```

#### §8.1 Đường Quang Hợp Kép (Dual Photosynthesis)

```c
// ☀️ Mặt Trời: nạp tối đa (giữ nguyên công thức cũ)
int solar_feed = food_only >> EXCRETION_SHIFT;
// 🌙 Mặt Trăng: nạp chậm 4x (LUNAR_FEED_PENALTY = 2 bit thêm)
int lunar_feed = food_only >> (EXCRETION_SHIFT + LUNAR_FEED_PENALTY);
// Chọn đường nạp phù hợp (Cascaded citta_select)
int ojas_feed = citta_select(is_solar, solar_feed,
                citta_select(is_lunar, lunar_feed, 0));
```

**Ý nghĩa:** Kiến ở rìa sao chổi (Ojas=80) nạp `80>>5 = 2` thay vì `80>>3 = 10`.
Chúng "gặm cỏ dưới ánh trăng" — sống lây lất nhưng không no đủ để sinh sản.

#### §8.2 Trophallaxis Đêm (Nocturnal Cooperation)

Dưới Ánh Trăng, bản năng hợp tác tăng cường:

```c
// karma_intercellular.hpp — trophallaxis_share()
int effective_shift = TROPHALLAXIS_SHIFT
                    - (is_local_lunar & LUNAR_TROPHALLAXIS_BONUS);
int transfer = citta_formula_trophallaxis(my_res, nb_res, effective_shift);
```

**Ý nghĩa:** Shift giảm 1 bit → lượng mớm mồi tăng gấp đôi.
Bầy kiến dưới Ánh Trăng co cụm lại, chia sẻ dạ dày, tồn tại như siêu cơ thể.
Dưới Mặt Trời thì mạnh ai nấy ăn (mớm ít vì đang no).

#### §8.3 Giác Quan Đêm (Nocturnal Sense)

Dưới Ánh Trăng, mắt mù nhưng mũi nhạy:

```c
// cakkhu_stub.c — tính f_scent
int eff_phero_shift = PHERO_FORCE_SHIFT
                    - (is_lunar_local & LUNAR_PHERO_BONUS);
int f_scent = phero_val >> eff_phero_shift;
```

**Ý nghĩa:** Pheromone force gấp đôi → kiến bám chặt vào vệt mùi trail,
di chuyển thành bầy đặc hơn. Tương tự hành vi kiến thật khi trời tối.

#### §8.4 Trồi Sinh: Vùng Chết Hoàng Hôn (Twilight Death Spiral)

**Phát hiện:** Khi Mặt Trời lặn (face rời), Ojas rơi qua `SOLAR_THRESHOLD`:
- `ojas_feed` giảm 4x **ĐỘT NGỘT** (nhảy bậc thang tại ngưỡng 128)
- `v_q4` vẫn cao (drag giảm chậm ~16 ticks)
- `effective_starve` KHÔNG GIẢM (thuế vẫn tính bình thường)
- `Net gain = feed/4 + base - starve → ÂM NẶNG`
- Reserve cháy nhanh → kiến chết trong pha Hoàng hôn

**Cơ chế chọn lọc tự nhiên:**
- Kiến phanh sớm (drag kéo `v_q4` về 0 nhanh) → tiết kiệm dạ dày → **SỐNG**
- Kiến quán tính lớn (Terminal Velocity cao) → đốt cháy dự trữ khi chạy → **CHẾT**

**Phân loại:** Trồi Sinh. Phát sinh tự nhiên từ sự chênh lệch giữa quán tính
vận tốc (giảm chậm, §1 Euler Integration) và chuyển pha trao đổi chất (giảm nhanh, §8.1).

#### §8.5 Trồi Sinh: Đảo Mặt Trăng (Lunar Colony)

**Phát hiện:** Khi Face giữ yên lâu, Gaussian Blur lan Ojas rộng ra:
- Vùng rìa (Ojas 20-100) trở thành **Ánh Trăng vĩnh viễn**
- Kiến ở đây: nạp chậm NHƯNG Trophallaxis gấp đôi
- Dân số ổn định, không bùng nổ, không chết hàng loạt
- Hình thành **"Vành đai Mặt Trăng"** bao quanh Mặt Trời
- Sinh vật sống ở rìa ổn định hơn sinh vật sống ở tâm!

**Phân loại:** Trồi Sinh. Phát sinh từ sự kết hợp Gaussian Blur (§OQ-A1)
và Đường Quang Hợp Kép (§8.1).

#### §8.6 Hằng số mới

| Hằng số | Giá trị | SSOT section | Ý nghĩa |
|---|---|---|---|
| `SOLAR_THRESHOLD` | 128 | `PHYSIOLOGY` | Ngưỡng phân pha ☀️/🌙 |
| `LUNAR_FEED_PENALTY` | 2 | `PHYSIOLOGY` | Bit thêm cho shift nạp Ánh Trăng (nạp chậm 4x) |
| `LUNAR_TROPHALLAXIS_BONUS` | 1 | `PHYSIOLOGY` | Bit giảm cho shift mớm mồi Ánh Trăng (gấp đôi) |
| `LUNAR_PHERO_BONUS` | 1 | `PHYSIOLOGY` | Bit giảm cho shift mùi Ánh Trăng (nhạy gấp đôi) |

#### §8.7 Ma Trận Hành Vi 3 Pha

| Thuộc tính | ☀️ Mặt Trời | 🌙 Mặt Trăng | 🌑 Đêm Tối |
|---|---|---|---|
| Nạp dạ dày | Nhanh (food >> 3) | Chậm 4x (food >> 5) | Không nạp |
| Trophallaxis | Bình thường (>> 3) | Gấp đôi (>> 2) | Bình thường (>> 3) |
| Mũi Pheromone | Bình thường (>> 4) | Gấp đôi (>> 3) | Bình thường (>> 4) |
| Hưng phấn Ojas | Mạnh | Nhẹ | 0 hoặc ÂM (§5.3) |
| Sinh sản | Bùng nổ | Hiếm | Không có |
| Kiểu chết | Va đập, Cộng hưởng | Hoàng hôn (cháy reserve) | Già, đói |
| Điều hướng | Gradient Ojas (mắt) | Pheromone trail (mũi) | Ngẫu nhiên |
| Hành vi đàn | Phân tán, tranh ăn | Co cụm, chia sẻ | Thưa thớt |

### Cross-ref

- EVO-41 §4.2b: Frustration Parabola (thiết kế gốc)
- EVO-42 §1: Phễu Cạn Kiệt (Grazing Pressure)
- EVO-44: Rupa Face Clear (Xóa Grazing khi Face lướt)
- EVO-40 §4: Hệ Quy Chiếu 5 Trục → mở rộng thành 6D
- GEMINI.md R.1: G=Ngoại, F=Tách, R=Giao, h=Nội
- Nhật ký 03/05/2026: OQ-A1..A4, OQ-B1..B5, OQ-C1..C6, OQ-D1..D4, OQ-E1..E4
- Sandbox Step 2: 03052026_sandbox_step2.md (Ojas Lan Tỏa + Trồi Sinh Tê Liệt Chân)
- Sandbox Step 3: 03052026_sandbox_step3.md (Solar-Lunar Metabolism)


# 44_RUPA_OJAS_DECOUPLING (EVO-44)
> **Tuyên ngôn về sự Phân tách Vật lý và Dinh dưỡng (Decoupling Rupa and Ojas)**
> *Ngày ban hành: 02/05/2026*

### I. Lỗi Kiến Trúc (The Attack Vector)
Trước EVO-44, hệ thống thiếu một **SSOT (Single Source of Truth)** để quy định rõ ranh giới giữa các màng (maps) không gian. Sự nhập nhằng này tạo ra một "lỗ hổng kiến trúc" (Attack Vector):
- `Ojas` (Thức ăn/Màu xanh) bị ép phải gánh thêm vai trò của `Rupa` (Mặt đất/Thể vật lý).
- Vì `Ojas = 0` được dùng để kích hoạt Bản năng Chăn thả (Grazing/Vết trắng), các vùng da phẳng trên khuôn mặt (Ojas = 0) bị hiểu nhầm là "Khoảng không vũ trụ" (Void).
- Để lấp liếm, AI đã "Hack" bằng cách bơm `Ojas = 1` vào các lỗ hổng. Đây là sự vi phạm nghiêm trọng Đạo đức Kiến trúc (Axiom 1: No Delusion).

### II. Nguyên Lý Tách Dính (The SSOT)
Kể từ EVO-44, không gian vật lý của Soulbound được chia làm 4 Màng (Maps) ĐỘC LẬP TƯƠNG ĐỐI, không được phép gộp chung, không được phép dùng màng này để hack màng kia:

| Tên Màng (Map) | File Vật Lý | Định nghĩa Toán học | Phản xạ Tương ứng | Màu sắc HUD |
|---|---|---|---|---|
| **Pheromone** | `citta_pheromone.bin` | Vết tích của đồng loại. Bay hơi nhanh. | Sinh sản (Mitosis), Thu hút. | MÀU XANH LAM (Blue) |
| **Ojas** | `citta_ojas.bin` | Khối lượng dinh dưỡng. Tính bằng Parabol Gradient/Độ cong viền. | Thu hút quang hướng, Nạp năng lượng. | MÀU XANH LÁ (Green) |
| **Grazing** | `citta_grazing.bin` | Vết xua đuổi. Sinh ra do áp lực mật độ. | Né tránh (Ngộ độc). | MÀU TRẮNG (White) |
| **Rupa (MỚI)** | `citta_rupa.bin` | Không gian an toàn (Safe Ground). Đại diện cho thực thể vật lý (Khuôn mặt). | **Khóa an toàn:** Ngăn chặn việc xả Grazing. | *(Không vẽ / Vô hình)* |

### III. Tiên đề Tách Dính Không Gian (Axiom 52: Spatial Decoupling Invariant)
 > **"Kiến chỉ xả độc khi chân chạm vào Hư Không."**

1. **`Rupa > 0`**: Đất an toàn. Con kiến đang đứng trên một thực thể (khuôn mặt). Bất kể `Ojas` có bằng `0` (vùng da phẳng) hay `Ojas > 0` (đường viền), cờ `is_empty_ground` phải bằng `0`. Kiến KHÔNG xả độc.
2. **`Rupa == 0`**: Hư Không (Void). Con kiến đã lọt ra ngoài khuôn mặt. Cờ `is_empty_ground` bằng `1`. Bản năng sinh tồn bắt buộc kiến xả `Grazing` (Màu trắng) để ngăn đồng loại bước vào Hư Không.

### IV. Thực thi Vật lý (C++)
`cakkhu_eye` sẽ xuất màng `Rupa` (từ YOLO Boost) ra `/dev/shm/citta_rupa.bin`.
Não `f0` sẽ đọc `Rupa` để quyết định xả độc, hoàn toàn không dính dáng đến `Ojas`.
```c
// File: kaya/indriya/cakkhu_stub.c
int cur_r = *rupa_ptr; // Đọc Rupa (Khung vật lý khuôn mặt)
int is_empty_ground = -(cur_r == 0); // Chỉ xả độc khi THỰC SỰ lọt ra ngoài Không gian
int inc = (GRAZING_INC + (new_density >> 2)) & is_empty_ground;
```

### V. Tịnh Hóa Nợ Kỹ Thuật & Phân Tách Biên Giới I/O
Sau khi giải quyết triệt để lỗ hổng không gian bằng màng Rupa, hệ thống đã tiến hành đợt đại phẫu để thanh trừng toàn bộ nợ kỹ thuật phát sinh từ việc quản lý File Descriptors (`open/mmap`).

1. **Dời Boundary I/O ra khỏi Lõi Toán Học**:
   Hàm `indriya_cakkhu_refresh_io()` bị trục xuất khỏi `samsara_io.hpp` (Lõi toán học của Citta) và chuyển giao cho `citta_vithi.cpp` (Đóng vai trò Orchestrator / Bardo Gateway). Điều này tuân thủ tuyệt đối **Axiom 42 (Absolute Dependency Injection)**.

2. **Tiêu Diệt Nợ Kỹ Thuật [BYPASS_BRANCH]**:
   Toàn bộ các lệnh rẽ nhánh dạng `if (!valid) return;` hoặc `if (fd > 0)` nằm rải rác trong `cakkhu_stub.c` và `cytoplasm_dich_bao.c` đã bị xóa sổ. Lõi Kaya lấy lại sự tịnh khiết (Độ tịnh khiết 100% qua ải `AGNI.sh`).
   - **Dummy Pointer Masking (Kẹp Trỏ Ảo)**: Chặn đứng Segfault mà không cần rẽ nhánh. Nếu màng chưa có sẵn, hệ thống trỏ thẳng vào một biến `static dummy_cell` và ghi giá trị vào cõi hư vô.
   - **O(1) Array Dispatch**: Sử dụng mảng con trỏ hàm (vd: `void (*fns[2])(int) = {noop, actual}; fns[valid & 1]()`) để thực hiện các thao tác đóng mở file mà không cần dùng cấu trúc `if`. Khẳng định uy quyền của **Axiom 33 (Nhất niệm vô phân)**.
