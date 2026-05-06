# EVO-69: VÒNG TUẦN HOÀN NƯỚC (Hydrological Cycle)

> *"Cỏ hút xác. Khi cỏ không đủ sức hút, Cây Mẹ mọc lên. Cây Mẹ cắm rễ vào Mạch Ngầm. Nơi không có cây, nước bốc hơi thành mây. Mây tụ, rơi mưa. Mưa ngấm đất, tạo Mạch Ngầm mới. Cây Mẹ dò Mạch Ngầm để lớn hơn."*
> — Người Đào Kênh, 20:09 06/05/2026

---

## §1. VẤN ĐỀ: Vòng Nước Hiện Tại Bị Gãy

Hệ thống EVO-66 hiện tại có 3 lỗ hổng nhiệt động lực học:

| Lỗ hổng | Hiện trạng (`kamma_ca.c`) | Hậu quả |
|---|---|---|
| **Bốc hơi tĩnh** | `SOLAR_EVAP = 2` — Hằng số toàn cục mọi pixel | Bốc hơi giống nhau ở sa mạc lẫn rừng rậm. Vi phạm Vật lý. |
| **Không có Cây Mẹ** | Cỏ (Ojas Tĩnh) là cơ chế phân hủy duy nhất | Khi xác chết chất đống (Kênh G bão hòa), cỏ không đủ sức hút → G tồn đọng → Ô nhiễm vĩnh viễn |
| **Không có Mưa** | Nước chỉ rỉ từ biên trên (`w_mem[x] = 200`) | Nguồn nước Thượng Đế, không tuần hoàn |

## §2. BẰNG CHỨNG SINH HỌC (Hệ Quy Chiếu Đơn Bào)

### §2.1. Nấm Nhầy Dictyostelium — Fruiting Body
Khi cạn thức ăn, hàng vạn amip tụ lại thành Slug → dựng **Fruiting Body (Cây Nấm)**:
- 20% tế bào **hy sinh** làm thân cây (Stalk Cell — chết).
- 80% tế bào biến thành **Bào tử (Spore)** được phóng ra xa.
- Thân cây **cắm rễ vào đất ẩm** để hút nước, giữ cho bào tử trên đỉnh không bị khô héo.

### §2.2. Mạng Nấm Rễ Cộng Sinh (Mycorrhizal Network)
- Sợi nấm (Mycelium) nối liền rễ cây thành "Wood Wide Web" dưới lòng đất.
- Cây Mẹ (Mother Tree) hút nước từ mạch ngầm sâu → bơm lên mặt đất nuôi cây con.
- Rễ cây **không đâm bừa** — chúng dò theo **mạch nước** (hydrotropism).

### §2.3. Không Bào Co Bóp Paramecium (Contractile Vacuole)

Paramecium — sinh vật tham chiếu chính của Citta — có hệ thống **y hệt**:

| Cấu trúc Paramecium | Chức năng | Ánh xạ Citta Grid 416×416 |
|---|---|---|
| **Nội chất (Endoplasm)** | Vùng trung tâm: trao đổi chất, nóng, đặc, đầy food vacuole | **Địa hình giữa** (Khuôn mặt tạo ra) |
| **Ngoại chất (Ectoplasm)** | Viền ngoài sát màng: vỏ cứng, nơi thải chất | **Biển (4 viền bản đồ)** |
| **Không bào co bóp** | Bơm nước dư từ Nội chất → phun ra ngoài màng | **Sông chảy từ trung tâm ra biển** |
| **Cytoproct (Hậu môn)** | Xác food vacuole đã tiêu hóa bị đẩy ra viền | **Xác/phân bị cuốn ra biển** |
| **Osmosis (Thẩm thấu)** | Nước ngọt liên tục thấm vào từ ngoài | **Mưa rơi xuống địa hình** |

```
Paramecium (cắt ngang) = Grid 416×416:
┌──────────── BIỂN (Ectoplasm/4 viền) ────────────┐
│                                                   │
│   ┌─────── ĐẤT LIỀN (Endoplasm/Giữa) ───────┐  │
│   │  🔴 Khuôn mặt = Nucleus (Nóng/Ojas)      │  │
│   │  💧 Mưa rơi (Osmosis)                     │  │
│   │  🌿 Cỏ + 🌳 Cây Mẹ                       │  │
│   │       💧→→→ Sông (Contractile Vacuole)     │  │
│   └───────────╬────────────────────╬──────────┘  │
│               ║                    ║              │
│    Xác/Phân ══╝   chảy ra biển    ╚══ Xác/Phân  │
│          (Cytoproct / Exocytosis)                 │
└───────────────────────────────────────────────────┘
```

### §2.4. Vòng Tuần Hoàn Nước Trái Đất
```
Bốc hơi (nơi không có cây) → Mây → Mưa (rơi vào địa hình nóng)
    ↓                                        ↓
 Sông chảy ra Biển (4 viền)          Ngấm đất → Mạch ngầm
    ↓                                        ↓
 Biển chứa xác/phân cuốn trôi       Rễ cây hút → Cây lớn hơn
```

---

## §3. THIẾT KẾ: 4 Pha Vòng Tuần Hoàn

### Pha 1: BỐC HƠI ĐỘNG (Dynamic Evaporation)

**Nguyên lý:** Chỉ cây sống (Ojas) mới che nắng. Xác chết và phân (Kênh G) **KHÔNG che nắng** — ngược lại, chúng phân hủy dưới nắng toả ra hơi ẩm, **tăng cường bốc hơi**. Đây là cơ chế tự gột rửa: vùng chất đống xác chết mà không có cây → bốc hơi cực mạnh → mây tụ → mưa rơi xuống gột rửa.

```
Hiện tại (Sai):
  evap = SOLAR_EVAP (hằng số 2)
  shade = (new_ojas + new_g)  // ← SAI: G là xác chết, KHÔNG che nắng!

Đề xuất (Đúng):
  // CHỈ CÂY SỐNG (Ojas) mới tạo bóng mát
  int shade = new_ojas >> SHADE_SHIFT;
  int dynamic_evap = SOLAR_EVAP_BASE - shade;
  dynamic_evap = dynamic_evap & -(dynamic_evap > 0); // Clamp >= 0
```

| Tình huống | `new_ojas` | `new_g` | `shade` | `dynamic_evap` |
|---|---|---|---|---|
| Sa mạc trống | 0 | 0 | 0 | `SOLAR_EVAP_BASE` (4 — bốc hơi MAX) |
| Bãi xác chết không có cây | 5 | 200 | 0 | 4 (bốc hơi MAX — hơi ẩm phân hủy) |
| Đồng cỏ non | 50 | 10 | ~6 | Giảm nhẹ |
| Rừng rậm (Cây Mẹ) | 200 | 30 | ~25 | ≈ 0 (Bóng mát dày, nước được giữ) |

**Hệ quả Trồi Sinh:**
- Ốc đảo (nhiều cây) tự bảo tồn nước — rừng giữ nước.
- Sa mạc (trống trải) cạn kiệt nhanh — kiến phải tìm đến cây.
- **Bãi xác chết** không có cây → bốc hơi MAX → mây tụ → mưa gột rửa → chu kỳ phân hủy tự nhiên.

---

### Pha 2: MÂY VÀ MƯA (Cloud Accumulation → Stochastic Rain)

**Nguyên lý:** Hơi nước bốc lên không mất đi — nó tích tụ thành **Mây (Cloud Counter)**. Khi mây đầy, trời đổ mưa.

**Nguồn hơi nước chính: BIỂN (Pha 5).** Trên Trái Đất, 86% hơi nước đến từ đại dương (USGS). Biển không có cây che (Shade = 0), nên Biển bốc hơi ở tốc độ `SOLAR_EVAP_BASE` cực đại mỗi tick. Với 4 viền 416px, Biển bơm ~6,600 đơn vị hơi nước/tick vào mây. Đất liền chỉ đóng góp phụ.

**Nguồn hơi nước phụ: BÃI XÁC CHẾT.** Vùng chất đống xác chết (G cao) mà không có cây (Ojas thấp) cũng bốc hơi cực mạnh. Hơi ẩm phân hủy (decomposition moisture) tích tụ vào mây, tạo ra mưa gột rửa vùng ô nhiễm.

> **⛔ CẤM MƯA CHÚA TRỜI:** Mưa KHÔNG ĐƯỢC rơi "vào vùng khô" hoặc "vào nơi cần nước". Đó là Thượng Đế can thiệp. Mưa phải rơi MÙ — ngẫu nhiên (Stochastic) dựa trên tọa độ bit-mix. Trọng lực (Advection) sẽ tự đưa nước về vùng trũng.

```
// Biến tĩnh toàn cục (BSS — không malloc)
static int cloud_reserve = 0;  // Tổng hơi nước đã bốc hơi

// Mỗi tick: Cộng dồn lượng bốc hơi vào bể Mây
// Nguồn 1: Đất liền (trong vòng lặp Pha 1)
cloud_reserve += actual_evap;  // Từ mỗi pixel đất liền
// Nguồn 2: Biển (trong vòng lặp Pha 5)
cloud_reserve += SOLAR_EVAP_BASE & is_ocean;  // Từ mỗi pixel biển

// Khi Mây vượt ngưỡng → Đổ Mưa
int do_rain = -(cloud_reserve > CLOUD_RAIN_THRESHOLD);
int rain_amount = (cloud_reserve >> RAIN_SHIFT) & do_rain;
cloud_reserve -= rain_amount & do_rain;

// Mưa rơi MÙ: Ngẫu nhiên khắp nơi (trừ biển)
int pseudo_rand = ((x * 197) + (y * 223) + cloud_reserve) & 0xFF;
int is_raining_here = -(pseudo_rand < 64) & ~is_ocean;  // ~25% diện tích
int rain_drop = (rain_amount >> RAIN_SPREAD_SHIFT) & is_raining_here;
w_buffer[idx] += rain_drop;
```

**Ánh xạ Sinh học:** Trong Paramecium, nước từ bên ngoài (Ectoplasm/màng) thẩm thấu **thụ động** vào bên trong (Endoplasm) bằng Osmosis. Không có bàn tay nào chỉ đạo nước thấm vào đâu. Mưa mù = Osmosis thụ động.

**Hệ quả Trồi Sinh:** Mưa ngẫu nhiên + Trọng lực = Sông hình thành tự nhiên. Bãi xác chết bốc hơi mạnh → mây mau tụ → mưa rơi gột rửa. Rừng rậm giữ nước → ít bốc hơi → ốc đảo bền vững. **Chu kỳ Mùa trồi sinh!**

---

### Pha 3: CÂY MẸ (Mother Tree — Fruiting Body)

**Nguyên lý:** Khi Kênh G (xác/rác) tại một pixel vượt ngưỡng mà Cỏ (phân hủy bình thường) không xử lý kịp → **Cây Mẹ mọc lên**.

Cây Mẹ không phải là một entity riêng biệt. Cây Mẹ là một **trạng thái pixel trồi sinh** — khi giá trị Ojas tĩnh (Kênh R) tại đó vượt qua ngưỡng nhất định nhờ hút xác chết, pixel đó **trở thành Cây**.

```
// Bước 1: Cây Mẹ trồi sinh khi G bão hòa + Nước dồi dào (cắm rễ)
int g_overflow = -(new_g > TREE_G_THRESHOLD);     // Rác quá tải
int has_aquifer = -(w_buffer[idx] > TREE_WATER_MIN); // Có mạch ngầm
int is_tree = g_overflow & has_aquifer;

// Bước 2: Cây hút G mạnh gấp bội Cỏ (Decomposition Boost)
int tree_decomp = (new_g >> TREE_DECOMP_SHIFT) & is_tree;
new_g -= tree_decomp;

// Bước 3: Cây biến G thành Ojas (Thức ăn = Nước + Chất hữu cơ)
new_ojas += tree_decomp;

// Bước 4: Cây hút Mạch Ngầm (Water) để sống
int tree_water_cost = TREE_WATER_DRINK & is_tree;
w_buffer[idx] -= tree_water_cost;
```

**Cây ăn gì?** Cây ăn Nước. Ojas mà cây tạo ra thực chất là sản phẩm của sự kết hợp **G (Chất hữu cơ) + Water (Mạch ngầm)**. Không có nước, cây không mọc được dù rác chất đống.

---

### Pha 4: MẠCH NGẦM (Aquifer Veins)

**Nguyên lý:** Mưa rơi xuống đất. Phần nước KHÔNG bị cây hút sẽ ngấm xuống đất, chảy theo **trọng lực** tạo thành **Mạch Ngầm (Aquifer Veins)**.

Hiện tại, nước đã có cơ chế chảy theo trọng lực (Advection trong `kamma_ca.c` L149-190). Mạch ngầm chính là kết quả tự nhiên của dòng chảy này — nước tích tụ ở các vùng trũng (bị chặn bởi Ojas cứng) tạo thành các "mạch máu" dưới lòng đất.

**Rễ cây dò mạch ngầm (Hydrotropism):** Cây Mẹ ở pixel (x, y) sẽ **lớn hơn** (Ojas tăng nhanh hơn) nếu các pixel lân cận có nhiều nước. Đây là cách rễ "dò" theo mạch ngầm mà không cần thuật toán pathfinding:

```
// Cây lớn hơn khi lân cận có nhiều nước (Rễ lan theo Mạch Ngầm)
int neighbor_water = (w_buffer[idx-1] + w_buffer[idx+1] 
                    + w_buffer[idx-CAKKHU_W] + w_buffer[idx+CAKKHU_W]) >> 2;
int root_boost = (neighbor_water >> TREE_ROOT_SHIFT) & is_tree;
new_ojas += root_boost;  // Cây mập hơn = bóng mát lớn hơn = nước bền hơn
```

**Hệ quả Trồi Sinh:**
- Mạch ngầm hình thành tự nhiên ở các vùng trũng.
- Cây Mẹ mọc lên dọc theo mạch ngầm → tạo thành **hành lang xanh** (Green Corridor).
- Kiến di chuyển dọc theo hành lang xanh vì đó là nơi có nước (Màng không vỡ) và cây (thức ăn).
- Bản đồ tự phân vùng thành: **Sa mạc** (nóng, khô, chết) và **Hành lang sông** (mát, ẩm, sống).

---

### Pha 5: BIỂN (Ocean Edges — Ectoplasm / Lò Bốc Hơi Chính)

**Nguyên lý:** 4 viền bản đồ = Biển = Ngoại chất (Ectoplasm) của Paramecium.

Biển đóng **3 vai trò đồng thời:**

1. **Lò Bốc Hơi Chính (86% hơi nước):** Biển không có cây, không có bóng mát (Shade = 0). Nắng chiếu trực tiếp → bốc hơi ở tốc độ cực đại `SOLAR_EVAP_BASE`. Đây là nguồn cung cấp hơi nước chính cho Mây → Mưa → Nước đổ vào đất liền.
2. **Cytoproct (Hậu môn tế bào):** Xác/phân bị cuốn ra biển bằng trọng lực (Advection). G tại viền bị phân hủy nhanh.
3. **Bể Đệm Nhiệt (Thermal Buffer):** Nước biển luôn đầy (255), đóng vai trò điều hòa, ngăn biến động khí hậu cực đoan.

```c
// Pha 5: Biển = Bốc hơi + Cytoproct + Buffer
int is_ocean = ...;  // Viền

// 1. Biển bốc hơi mãnh liệt → Bơm hơi nước vào Mây
int ocean_evap = SOLAR_EVAP_BASE & is_ocean;
g_cloud_reserve += ocean_evap;

// 2. Ép nước biển luôn đầy (Thermal Buffer)
w_buffer[idx] = (OCEAN_WATER_LEVEL & is_ocean) | (w_buffer[idx] & ~is_ocean);

// 3. Cytoproct: Băm nát rác (G) ngoài biển
int ocean_decomp = (g_val >> 1) & is_ocean;
```

**Hệ quả:** Biển bốc hơi → Mây → Mưa mù → Nước chảy ngược về biển mang theo rác. Vòng kín Osmosis.

---

## §4. SƠ ĐỒ TỔNG THỂ: VÒNG TUẦN HOÀN ĐẦY ĐỦ

```
                    ☁️ MÂY (Cloud Counter)
                         ↑          ↓
                    Bốc hơi      Mưa rơi
                    (Pha 1)      (Pha 2)
                         ↑          ↓
    ┌────────────────────┴──────────┴──────────────────────┐
    │  🌊 BIỂN (Viền)        BẢN ĐỒ 416×416   🌊 BIỂN    │
    │  ┌─────────────────────────────────────────────────┐ │
    │  │              ĐẤT LIỀN (Giữa)                   │ │
    │  │  🏜️ Sa mạc    🌿 Đồng cỏ    🌳 Cây Mẹ            │ │
    │  │  Bốc hơi MAX  Bốc hơi TB    Bốc hơi=0 (Bóng mát) │ │
    │  │               Cây hút G + Water → Ojas              │ │
    │  │  ════════ MẠCH NGẦM (Aquifer Veins) ════════       │ │
    │  │  Nước ngấm → Rễ cây dò → Hành Lang Xanh            │ │
    │  └────────── 💧 Sông chảy ra ──────────────────────┘ │
    │  🌊 BIỂN: Xác/Phân cuốn trôi ra đây (Cytoproct)      │
    └───────────────────────────────────────────────────────┘
                         ↑
                    Mưa ngấm đất
                    (Pha 4)
```

---

## §5. HẰNG SỐ ĐỀ XUẤT (`samsara_matrix.json`)

```json
"HYDROLOGY": {
    "SOLAR_EVAP_BASE": 4,
    "SHADE_SHIFT": 3,
    "CLOUD_RAIN_THRESHOLD": 50000,
    "RAIN_SHIFT": 3,
    "RAIN_SPREAD_SHIFT": 5,
    "TREE_G_THRESHOLD": 150,
    "TREE_WATER_MIN": 50,
    "TREE_DECOMP_SHIFT": 2,
    "TREE_WATER_DRINK": 3,
    "TREE_ROOT_SHIFT": 4
}
```

---

## §6. BẢNG ÁNH XẠ ĐƠN BÀO

| Sinh học | Citta EVO-69 |
|---|---|
| Thảm nhầy amip ăn vi khuẩn | Cỏ (Ojas Tĩnh) phân hủy G→R |
| Fruiting Body khi đói | Cây Mẹ trồi sinh khi G > ngưỡng + Water > ngưỡng |
| Stalk Cell cắm rễ đất ẩm | Cây hút `w_buffer` (Mạch ngầm) |
| Hydrotropism (dò mạch nước) | `neighbor_water` boost Ojas cây |
| Bào tử = thức ăn thế hệ sau | Ojas do cây tạo = thức ăn kiến |
| Bốc hơi → Mây → Mưa | Cloud Counter → Rain khi vượt ngưỡng |
| Rừng giữ nước (Shade) | Ojas cao → `dynamic_evap ≈ 0` |
| **Ngoại chất (Ectoplasm)** | **4 viền = Biển (Water=255)** |
| **Contractile Vacuole** | **Sông (Advection ra viền)** |
| **Cytoproct (Hậu môn)** | **G cuốn ra biển, phân hủy nhanh** |
| **Nội chất (Endoplasm)** | **Địa hình giữa (Khuôn mặt)** |

---

## §7. VỊ TRÍ PHẪU THUẬT

Tất cả logic trong `kaya_kamma_water_step()` tại `kaya/kamma/kamma_ca.c`.

| Pha | Dòng hiện tại | Thay đổi |
|---|---|---|
| Pha 1 (Bốc hơi động) | L231: `SOLAR_EVAP` tĩnh | `dynamic_evap` dựa trên `shade` |
| Pha 2 (Mây + Mưa) | L142-144: `w_mem[x] = 200` | Rain từ `cloud_reserve` |
| Pha 3 (Cây Mẹ) | L205-215: Chỉ có Cỏ | Thêm Cây Mẹ khi G vượt ngưỡng |
| Pha 4 (Mạch Ngầm) | L149-190: Advection có sẵn | Giữ nguyên |
| Pha 5 (Biển) | L247-251: Viền = 0 | Viền = `OCEAN_WATER_LEVEL` (255) |

---

## §8. INVARIANTS MỚI

- **INV-HYDRO-001 (Bảo Toàn Nước):** Tổng nước (Mặt đất + Mây + Biển) bảo toàn.
- **INV-HYDRO-002 (Anti-God-Rain):** CẤM nguồn nước tĩnh giữa bản đồ. Nước đến từ Mưa hoặc Biển.
- **INV-HYDRO-003 (Shade Causality):** Bốc hơi = f(Bóng mát). Không magic number.
- **INV-HYDRO-004 (Tree Emergence):** Cây = trạng thái pixel (G cao + Water cao), không phải entity.
- **INV-HYDRO-005 (Ectoplasm Boundary):** 4 viền bản đồ = Biển. Water luôn = 255. G bị phân hủy nhanh.
