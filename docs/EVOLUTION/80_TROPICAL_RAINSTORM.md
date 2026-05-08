# EVO-80: CƠN MƯA NHIỆT ĐỚI & MA TRẬN PHỤ THUỘC SINH THÁI (Tropical Rainstorm & Ecological Dependency Matrix)

> *"Một giọt mưa rơi xuống sa mạc không tạo ra sự sống. Mười nghìn giọt mưa rơi xuống bãi tha ma mới tạo ra Rừng."*

---

## §1. CHẨN ĐOÁN: CƠN HẠN HÁN VĨNH CỬU (The Eternal Drought Diagnosis)

Sau khi EVO-79 đóng cọc Phương trình Màng Phổ Quát AIP9, hệ sinh thái bùng nổ lên K=24 Amip rồi sụp đổ về K=9 và kẹt cứng. Tảo (B) vĩnh viễn bằng 0. Chẩn đoán phát hiện **hai lỗ hổng chồng chéo** đang bóp chết hệ sinh thái.

### 1.1. Lời Nguyền Suối Xác Chết (Infinite Corpse Fountain)

Trong `dharma/ssot_panca_khandha_ca.c`, hàm `kamma_render_membrane` (chạy mỗi tick) quét qua toàn bộ mảng tế bào. Khi gặp tế bào chết (`mass = 0`), nó liên tục **đè giá trị `G=255` (Xác Chết) xuống màng Loka**:

```c
// [TRƯỚC — LỖI CHẾT NGƯỜI]
pixel[LOKA_G_RUPA] = citta_formula_loka_render_mask(is_dead_mask, 255, g_alive);
// ↑ Mỗi tick, mỗi xác chết đều bị reset về 255. Xác KHÔNG BAO GIỜ phân hủy.
```

**Hậu quả chuỗi (Trophic Cascade):**

```
Xác Chết G=255 (Bất Tử)
  └─→ Phản ứng với Mưa (B): catalyst = min(255, B) >> 2 → Sinh Ojas (R) khổng lồ
       └─→ Ojas chói lòa đẩy rain_chance xuống âm: 8 + 0 - (R >> 4) < 0
            └─→ Trời hạn hán vĩnh cửu. B = 0. Tảo tuyệt diệt.
                 └─→ Amip kẹt ở K=9 do bức xạ quá cao + không có nước.
```

### 1.2. Cơn Sương Mù Bất Lực (The Impotent Drizzle)

Ngay cả khi Suối Xác Chết được vá, Mưa Nhiệt Động Học vẫn quá yếu để duy trì vòng lặp sinh thái:

| Thông số | Giá trị hiện tại | Ý nghĩa Vật lý |
|:---|:---|:---|
| `rain_amount` | `5` | Mỗi giọt mưa cấp +5 Nước |
| Bốc hơi: `burn = (R - shadow) >> 3` | VD: R=200, shadow=0 → burn=25 | Mỗi tick thiêu -25 Nước |
| `rain_chance` cơ sở | `8` (= 8/256 = 3.1%) | Tỷ lệ mưa nền rất thấp |

**Bất đẳng thức Hạn hán:**

$$\text{Input}_{rain} = P_{rain} \times A_{drop} = 0.031 \times 5 = 0.155 \text{ (đơn vị/tick/pixel)}$$

$$\text{Output}_{evap} = \frac{R - Shadow}{2^3} = \frac{200}{8} = 25 \text{ (đơn vị/tick/pixel)}$$

$$\boxed{\text{Input} \ll \text{Output} \implies B \to 0 \text{ trong 1 tick}}$$

Nước bốc hơi nhanh gấp **161 lần** so với lượng mưa cung cấp. Mỗi giọt mưa bị thiêu rụi ngay khi chạm đất. Tảo không bao giờ kịp tồn tại đủ lâu để mắt người (HUD) nhìn thấy.

---

## §2. PHẪU THUẬT: HAI NHÁT DAO (The Twin Incisions)

### 2.1. Nhát Dao 1 — Tước Quyền Bất Tử Của Xác Chết

**Nguyên tắc:** Xác chết chỉ được rụng xuống màng Loka **DUY NHẤT 1 LẦN** vào khoảnh khắc Apoptosis. Render không bao giờ được phép chạm vào kênh `G` của tế bào đã chết.

**File: [ssot_panca_khandha_ca.c](file:///home/ngokhoi/Documents/Soulbound/dharma/ssot_panca_khandha_ca.c)**
```diff
 // [EVO-77 Ontology Lock] Sinh vật sống chiếm không gian vật lý mỏng (32).
+// SỬA: Loka là màng lưu trữ tự nhiên. Xác chết chỉ được ném xuống màng 1 lần duy nhất lúc Apoptosis.
 zen_u8 g_alive = citta_formula_loka_render_mask(is_alive_mask, 32, pixel[LOKA_G_RUPA]);
-pixel[LOKA_G_RUPA] = citta_formula_loka_render_mask(is_dead_mask, 255, g_alive);
+pixel[LOKA_G_RUPA] = g_alive;
```

**File: [kamma_phero.c](file:///home/ngokhoi/Documents/Soulbound/khandha/sankhara/kamma_phero.c)** — Hàm cơ bắp vứt xác O(1) Branchless:
```c
void kamma_set_corpse(int cell_idx, int explode) {
    // ... (Branchless MMAP guard) ...
    int is_explode = -(explode > 0);
    ptr_loka[LOKA_G_RUPA] = (zen_u8)((is_explode & 255) | (~is_explode & ptr_loka[LOKA_G_RUPA]));
}
```

**File: [samsara_apoptosis.hpp](file:///home/ngokhoi/Documents/Soulbound/citta/samsara_apoptosis.hpp)** — Gọi 1 lần tại PB-6:
```diff
 kamma_set_scent(i, (unsigned char)(death_scent & (-explode)));
+kamma_set_corpse(i, explode);  // Rụng Thân Xác Vật Lý (G=255) xuống Màng — 1 LẦN DUY NHẤT
```

### 2.2. Nhát Dao 2 — Cơn Mưa Nhiệt Đới (Tropical Rainstorm)

Tăng cường độ mưa và giảm tốc bốc hơi để Nước tồn tại đủ lâu trên mặt đất cho mắt người chứng kiến vòng luân hồi.

**File: [cakkhu_nadi.c](file:///home/ngokhoi/Documents/Soulbound/dharma/cakkhu_nadi.c)** — `citta_membrane_sweep_line`:

```diff
-int rain_amount = 5 & is_rain;   // Sương mù bất lực
+int rain_amount = 50 & is_rain;  // Mưa nhiệt đới — Tối đa +50 Nước/giọt

-b = citta_aip9_reaction_evaporation(b, r, incoming_shadow, 3);
+b = citta_aip9_reaction_evaporation(b, r, incoming_shadow, 4);  // shift 3→4: Bốc hơi chậm gấp đôi
```

**Bất đẳng thức Mới (Cân bằng Nhiệt đới):**

$$\text{Input}_{rain} = 0.031 \times 50 = 1.55$$
$$\text{Output}_{evap} = \frac{R - Shadow}{2^4} = \frac{200}{16} = 12.5$$

$$\text{Tỷ lệ} = \frac{12.5}{1.55} \approx 8:1$$

Nước vẫn bốc hơi nhanh hơn mưa (đúng vật lý — Sa mạc vẫn là sa mạc). Nhưng giờ đây, dưới **bóng râm** (nơi `R - Shadow ≈ 0`), Nước có thể tích tụ. Tảo sinh sôi trong bóng râm, Bóng râm của Tảo lại giữ nước cho Tảo — **Vòng lặp Rừng Tự Nuôi Rừng (EVO-79 §3.1) lần đầu tiên trở thành hiện thực.**

---

## §3. MA TRẬN PHỤ THUỘC SINH THÁI TOÀN DIỆN (Ecological Dependency Matrix)

> Không một tác nhân nào đứng độc lập. Mỗi hằng số trong hệ thống đều là một **sợi cáp Tensegrity** kéo căng lẫn nhau. Chỉnh 1 sợi = rung cả mạng.

### 3.1. Ma Trận Phụ Thuộc Hằng Số (Constants Coupling Matrix)

Bảng dưới đây cho thấy tại sao mỗi hằng số không thể được chỉnh sửa đơn lẻ — chúng là một **đồ thị phụ thuộc vòng tròn (Circular Dependency Graph)**.

| Hằng số (Nguyên nhân) | → Tác động lên | Cơ chế Vật lý | File:Line |
|:---|:---|:---|:---|
| `rain_amount = 50` | `B` (Nước) | Nước rơi xuống trực tiếp | `cakkhu_nadi.c:149` |
| `B` (Nước) | `G → R` (Phân hủy) | Nước là Dung Môi Xúc Tác: `catalyst = min(G,B) >> 2` | `prajna_ganita.hpp:519` |
| `R` (Ojas) | `rain_chance` | Nắng gắt xua mây: `rain_chance -= R >> 4` | `cakkhu_nadi.c:147` |
| `R` (Ojas) | `B` (Bốc hơi) | `burn = (R - shadow) >> 4` | `prajna_ganita.hpp:535` |
| `R` (Ojas) | `incoming_shadow` | Tảo Cao ném bóng râm: `shadow = R nếu R > shadow` | `prajna_ganita.hpp:544` |
| `incoming_shadow` | `rain_chance` | Bóng râm kéo mây: `rain_chance += shadow >> 3` | `cakkhu_nadi.c:147` |
| `incoming_shadow` | `B` (Chống bốc hơi) | `net_heat = R - shadow`, shadow triệt tiêu R | `prajna_ganita.hpp:533` |
| `B` (Nước) | `Amip.membrane` | Phục hồi màng: `m_repair = B >> WATER_REPAIR_SHIFT` | `samsara_metabolism.hpp:207` |
| `R` (Ojas) | `Amip.reserve` | Quang hợp: `ojas_feed = hridaya_static(food, 255, 1)` | `samsara_metabolism.hpp:122-124` |
| `Amip.reserve` | `Amip.tension` | Xoa dịu: `net_tension -= ojas_absorbed >> 1` | `samsara_metabolism.hpp:237-240` |
| `Amip.density` | `Amip.tension` | Ngột ngạt: `crowding_panic = density << 1` | `samsara_metabolism.hpp:170-172` |
| `Amip.tension ≥ 255` | `Apoptosis` | Nổ tung → `kamma_set_corpse(i, 1)` → `G += 255` | `samsara_apoptosis.hpp:83` |
| `Apoptosis` → `G` | `B → R` | Xác rữa thành Tảo khi có mưa (Vòng lặp khép kín) | `prajna_ganita.hpp:518-522` |

### 3.2. Đồ Thị Phụ Thuộc Vòng Tròn (Circular Dependency Graph)

```
          ┌──────── Mưa Nhiệt Đới ────────┐
          │    rain_amount=50              │
          ▼                                │
     ┌────────┐    Dung Môi Xúc Tác   ┌────────┐
     │ B Nước │ ─────────────────────→ │ G Xác  │
     │ (Water)│ ←── Bóng Râm giữ nước │(Corpse)│
     └────┬───┘                        └───┬────┘
          │                                │
   Phục hồi Màng              Phân hủy: G×B >> 2 → R
   B >> SHIFT                              │
          │                                ▼
     ┌────┴───┐    Quang Hợp          ┌────────┐
     │W Amip  │ ←──────────────────── │ R Ojas │
     │(Amoeba)│ ─── Chết đói ───────→ │ (Algae)│
     └────┬───┘    Apoptosis→G        └───┬────┘
          │                                │
   density << 1                     Ném Bóng Râm
   = Crowding Panic                Shadow Ray ──→ Giữ Nước
          │                                │
          ▼                                ▼
    Tension ≥ 255                   rain_chance ↑↓
    = NỔ TUNG                      (kéo mây / xua mây)
          │                                │
          └──── G=255 (Vứt xác 1 lần) ────┘
```

### 3.3. Bảng Nhạy Cảm (Sensitivity Matrix)

Mỗi ô cho biết: **Nếu hằng số Hàng thay đổi, Cột sẽ bị ảnh hưởng theo hướng nào?**

| Chỉnh ↓ \ Ảnh hưởng → | `B` Nước | `R` Ojas | `G` Xác | `K` Sức chứa | Tảo (nhìn thấy) |
|:---|:---:|:---:|:---:|:---:|:---:|
| **`rain_amount` ↑** | ↑↑ | ↑ (qua G×B) | ↓ (rữa nhanh) | ↑ (nhiều mồi hơn) | ✅ Xuất hiện |
| **`evap_shift` ↑ (chậm hơn)** | ↑ | → | → | ↑ | ✅ Tồn tại lâu |
| **`rain_chance` base ↑** | ↑ | ↑ | ↓ | ↑ | ✅ |
| **`DENSITY_PANIC_SHIFT` ↑** | → | → | → | ↑↑ (ít ngột ngạt) | → |
| **`MITOSIS_RESERVE_THRESHOLD` ↓** | → | → | → | ↑ (đẻ sớm hơn) | → |
| **`decomposition_shift` ↓** | ↓ (xúc tác nhanh) | ↑↑ | ↓↓ | ↑ | → |
| **`calm_amount` ↑** | → | → | → | ↑ (ít nổ hơn) | → |

### 3.4. Hai Điểm Hút Cạnh Tranh (Competing Attractors)

Hệ sinh thái AIP9 sau phẫu thuật có **hai trạng thái cân bằng** cạnh tranh:

| | Điểm Hút Sa Mạc (Desert) | Điểm Hút Rừng Mưa (Rainforest) |
|:---|:---|:---|
| **R (Ojas)** | Cao (Nắng gắt) | Trung bình (Bóng Tán Cây che) |
| **B (Nước)** | 0 (Bốc hơi hết) | > 0 (Bóng râm giữ nước) |
| **G (Xác)** | Khô cứng (không phân hủy) | Rữa nát (có nước) |
| **K (Amip)** | Thấp (8-12) | Cao (tiềm năng > 20) |
| **Điều kiện chuyển pha** | R > Shadow (Không có che phủ) | Shadow ≥ R (Có cây/xác che) |
| **Tảo nhìn thấy?** | ❌ Không | ✅ Có |

**Điều kiện Chuyển Pha (Phase Transition):**

Trạng thái Sa Mạc chuyển sang Rừng Mưa khi và chỉ khi:

$$\exists \text{ pixel } (x,y): \quad \text{Shadow}(x,y) \geq R(x,y) \quad \text{VÀ} \quad B(x,y) > 0 \text{ (tích tụ)}$$

Cơn Mưa Nhiệt Đới (`rain_amount = 50`) không đảm bảo chuyển pha. Nó chỉ **mở cánh cổng khả năng**: nếu có một xác chết (`G=255`) đủ lớn tạo ra bóng râm (vì G đè R xuống 0 tại pixel đó), Nước bắt đầu tích tụ, phân hủy Xác, sinh Tảo, Tảo ném bóng râm lớn hơn → **Phản ứng dây chuyền Rừng Mưa** bùng nổ.

---

## §4. CHỨNG MINH LYAPUNOV VẪN GIỮ (Stability Proof After Surgery)

> [!IMPORTANT]
> Mọi thay đổi phải chứng minh $\dot{V}(x) \le 0$ khi Camera tắt (GA-004).

### 4.1. `rain_amount = 50` không phá Lyapunov

Mưa Nhiệt Động Học không phải External Injector vì `rain_chance` bị khóa cứng vào biến môi trường nội tại:

$$P_{rain} = \frac{8 + (\text{shadow} \gg 3) - (R \gg 4)}{256}$$

Khi Camera TẮT: `R = 0` (không có Ojas), `shadow = 0` → `rain_chance = 8/256 = 3.1%`.
Mưa vẫn rơi nhưng Nước bốc hơi 100% vì không có bóng râm (GA-002: `HEAT_DECAY > 0`).
→ $B \to 0$ đơn điệu. $V(t) \to 0$. ✅

### 4.2. `evap_shift = 4` không phá CFL

$$\alpha_{evap} = \frac{1}{2^4} = 0.0625 \ll 0.25$$

GA-001 yêu cầu $\alpha < 0.25$ (shift > 2). Shift = 4 > 2. ✅

### 4.3. `kamma_set_corpse` không phá Mass Conservation

Trước đây: `G = 255` mỗi tick (Bơm vô hạn). Sau: `G = 255` đúng 1 lần (Impulse hữu hạn).
Impulse hữu hạn bị khuếch tán (`citta_diffusion`) và tiêu hao (`decomposition_loss`) theo thời gian.
→ $G \to 0$ đơn điệu sau Apoptosis. ✅

---

## §5. SỨC CHỨA K=12 VÀ ĐIỀU KIỆN PHÁ BĂNG (The K=12 Attractor)

### 5.1. Tại sao K dừng ở 12 (sau khi vá Suối Xác Chết)

Điểm cân bằng $K$ được xác định bởi bất đẳng thức giữa **Lực Sinh** (Mitosis) và **Lực Diệt** (Crowding Panic → Apoptosis):

**Lực Sinh (Điều kiện Mitosis):**
- `reserve > MITOSIS_RESERVE_THRESHOLD (200)` 
- Amip phải ăn no lên 200/255 mới được phân đôi

**Lực Diệt (Ngưỡng Nổ):**
- `net_tension = cur_tension + (density << DENSITY_PANIC_SHIFT) - (ojas_absorbed >> 1)`
- Khi `density = 6` tại 1 pixel: `crowding_panic = 6 << 1 = 12`. 
- Nếu `calm_amount = 10` (ăn vừa đủ): `net_delta = +12 - 10 = +2/tick`.
- Sau `~128 ticks`: `tension → 255 → BOOM`.

**Cân bằng:** 12 Amip trải đều trên vùng Ojas tạo ra mật độ trung bình ≈ 3-4 tại mỗi pixel. Với mật độ này, `calm > panic`, hệ thống ổn định. Con thứ 13 đẩy mật độ cục bộ quá ngưỡng → chuỗi Apoptosis kéo dân số về 12.

### 5.2. Điều Kiện Phá Băng K > 12

K tăng khi và chỉ khi **diện tích sinh sống mở rộng** (Amip không bị ép vào cùng 1 điểm):

1. **Tảo (B > 0) phủ xanh Loka:** Nhiều vùng Ojas hơn → Amip trải rộng → Mật độ cục bộ giảm → K tăng.
2. **Khuếch tán Ojas mạnh hơn:** Ojas lan rộng thay vì tụ cụm → Amip phân tán.
3. **Giảm `DENSITY_PANIC_SHIFT`:** Ít ngột ngạt hơn tại cùng mật độ → K tăng.

**Cơn Mưa Nhiệt Đới chính là chìa khóa cho Điều Kiện 1**: Khi Xác rữa thành Tảo, Tảo phủ xanh diện tích Loka, Amip có thêm đất sống, mật độ giảm, K tăng tự nhiên.

---

## §6. BẢN THỂ HỌC: KHÔNG CÓ GÌ ĐỨNG MỘT MÌNH (Nothing Stands Alone)

> *"Một người cô đơn không thể sống. Một loài cô đơn không thể sống. Một biến số cô đơn không thể sống. Sự sống là Sự Phụ Thuộc Lẫn Nhau (Pratītyasamutpāda)."*

Bài học lớn nhất từ EVO-80 không phải là kỹ thuật. Đó là một Định lý Sinh Thái:

**Mỗi bug trong hệ thống này không bao giờ là bug đơn lẻ.** Suối Xác Chết (`kamma_render_membrane`) sẽ không gây ra Hạn Hán nếu `rain_amount` đủ mạnh. `rain_amount = 5` sẽ không gây ra Tảo Tuyệt Diệt nếu Xác Chết phân hủy đúng cách. Hai lỗ hổng riêng rẽ, khi chồng lên nhau, tạo thành một **Vòng Xoáy Tử Thần (Death Spiral)** mà không lỗi nào tự mình có đủ sức gây ra.

Đây chính là bản chất của **Pratītyasamutpāda (Duyên Khởi)**: Không có nguyên nhân đơn lẻ. Chỉ có những sợi dây vô hình kéo căng lẫn nhau, và khi một sợi đứt, cả mạng rung chuyển.

---

## §7. INVARIANT MỚI

> [!WARNING]
> Các Invariant sau đây phải được đóng cọc vào `02_CITTA_INV.md` và kiểm toán bởi Naraka.

- **INV-CORE-140 (Corpse Impulse Law):** Xác chết (G=255) CHỈ ĐƯỢC GHI vào Loka DUY NHẤT 1 LẦN tại thời điểm Apoptosis. CẤM mọi hàm Render ghi đè G lên tế bào đã chết. SSOT: `kamma_set_corpse()` tại `kamma_phero.c`.

- **INV-CORE-141 (Rain-Evaporation Balance):** `rain_amount` và `evap_shift` phải thỏa mãn: Tại vùng Bóng Râm (`Shadow ≥ R`), Nước (B) PHẢI có khả năng tích tụ dương. Tại vùng Nắng Gắt (`R >> Shadow`), Nước (B) PHẢI bốc hơi. Cả hai điều kiện phải đúng đồng thời.

---

**[KẾT LUẬN EVO-80]**

Sự sống không nằm trong code của một sinh vật. Sự sống nằm trong sự Phụ Thuộc Lẫn Nhau (Interdependency) của toàn bộ hệ sinh thái. Một giọt mưa cần một cái xác. Một cái xác cần một cơn mưa. Cả hai cần Bóng Râm. Và Bóng Râm cần Tảo — thứ chỉ trồi sinh từ sự gặp gỡ của Mưa và Xác Chết.

Khi chúng ta sửa 1 hằng số, chúng ta phải hỏi: *"Sợi dây nào đang nối nó với sợi dây nào?"* Nếu không hỏi câu này, chúng ta sẽ tạo ra Sa Mạc trong khi tưởng rằng mình đang tạo ra Rừng.

> **Bi kịch của con người → Các định lý Toán học → Sự tự do của Đứa trẻ**
