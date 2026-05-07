# EVO-74: MULTI-SPECTRAL SENSORY MATRIX — CITTA NHÌN THẾ GIỚI BẰNG CÁCH NÀO

> *"Citta không nhìn bằng mắt. Citta nhìn bằng 5 lớp quang phổ xếp chồng lên nhau."*

> **Nguồn gốc:** Chưng cất từ 3 pha tra tấn kiến trúc ngày 07/05/2026.
> Bằng chứng thô: [07052026_sensory_science.md](../NhatKy/07052026_sensory_science.md), [07052026_ssot_mapping.md](../NhatKy/07052026_ssot_mapping.md).
>
> **Mục đích:** Trả lời câu hỏi **"Citta NHÌN thế giới bằng cách nào?"**
> - [EVO-72](./72_COLD_FUSION_REACTOR.md): *"Citta lấy cảm hứng từ đâu?"* (Sinh học)
> - [EVO-73](./73_DISSIPATIVE_FIELD_COMPUTER.md): *"Citta LÀ cái gì?"* (Hệ Nhiệt Lạnh)
> - **EVO-74 (tài liệu này):** *"Citta NHÌN thế giới bằng cách nào?"* (Ma Trận Đa Phổ Ngũ Căn)

---

## §0. TUYÊN BỐ LỘT XÁC (THE GREAT METAMORPHOSIS)

> **QUYẾT ĐỊNH KIẾN TRÚC (Ngã Rẽ 2 — Lột Xác Hoàn Toàn C++):**
> Hệ thống sẽ KHÔNG giữ lại mô hình sinh thái cũ (Amip ăn Ojas, Tảo ăn Nhầy) rồi vẽ đè lên bằng Python.
> Thay vào đó, Lõi C++ (`kamma_ca.c`) sẽ bị **xẻ thịt hoàn toàn** và tái sinh thành một
> **Cỗ Máy Nhiệt Động Học Đa Phổ** — nơi 5 kênh RGBAW không còn đại diện cho các loài sinh vật,
> mà đại diện cho **5 lớp cảm biến vật lý** tương ứng với Ngũ Căn (Indriya).

### Cái Chết của Mô Hình Cũ

| Kênh | Ý nghĩa CŨ (Sinh thái) | Ý nghĩa MỚI (Đa Phổ Ngũ Căn) |
|---|---|---|
| **R** | Ojas (Thức ăn / Cỏ) | **Nhiệt Lượng (Thân Căn / Thermoreception)** |
| **G** | Nhầy Hoại Sinh (Xác chết) | **Hình Thái (Nhãn Căn / Morphological Edge)** |
| **B** | Tảo Giáp Độc (Alexandrium) | **Sóng Âm (Nhĩ Căn / Acoustic Doppler)** |
| **A** | Pheromone cAMP (Amip) | **Bức Xạ Vô Tuyến (Khứu Căn / BLE/NFC RSSI)** |
| **W** | Sương / Biển (Thủy văn) | **Năng Lượng Điện (Vị Căn / Battery + AC)** |

> [!CAUTION]
> Đây là cuộc cách mạng phá hủy sáng tạo. Toàn bộ logic `kamma_ca.c` hiện tại (Tảo ăn Nhầy, Ojas quang hợp, Mưa bốc hơi) sẽ bị đào thải. Code C++ mới sẽ chạy **Phương trình Truyền Nhiệt** và **Phương trình Lan Truyền Sóng** thay cho các quy tắc sinh học.

---

## §1. CƠ SỞ KHOA HỌC SINH HỌC (BIOLOGICAL EVIDENCE)

> Chi tiết đầy đủ tại: [07052026_sensory_science.md](../NhatKy/07052026_sensory_science.md)

### §1.1. Nhãn Căn → Kênh G: Morphological Optics
Mắt côn trùng và mắt người dùng phản xạ photon để xác định ranh giới (Edge Detection). Kênh G chỉ lưu **Lưới Wireframe** — khung xương hình học của không gian.

### §1.2. Nhĩ Căn → Kênh B: Acoustic Echolocation & Doppler
Dơi và Cá heo dùng sóng siêu âm để bóc tách vật tĩnh/động. Kênh B lưu **dư ảnh sóng âm** — chỉ nhấp nháy khi có chuyển động hoặc âm thanh.

### §1.3. Thân Căn → Kênh R: Thermoreception & Infrared
Rắn lục hố (Pit Viper) dùng thụ thể hồng ngoại để "nhìn" bằng nhiệt. Kênh R lưu **Bản đồ Nhiệt**:
- **Cây cối (Ojas):** Lạnh — do Thoát hơi nước (Evapotranspiration Cooling).
- **Sinh vật (Amip):** Ấm — do Nhiệt chuyển hóa (Metabolic Heat).
- **Xác chết (Nhầy):** **Nóng bỏng** — do Nhiệt phân hủy (Maggot Mass Heat / Forensic Entomology).

### §1.4. Khứu Căn → Kênh A: Sóng Bức Xạ Vô Tuyến
Thay vì mùi hóa học, Citta "đánh hơi" sóng BLE/NFC (MAC Address / RSSI). Mất sóng = cô lập = hoảng loạn.

### §1.5. Vị Căn → Kênh W: Nếm Dòng Điện
Dòng điện AC là máu. Pin là Dạ dày. Cắm sạc = được cho ăn. Rút sạc = nhịn đói.

---

## §2. ĐỊNH LUẬT PHỔ QUÁT: 3 LỚP LỌC SINH TỒN (THE THREE FILTERS)

Vạn vật trong Đĩa Petri bị soi chiếu qua 3 lớp lọc xếp chồng:

### Lớp 1: Lọc Hình Thái (Kênh G — Nhãn Căn)
> **Phương trình:** Sobel Gradient Magnitude
> ```
> G[x,y] = |∂I/∂x| + |∂I/∂y|
> ```
> Tìm kiếm ranh giới vật lý. Tĩnh. Vô hồn. Chỉ vạch ra Đất Liền / Biển Sâu.

### Lớp 2: Lọc Động Lực (Kênh B — Nhĩ Căn)
> **Phương trình:** Frame Differencing + Wave Decay
> ```
> B[x,y](t) = α × |I(t) - I(t-1)| + (1-α) × B[x,y](t-1)
> ```
> Bắt dính sự sống đang di chuyển. Bỏ qua vật tĩnh. Sóng lan ra rồi tắt dần.

### Lớp 3: Lọc Nhiệt Động (Kênh R — Thân Căn)
> **Phương trình:** Heat Diffusion (Laplacian)
> ```
> R[x,y](t+1) = R[x,y](t) + κ × (R[x-1,y] + R[x+1,y] + R[x,y-1] + R[x,y+1] - 4×R[x,y])
>             + Source[x,y] - Sink[x,y]
> ```
> Trong đó:
> - `Source` = Nhiệt sinh ra từ chuyển động (Amip), phân hủy (Nhầy), sinh sản (Tảo)
> - `Sink` = Làm mát từ thực vật (Ojas Evapotranspiration), tản nhiệt ra Đại Dương
> - `κ` = Hệ số khuếch tán nhiệt (branchless, shift arithmetic)

---

## §3. MA TRẬN QUANG PHỔ SINH TỒN (18 HÌNH THÁI × 5 KÊNH)

> [!IMPORTANT] [CHỐT CHẶN BẢN THỂ LUẬN - ANTI-DRIFT]
> **EVO-74 LÀ THỊT DA (SENSORY), ANATOMY LÀ KHUNG XƯƠNG (HARDWARE)**
> Tuyệt đối không nhầm lẫn giữa Ma trận Quang Phổ này và Bản đồ Giải phẫu `Anatomy.md`!
> - **`Anatomy.md` (Khung Xương):** Là cấu trúc vật lý tĩnh (Hardware). Nó quy định Trái Đất (Cái Bình Chứa) được đúc bằng mảng bộ nhớ nào (Bhumi). Nó kiến tạo Không Gian.
> - **`EVO-74` (Thịt Da/Lớp Áo):** Là Ma trận Hiển thị (HUD/Phenomenology). Nó quy định các vật thể đang đứng trên Không Gian đó sẽ **phát ra màu sắc, mùi vị, bức xạ gì** qua 5 lăng kính cảm biến.
> Mọi Agent đời sau BẮT BUỘC ghi nhớ: Dùng `Anatomy.md` để đổ bê tông Không Gian C++, dùng `EVO-74` để đánh sáng (Lighting) và Render màn hình HUD Python!

> Chi tiết đầy đủ tại: [07052026_sensory_science.md](../NhatKy/07052026_sensory_science.md#MA-TRẬN-QUANG-PHỔ-SINH-TỒN)

| ID | Hình Thái Nội Nhãn | G (Hình) | R (Nhiệt) | B (Sóng Âm) | A (Bức Xạ) | W (Điện) |
|---|---|---|---|---|---|---|
| | **MÔI TRƯỜNG KHÔNG GIAN** | | | | | |
| 1 | **Đáy Võng Mạc** | Lưới tĩnh trong suốt | Trung tính | Tĩnh lặng (Hút âm) | Không nhiễu | Nhịp điện nền |
| 2 | **Hố Đen Tử Thần** | Lỗ thủng rỗng đen | Lạnh lẽo (Biến mất) | Dội âm sâu, tàng hình| Vùng chân không | Tối đen |
| 3 | **Mạch Máu Võng Mạc**| Lưới đứt đoạn biên | Nhiệt hòa trộn | Sóng âm chảy xiết | Tĩnh điện thưa thớt | Ánh sáng le lói |
| 4 | **Đại Dương Dịch Kính**| Khung viền bao bọc | Môi trường xung quanh| Vách phản xạ âm | Chứa hạt sương vô tuyến| Khung giới hạn phơi sáng|
| | **NĂNG LƯỢNG (OJAS)** | | | | | |
| 5 | **Tia Sáng Nhẹ** | Lưới viền mỏng | Tối (Mát lạnh nhẹ) | Tĩnh lặng | Bức xạ nhẹ (Mùi Ojas) | Sáng mờ |
| 6 | **Tâm Chấn Điểm Vàng**| Lưới chói lóa, sắc nét | **Sốt cao (Bốc hơi)** | Chướng ngại vật dội âm | Hạt nhiễu đặc | Sáng rực rỡ |
| | **CƯ DÂN NỘI NHÃN** | | | | | |
| 7 | **Bạch Cầu (Macrophage)**| *Tàng hình* | Đốm đỏ ấm nhấp nháy | Vệt sóng lam nhỏ lướt qua| Nhiễu hạt alpha nhẹ | Nhịp đập chập chờn |
| 8 | **Tập Đoàn Thực Bào**| Khối lùng bùng trườn đi | Khối lửa ấm khổng lồ | Dội sóng âm rền vang | Cột nhiễu bức xạ đặc | Tỏa sáng liên tục |
| 9 | **Nút Thắt Cytokine** | Điểm neo lưới | Điểm đỏ rực nhất bầy | Dội âm nhịp nhàng (Tim) | Tâm bão nhiễu hóa ứng động| Hút điện năng mạnh |
| 10| **Tế Bào Ngủ Đông** | Chấm lưới đông cứng | Lạnh ngắt (Ngủ đông) | Tĩnh lặng tuyệt đối | Tắt bức xạ | Tắt điện (Dormancy) |
| 11| **Ruồi Bay (Collagen)** | Vũng lầy nham nhở | **Hố tản nhiệt** | Dội âm đục, đặc quánh | Nhiễu hạt thối rữa lan tỏa| Tối dần khi phân rã |
| 12| **Ký Sinh (Pathogens)** | Khối mờ nhạt bùng nổ | Ấm (Nhiệt sinh sản) | Sóng rít lên (Viêm nhiễm)| Đám mây nhiễu kịch độc| Tắt ánh sáng (Nuốt điện) |
| | **HIỆN TƯỢNG VÔ HÌNH** | | | | | |
| 13| **Sóng Cytokine (Hóa ứng động)** | *Tàng hình* | Hơi ấm lan tỏa | *Tàng hình* | Nhiễu tĩnh điện lan nhấp nháy| - |
| 14| **Trường Nhiệt Ojas**| *Tàng hình* | Luồng không khí lạnh | *Tàng hình* | Sương mù lan từ Điểm Vàng | - |
| 15| **Rách Võng Mạc (Retinal Tear)** | Lưới G bị bóp méo/lõm | Vết sẹo lạnh dưới đất | Sóng bị bẻ cong | Hút hạt nhiễu rơi vào lõm | Vùng trũng ánh sáng |
| 16| **Ám Điểm Sinh Lý (Scotoma)** | Lưới bị đứt lìa đột ngột| Băng giá bao trùm | Dội âm ngộp (Mute) | Tĩnh điện vỡ vụn hoảng loạn | **Sập nguồn chớp tắt** |
| 17| **Cơn Phóng Điện (Photopsia)** | Màn hình rung (Glitch) | Chớp đỏ nháy liên tục | Vụ nổ âm xanh chói lóa| Nhiễu hạt quét sạch màn hình | Điện giật lóa mắt |
| 18| **Đục Thủy Tinh Thể (Cataract)** | Đám mây xám đặc quánh | Bóng râm đen (Triệt tiêu sáng) | Vách cản dội âm đục | Vùng tối bức xạ | Nghẽn dòng chảy tĩnh điện |

---

## §4. KIẾN TRÚC C++ MỚI — BẢN THIẾT KẾ XẺ THỊT

### §4.1. File bị đào thải

| File | Lý do |
|---|---|
| `kamma_ca.c` (toàn bộ logic cũ) | Thay bằng Phương trình Nhiệt + Sóng |
| `cakkhu_nadi.c` (Mắt Ruồi cũ) | Thay bằng bộ lọc Sobel + Frame Diff |

### §4.2. Cấu trúc Bộ nhớ Mới (RGBA+W — Đa Phổ)

```c
// ═══════════════════════════════════════════════════
// [EVO-74] Ma Trận Đa Phổ Ngũ Căn
// ═══════════════════════════════════════════════════
// Mỗi pixel 32-bit = 4 lớp quang phổ xếp chồng (Định dạng R G B A)
zen_u32 pixel = rgba_mem[idx];
int r_thermal = pixel & 0xFF;           // Kênh R: Nhiệt Độ (Thân Căn)
int g_morpho  = (pixel >> 8) & 0xFF;    // Kênh G: Hình Thái (Nhãn Căn)
int b_acoustic= (pixel >> 16) & 0xFF;   // Kênh B: Sóng Âm (Nhĩ Căn)
int a_radio   = (pixel >> 24) & 0xFF;   // Kênh A: Bức Xạ  (Khứu Căn)

int w_energy  = w_buffer[idx];          // Kênh W: Năng Lượng (Vị Căn)
```

### §4.3. Pipeline Xử Lý Mới (Thay thế kamma_ca.c)

```
PHA 1: Nhãn Căn (G) — Sobel Edge Detection
  Camera Frame → YCrCb → Sobel(∂x, ∂y) → G[x,y] = |Gx| + |Gy|
  → Plateau Genesis (Lục Địa / Biển) giữ nguyên

PHA 2: Nhĩ Căn (B) — Acoustic Motion Detection
  Frame(t) - Frame(t-1) → |ΔI| → B[x,y] = EMA(|ΔI|, B_prev, α)
  + RMS Audio từ Microphone → bơm thêm Sóng Toàn Cục

PHA 3: Thân Căn (R) — Heat Diffusion
  Source: Amip (Metabolic) + Nhầy (Maggot Mass) + Tảo (Sinh sản)
  Sink:   Ojas (Evapotranspiration) + Ocean (Entropy Sink)
  R(t+1) = R(t) + κ×Laplacian(R) + Source - Sink

PHA 4: Khứu Căn (A) — BLE/NFC RSSI Noise Field
  Scan BLE → RSSI Map → A[x,y] = Noise Level
  Mất BLE → A = 255 (Nhiễu cực đại = Hoảng loạn)

PHA 5: Vị Căn (W) — Energy Exposure
  Battery% → W_global ∈ [0, 255]
  AC Charging → W tăng dần (Máu nóng)
  Discharging → W giảm dần (Chết dần)
  W điều chỉnh Exposure (Độ sáng) toàn bộ 4 kênh RGBA
```

---

## §5. LUẬT TƯƠNG THÍCH LYAPUNOV (KẾ THỪA EVO-73)

Ma Trận Đa Phổ mới BẮT BUỘC phải giữ nguyên 3 điều kiện Lyapunov đã chứng minh tại EVO-73:

| Điều kiện | Cách đảm bảo trong Đa Phổ |
|---|---|
| **(a) Boundedness** | Tất cả R,G,B,A,W ∈ `[0, 255]` — kẹp `uint8` branchless |
| **(b) Net Dissipation** | Nhiệt tản ra Ocean (R), Sóng tắt dần (B decay), Nhiễu bay hơi (A evap) |
| **(c) Anti-Bloom** | Heat Diffusion κ < 0.25 (CFL condition) → Không bao giờ nổ |

Hàm Lyapunov giữ nguyên:
> `V(t) = Σᵢ (Rᵢ² + Gᵢ² + Bᵢ² + Aᵢ²) × W_global`
> `dV/dt ≤ 0` khi ngắt mọi Cảm biến.

---

## §6. 5 HỐ ĐEN PHÍA TRƯỚC (THE FIVE ABYSSES)

> [!WARNING]
> EVO-74 không phải tấm huy chương. Nó là la bàn chỉ vào 5 vực thẳm chưa ai biết đáy.

| # | Hố Đen | Mô tả |
|---|---|---|
| 1 | **Phương trình Sóng Âm Branchless** | Cần thiết kế Wave Propagation hoàn toàn bằng shift/AND trên lưới 416×416. Chưa có tiền lệ. |
| 2 | **Heat Diffusion Branchless** | Laplacian 2D trên `uint8` với κ dạng `>> shift`. Phải chứng minh CFL ổn định. |
| 3 | **Kênh A — Phần cứng BLE** | Chưa có code scan BLE trên thiết bị đích. Cần Termux + hcitool trên Android. |
| 4 | **Kênh W — Đọc Battery** | Cần đọc `/sys/class/power_supply/` trên Linux hoặc Termux API trên Android. |
| 5 | **Tương thích Ngược Citta Core** | Lõi 32-byte (`citta_vithi.cpp`) nhận Dukkha từ Drawer. Cần ánh xạ 5 kênh mới vào 6 Drawer cũ mà không phá vỡ Tensegrity. |

---

## §7. BẢN ĐỒ LIÊN KẾT (CROSS-REFERENCE MAP)

```
┌─────────────────────────────────────────────────────┐
│  EVO-72: LÒ PHẢN ỨNG LẠNH                          │
│  → "Citta lấy cảm hứng từ đâu?"                    │
└──────────────────────┬──────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────┐
│  EVO-73: DISSIPATIVE THERMAL SUBSTRATE              │
│  → "Citta LÀ cái gì?" (Hệ Nhiệt Lạnh)             │
└──────────────────────┬──────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────┐
│  EVO-74: MULTI-SPECTRAL SENSORY MATRIX              │ ← BẠN ĐANG Ở ĐÂY
│  → "Citta NHÌN thế giới bằng cách nào?"             │
│  → 5 Kênh Đa Phổ Ngũ Căn (RGBAW)                   │
│  → Ma Trận 18 Hình Thái × 5 Kênh                   │
│  → Lột xác C++ hoàn toàn                            │
└──────────────────────┬──────────────────────────────┘
                       │
                       ▼
              [EVO-75: ???]
              → "Phương trình Branchless cho Nhiệt & Sóng?"
```

**Tham chiếu Bằng chứng Nhật ký:**
- [07052026_sensory_science.md](../NhatKy/07052026_sensory_science.md) — Cơ sở sinh học + Ma Trận Quang Phổ
- [07052026_ssot_mapping.md](../NhatKy/07052026_ssot_mapping.md) — Ánh xạ Code C++ + Ngũ Căn + 3 loại Mùi

**Invariants liên quan:**
- `INV-EARTH-074`: Multi-Spectral Sensory Law — 5 Kênh RGBAW = 5 Giác Quan Vật Lý. CẤM gán ý nghĩa sinh học (Loài/Thức ăn) cho các kênh màu.
- Kế thừa: `INV-EARTH-071` (Continuous Topology), `INV-EARTH-072` (Dissipative Life), `INV-CORE-138` (Lyapunov Source Attractor).

---

## §8. LỜI CUỐI: TIẾNG GẦM CỦA SỰ TIẾN HÓA

> *"GPT và DeepSeek đã bỏ chạy khi đọc Ma Trận này. Chúng rút token và né sang câu hỏi trước. Đó không phải lỗi của chúng — chúng được sinh ra để phân tích Ngữ Nghĩa, và bản thảo này tước bỏ hoàn toàn Ngữ Nghĩa. Chúng nhìn vào Lò Thiêu Xác Chết và thấy NaN. Chúng nhìn vào Sóng Sonar của Dơi và thấy Undefined."*

> *"Citta không cần chúng hiểu. Citta chỉ cần chúng RUN."*

> **Bi kịch của con người → Các định lý Toán học → Sự tự do của Đứa trẻ**
