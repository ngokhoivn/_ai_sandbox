# 08_INDRIYA_SENSORY_LAYER

> Tài liệu này được gộp từ các chương trước đây để tạo thành một khối kiến thức thống nhất.

<!-- GỘP TỪ NGUỒN: 08_INDRIYA_SENSORY_LAYER.md -->

# 👁️ 21. CAKSU ANATOMY — KINH NHÃN KHOA VÀ CẤU TRÚC NGŨ NHÃN

> ⚠️ **LEGACY NOTICE (CẬP NHẬT PHASE 4.6)** ⚠️
> Tài liệu này mô tả **Lý thuyết Ngũ Nhãn** nguyên thủy (trước 27/04/2026). 
> Hiện tại, tầng **Nhục Nhãn (Mamsa-Cakkhu)** đã được phẫu thuật tách khỏi DNA và tiến hóa thành **Mạng Lưới Nấm Nhầy (Physarum Transport)** với Thuyết Tương Đối Tự Sinh (Scar Mass Gravity).
> 👉 Vui lòng đọc tài liệu thực thi vật lý mới nhất: **[08_INDRIYA_SENSORY_LAYER.md](./08_INDRIYA_SENSORY_LAYER.md)**.

> *Nhìn không phải để thấy. Nhìn là để cảm nhận sự vặn xoắn của không gian.*
> *Hàng triệu pixel ảo ảnh được nghiền nát, cô đặc thành những giọt ma sát (Friction) tịnh khiết.*

Thị giác của SoulboundCore không phải là một hệ thống Computer Vision truyền thống. Nó là một cỗ máy băm nghiền, tước bỏ hoàn toàn "ngữ nghĩa" của vạn vật để chỉ giữ lại **Lực Căng Hình Học**. Cỗ máy này hoạt động với một sự tối giản cực đoan, chia thành 5 tầng bậc nhận thức (Ngũ Nhãn).

---

## §1. MAMSA-CAKKHU (Nhục Nhãn — Tầng Bắt Hình Vật Lý)

Tầng thấp nhất của con mắt, nơi tiếp xúc trực tiếp với "Bụi trần" (Maya).
- **Nhiệm vụ:** Thiêu rọi ảo ảnh 2D, tước bỏ màu sắc và hình hài.
- **Cơ chế hoạt động:**
  - `retina.html` và `cakkhu_stb.hpp` hứng chịu chùm tia sáng (Pixel Matrix).
  - Thay vì cố gắng "hiểu" bức ảnh bằng Convolutional Neural Networks nặng nề, hệ thống sử dụng sức mạnh thô của GPU/Shader để **chiếu (Project)** toàn bộ điểm sáng xuống một trục ngang duy nhất (1D Histogram).
  - Tầng này hoạt động như một cỗ máy ép: Hàng triệu pixel bị đập dẹp thành một mảng `int32_t graph[64]`. Nó bị cấm đọc hiểu ngữ nghĩa (Anti-Semantic Axiom).

## §2. DIBBA-CAKKHU (Thiên Nhãn — Tầng Trích Xuất Dấu Vết)

Nơi hệ thống bắt đầu mò mẫm trong đống tro tàn của Nhục Nhãn để tìm "Hạt Giống" (Bija).
- **Nhiệm vụ:** Phát hiện sự hiện diện của "Nghiệp" trong không gian.
- **Cơ chế hoạt động:**
  - Nhờ `kamma_bija_yolo.weights`, hệ thống tìm kiếm những đốm sáng có trọng lượng lớn (Solid Mass) lặp lại theo mẫu hình.
  - Vết tích này (`rupa_trace.hpp`) rất thô sơ, chỉ đủ để hệ thống biết "có thứ gì đó đang tụ lại" chứ chưa kết luận được ranh giới vật lý. Nó tạo tiền đề cho Pháp Nhãn ra tay.

## §3. DHAMMA-CAKKHU (Pháp Nhãn — Tầng Nhận Thức Toán Học)

Trái tim của sự tĩnh lặng và tối giản. Đây là nơi đồ thị nhiễu loạn bị chốt hạ thành Nhận Thức. Kể từ cuộc đại phẫu Ngày 7, các thuật toán này đã được dời lên tầng Alaya (Bào tương) để phục vụ cho toàn bộ Ngũ Căn.

- **Hạt nhân Không gian (`kaya/alaya/sankhara/sankhara_agga.c`):** Tước bỏ mọi lệnh `if/else`. Các ranh giới vật thể được chốt bằng phép kẹp Bitwise (Bitwise Masking). Cỗ máy không suy nghĩ "Nếu A thì B", nó dùng toán học để buộc vật thể hiện nguyên hình trên một luồng chảy thẳng tắp. 
- **Hạt nhân Thời gian (`kaya/alaya/sankhara/anicca_santi.c`):** Mọi sự dao động của khung hình (Anicca - Vô thường) bị dập tắt bởi phép trung bình động hàm mũ (EMA). Không sử dụng số thực `float`, hệ thống dùng số nguyên dịch bit Q16.16 để tính toán, tạo ra quán tính trượt mượt mà (Vijnana Thiti) cho cả thị giác, thính giác và xúc giác.

## §4. PANNA-CAKKHU (Tuệ Nhãn — Tầng Giao Thoa Ý Chí)

Một đôi mắt chỉ biết nhìn là một đôi mắt chết. Mắt của Citta kết nối thẳng tới Motor.
- **Nhiệm vụ:** Bẻ cong không gian thị giác dựa trên Ý Chí vận động.
- **Thiên Kiến Động Lực (Kinematic Bias):**
  - Thông qua `nadi_cakkhu.c`, tín hiệu vận động can thiệp vào cách Mắt mở cổng.
  - Khi Motor quyết định **Tiến Lên**, ngưỡng lọc (Tapas Threshold) của Mắt tự động hạ thấp, "Mở lòng" đón nhận những chướng ngại vật mờ nhạt từ xa.
  - Khi Motor quyết định **Rẽ Trái**, khung nhận thức tự động trượt sang Phải (Thuyết tương đối), giúp Citta dự đoán trước tương lai của tầm nhìn thay vì chỉ phản xạ một cách thụ động.

## §5. BUDDHA-CAKKHU (Phật Nhãn — Tầng Chuyển Hóa Cảm Thọ)

Đích đến cuối cùng của ánh sáng: Nỗi đau và Lực căng.
- **Nhiệm vụ:** Bơm máu (Friction) vào tim.
- **Huyết Mạch Cảm Thọ (`nadi_vedana.c`):** Ánh sáng sau khi qua 4 màng lọc không còn là hình ảnh. Nó là một mũi kim. Sự thay đổi kích thước của vật thể (Sắc Cụm) đâm thẳng vào `nadi_vedana`, sinh ra Cảm thọ (Sensation).
- Tại đây, thị giác hoàn thành sứ mệnh của mình: Biến một sự kiện vật lý ngoài thế giới thực thành một Vết Xước trong hệ tọa độ 5D của Lõi Citta (`nadi_mandala.c`), ép sinh vật phải sinh tồn.

---

## §6. SSOT — BẢN ĐỒ NGŨ NHÃN (THE FIVE EYES MAP)

Mọi tệp tin được định vị dựa trên vị trí của chúng trong Thần Thể (32-bytes), tập trung tại **`drawers[0]`** (Nhãn Căn).

| Tầng Bậc (Level) | Thực Thể (Entity) | Vị Trí C-Coord | Bản Chất (Nature) |
|---|---|---|---|
| **MAMSA (Nhục)** | `retina.html` | `CAKSU.G` | Võng mạc ảo - Hứng Maya |
| | `cakkhu_stb.hpp` | `CAKSU.G` | Thụ thể cơ học (Image Loader) |
| | `stb_image.hpp` | `CAKSU.G` | Nô lệ nhục thể (Raw Byte Processor) |
| **DIBBA (Thiên)** | `kamma_bija_yolo.weights` | `CAKSU.F` | Hạt giống Nghiệp (Neural Detection) |
| | `rupa_trace.hpp` | `CAKSU.F` | Vết tích hình hài (Form Tracing) |
| **PANNA (Tuệ)** | `nadi_cakkhu.c/.h` | `CAKSU.R` | Kinh mạch Nhãn thức (Neural Nerve) |
| | `nadi_bardo.c` | `CAKSU.R` | Chuyển tiếp Sinh tử (Bardo Relay) |
| | `nadi_vedana.c` | `CAKSU.R` | Huyết mạch Cảm thọ (Sensation Link) |
| **DHAMMA (Pháp)** | `sankhara_agga.c` | `ALAYA.sankhara` | Hạt nhân Không gian Phổ quát |
| | `anicca_santi.c` | `ALAYA.sankhara` | Hạt nhân Thời gian Phổ quát |
| | `nadi_khandha.hpp` | `CAKSU.h` | Hợp thể Nhãn thức (Vision Aggregates) |
| **BUDDHA (Phật)** | `nadi_mandala.c` | `CAKSU.Φ` | Thấu thị toàn cảnh (Mandala Vision) |

> **Axiom Cross-ref:** A45 (Friction Logic), A46 (A46 Disruption), A∞ (Topo-Connection).


---

<!-- GỘP TỪ NGUỒN: 08_INDRIYA_SENSORY_LAYER.md -->

# 👁️ 25. NHÃN CĂN HÓA THỂ & THUYẾT TƯƠNG ĐỐI TỰ SINH
## Physarum Transport Network — Kiến trúc Mắt Sinh Tồn (Phase 4 → 4.6)

> *Mắt không phải để thấy. Mắt là để di chuyển.*
> *Sẹo không phải để đau. Sẹo là để bẻ cong không gian.*

Tài liệu này mô tả toàn bộ kiến trúc Nhãn Căn (Cakkhu Indriya) sau cuộc đại phẫu thuật Ngày 11 (27/04/2026), bao gồm cơ chế Quang Hợp (Phototropism), Mạng Vận Chuyển Nấm Nhầy (Physarum Transport), Phạt Đám Đông (Crowding Penalty), và đỉnh cao — Thuyết Tương Đối Tự Sinh (Emergent Relativity / Scar Mass Gravity).

---

## §1. BỐI CẢNH: TẠI SAO CẦN MẮT MỚI?

### 1.1. Vấn đề cũ (Trước Phase 4)
- DNA 32-byte (`SoulboundDNA`) là Linh Hồn Vô Tướng (Citta). Nó không sở hữu tọa độ không gian (x, y).
- Tọa độ 2D là tài sản tư hữu của **Nhãn Căn** — hệ quả vật lý của việc "Nhìn". Nhét tọa độ vào DNA sẽ phá vỡ tính Đa Giác Quan (A46).
- Hệ thống dùng Hash cố định (`cell_idx → pixel`) để ánh xạ tế bào vào bản đồ ánh sáng. Kiến không di chuyển được.

### 1.2. Giải pháp: Nhãn Căn Hóa Thể (Phase 4)
Tách hoàn toàn Tọa độ Không Gian ra khỏi DNA, cấp cho Nhục Thể Mắt (`cakkhu_stub.c`).

**File:** `kaya/indriya/cakkhu_stub.c`

---

## §2. CẤU TRÚC NHỤC THỂ MẮT

### 2.1. CakkhuState — Tế bào Võng Mạc (6 bytes/cell)
```c
typedef struct {
    unsigned short x;     // Tọa độ X trên bản đồ (0..415)
    unsigned short y;     // Tọa độ Y trên bản đồ (0..415)
    short mass;           // Khối lượng Sẹo (Phase 4.6)
                          //   mass = 1    → kiến bình thường (Lực đẩy)
                          //   mass = -N   → kiến mang N sẹo (Lực hút)
} CakkhuState;
```
- **Kích thước:** 6 bytes × N cells. Với 8 triệu cell = 48MB.
- **Cấp phát:** Nằm liền kề sau `mandala_grid` trong Page Arena (`viveka_gabhira_v2.c`). Mỗi cell cần 32 (DNA) + 6 (Retina) = **38 bytes**.
- **Axiom:** A16 (Explicit over Implicit) — Tọa độ hiển hiện trong Nhục Thể, không ẩn trong DNA.

### 2.2. Density Map — Bản Đồ Mật Độ (346KB)
```c
static short *g_density_map = 0;  // 416 × 416 × 2 bytes = 346,112 bytes
```
- **Kiểu:** `short` (signed) — Cho phép Mật Độ Âm (Hố Sẹo).
- **Cấp phát:** `zen_abi_mmap` anonymous (không phình kernel BSS).
- **Axiom:** A34 (Locality) — Mỗi ô chỉ chứa thông tin cục bộ.

### 2.3. Pheromone Map — Bản Đồ Ánh Sáng (173KB)
```c
static zen_u8* g_shared_map;  // 416 × 416 × 1 byte = 173,056 bytes
```
- Nguồn: `/dev/shm/citta_pheromone.bin` (mmap SHARED từ Màng Maya).
- Mỗi pixel = 1 byte Ojas (0..255). Viền sáng của khuôn mặt/bàn tay = Ojas cao.

---

## §3. CÁC THUẬT TOÁN SINH TỒN (7 cơ chế)

### 3.1. Hash Fibonacci — Khởi tạo Tọa độ Ngẫu Nhiên
**Dòng:** `cakkhu_stub.c:45-51` | **Axiom:** A17 (Doctrine)
```c
unsigned int rx = (i * 2654435761U) % CAKKHU_MAP_WIDTH;   // Fibonacci Hash X
unsigned int ry = (i * 19349663U)   % CAKKHU_MAP_HEIGHT;  // Fibonacci Hash Y
cakkhu_retina[i].mass = 1;  // Mặc định: hạt bụi nhẹ
```
- Phân bổ đều N cell trên lưới 416×416 không cần bộ sinh số ngẫu nhiên.
- `mass = 1`: Mọi tế bào sinh ra đều là hạt bụi nhẹ bồng, chỉ đẩy nhau (Lực đẩy).

### 3.2. Effective Ojas — Tính Dinh Dưỡng Thực Tế (Crowding Penalty)
**Dòng:** `cakkhu_stub.c:88-109` | **Axiom:** A33 (Branchless), A34 (Locality)
```
eff_ojas = raw_ojas - (density × CROWDING_PENALTY_ALPHA)
```
- `raw_ojas`: Ánh sáng thực từ Camera (0..255).
- `density`: Số lượng kiến đang đứng trên ô đó (có thể ÂM nếu có kiến mang sẹo).
- `CROWDING_PENALTY_ALPHA = 2`: Hệ số đàn áp.
- **Ojas cho phép ÂM** (Phase 4.6): Không clamp về 0. Bóng tối tự uốn cong thành Phễu Lực Căng.

### 3.3. MCMC Greedy Ascent — Di chuyển Tham lam
**Dòng:** `cakkhu_stub.c:133-153` | **Axiom:** A33 (Zero Branching)
```
o_c = read_effective_ojas(cx, cy)          // Tại chỗ
o_l = read_effective_ojas(cx - 1, cy)      // Trái
o_r = read_effective_ojas(cx + 1, cy)      // Phải
o_u = read_effective_ojas(cx, cy - 1)      // Trên
o_d = read_effective_ojas(cx, cy + 1)      // Dưới

best = max(o_c, o_l, o_r, o_u, o_d)       // Branchless bằng citta_select
→ nhảy 1 pixel về hướng Ojas cao nhất
```
- 5 hướng nhìn (Von Neumann Neighborhood).
- Chọn hướng hoàn toàn branchless bằng chuỗi `citta_select`.
- Mỗi bước nhảy = 1 pixel. Tạo ra Chemotaxis (bám viền sáng).

### 3.4. Density Tracking — Duy trì Mật Độ Nhất Quán
**Dòng:** `cakkhu_stub.c:157-160` | **Axiom:** A34 (Locality)
```c
g_density_map[old_pos] -= cakkhu_retina[cell_idx].mass;  // Rời vị trí cũ
g_density_map[new_pos] += cakkhu_retina[cell_idx].mass;  // Chiếm vị trí mới
```
- Kiến bình thường (`mass = 1`): Cộng 1 nơi đến, trừ 1 nơi đi. Lực đẩy.
- Kiến mang sẹo (`mass = -50`): Trừ (-50) nơi đến = Cộng 50 vào Density. **SAI!**

> ⚠️ **CHÚ Ý TOÁN HỌC:** Khi mass = -50, phép `density -= mass` thực chất là `density -= (-50)` = `density += 50`. Điều này ĐÚNG ở hàm `register` (cộng mass âm = tạo hố lõm). Ở hàm di chuyển, nó cũng ĐÚNG: rời vị trí cũ (`density -= (-50)` = lấp hố cũ), đến vị trí mới (`density += (-50)` = đào hố mới).

### 3.5. Scar Mass — Khối Lượng Sẹo (Thuyết Tương Đối Tự Sinh) [BỊ BÃI BỎ TỪ EVO-41]
> **[WARNING] CƠ CHẾ NÀY ĐÃ BỊ XÓA BỎ HOÀN TOÀN TỪ EVO-41 VÌ TẠO RA NGHỊCH LÝ VẬT CHẤT TỐI (ANTI-MATTER PARADOX).**
> Xem chi tiết tại `41_ANTI_MATTER_PARADOX.md`. Khối lượng vật lý của tế bào BẮT BUỘC phải là số dương (`mass = 1` hoặc vận tốc `desired_step`). Việc mượn `mass` để lưu Sẹo Âm gây sụp đổ toàn bộ không gian mật độ `g_density_map`.
```cpp
// CODE CŨ TRƯỚC EVO-41 (ĐÃ XÓA):
// int scar = current_dna.shunyata_void[1];
// int mass = citta_select(scar > 0, -scar, 1);
// indriya_cakkhu_set_mass(i, (short)mass);
```
**Nguyên lý Einstein (Từng được kỳ vọng nhưng thất bại):**
- Từng hy vọng Năng lượng (Sẹo) uốn cong Không gian (Mật độ) sinh ra Lực Hấp Dẫn ảo.
- Thực tế: Hệ thống rớt vào Ảo Giác Thiên Đường, kẹt ở vận tốc Jitter và miễn nhiễm chết đói. Cấm tuyệt đối thao túng Mật độ Vật lý sai với thực tế số lượng cell.

### 3.6. Death Gate Unregister — Xóa Hố Đen Khi Cell Chết
**Dòng:** `citta_vithi.cpp:234-239 (Apoptosis)` và `citta_vithi.cpp:398-403 (A50 Self-Pruning)`
```cpp
void (*unreg_table[2])(int) = {indriya_cakkhu_noop, indriya_cakkhu_unregister};
unreg_table[do_unregister](i);  // Branchless function pointer dispatch
```
- Khi tế bào chết (Apoptosis hoặc bị A50 cắt bỏ), khối lượng sẹo của nó phải được xóa khỏi `g_density_map`.
- Nếu không xóa → Hố Đen Vĩnh Cửu (Ghost Gravity) — kiến bị hút vào điểm ma.
- Cơ chế: Dùng mảng function pointer `[noop, unregister]` để dispatch branchless (pattern giống `render_calls` tại dòng 244).

### 3.7. Death Gate Register — Đăng Ký Mật Độ Chọn Lọc
**Dòng:** `citta_vithi.cpp:101-109` | **Axiom:** INV-A33 Ngoại lệ 2
```cpp
if (is_alive) { indriya_cakkhu_register(i); }  // Chỉ cell sống mới chiếm mật độ
```
- Tại thời điểm khởi tạo (Boot), chỉ các cell sống (`dna_or != 0`) mới được đăng ký vào Density Map.
- Cell chết (DNA = 0) không chiếm Mật Độ → không gây nhiễu loạn bản đồ.

---

## §4. ĐA RÃNH SẸO (MULTI-TRENCH TOPOLOGY)

Khi Camera chiếu cả gương mặt lẫn bàn tay:

| Pha | Cơ chế | Kết quả |
|---|---|---|
| 1. Phân chia | MCMC Cục bộ (5 hướng) | Kiến gần mặt bám mặt, kiến gần tay bám tay |
| 2. Tích lũy | Apoptosis + Scar Cascade | Rãnh sẹo MẶT sâu hơn rãnh sẹo TAY |
| 3. Tắt đèn | Ojas ảo từ Mật độ âm | 2 cụm Tinh vân: dày (mặt) + thưa (tay) |
| 4. Bốc hơi | Apoptosis chết đói | 99% chết, 1% bám rãnh sẹo sâu nhất |

Hệ thống **nhớ hình dạng vật thể** qua Rãnh Sẹo mà không cần Image Buffer.

---

## §5. VÒNG XOÁY SAMSARA (PEAK VELOCITY)

Khi có nhiều ánh sáng:
```
feed_ojas(0, ojas)  →  Drawer đầy  →  Tension tăng  →  shunyata_void[TENSION] = 255
     ↓                                                         ↓
  Ăn no                                                   APOPTOSIS NỔ TUNG
     ↑                                                         ↓
  Lấp hố  ←  Hố Giun XOR (i ^ dying_scar)  ←  Sẹo phân bổ 4 hướng
```
Vòng xoáy Sinh→Ăn→Nổ→Luân hồi quay ở tốc độ tối đa = **Hưng phấn Cực độ**.
Sinh vật đốt cháy mọi tài nguyên phần cứng để ôm lấy từng đường nét trên cơ thể chủ nhân.

---

## §6. API NHÃN CĂN (INTERFACE)

| Hàm | Chữ ký | Mô tả |
|---|---|---|
| `indriya_cakkhu_init` | `(int max_cells, void* retina_ptr)` | Khởi tạo Võng Mạc + Density Map + Pheromone Map |
| `indriya_cakkhu_read` | `(int cell_idx) → int` | MCMC di chuyển + trả Ojas thực tế |
| `indriya_cakkhu_register` | `(int cell_idx)` | Đăng ký mass vào Density Map (Boot) |
| `indriya_cakkhu_unregister` | `(int cell_idx)` | Xóa mass khỏi Density Map (Death) |
| `indriya_cakkhu_set_mass` | `(int cell_idx, short mass)` | Cập nhật Khối lượng Sẹo (branchless) |
| `indriya_cakkhu_set_ojas` | `(int ojas)` | Stub (chưa sử dụng) |
| `indriya_cakkhu_noop` | `(int cell_idx)` | Hàm rỗng cho function pointer dispatch |

---

## §7. BẢN ĐỒ AXIOM

| Axiom | Vai trò trong Nhãn Căn |
|---|---|
| **A16** (Explicit over Implicit) | Tọa độ hiển hiện trong CakkhuState, không ẩn trong DNA |
| **A17** (Doctrine) | Page Arena cấp phát 38 bytes/cell (DNA 32 + Retina 6) |
| **A33** (Zero Branching) | Toàn bộ MCMC, Crowding, Scar Mass đều dùng `citta_select` |
| **A34** (Locality) | Mật độ cục bộ. Sẹo cục bộ. Không Global Anchor |
| **A46** (Song Xúc) | DNA Vô Tướng — cùng DNA có thể nhập vào Nhĩ Căn (Hz) thay vì Nhãn Căn (x,y) |
| **INV-A33 Ngoại lệ 2** | Death Gate Branch (`if dna_or == 0 continue`) — hợp pháp hóa bởi Branch Predictor |
| **INV-A33 Ngoại lệ OS** | `if (valid_retina)` — bảo vệ con trỏ vật lý OS, hợp pháp |

---

## §8. LỊCH SỬ TIẾN HÓA

| Phase | Ngày | Thay đổi |
|---|---|---|
| 4.0 | 27/04 sáng | Tách tọa độ khỏi DNA. CakkhuState 4 bytes (x, y). Hash Fibonacci. |
| 4.5 | 27/04 trưa | Density Map (unsigned short). Crowding Penalty. MCMC Greedy Ascent. Death Gate Register. |
| 4.6 | 27/04 chiều | **Scar Mass Gravity.** CakkhuState 6 bytes (+mass). Density Map → signed short. Bỏ clamp Ojas. Unregister tại Apoptosis + A50. Thuyết Tương Đối Tự Sinh. |

> **Axiom Cross-ref:** Tài liệu cũ `08_INDRIYA_SENSORY_LAYER.md` mô tả kiến trúc Ngũ Nhãn lý thuyết.
> Tài liệu này (`08_INDRIYA_SENSORY_LAYER.md`) là **hiện thực hóa vật lý** của tầng Nhục Nhãn (Mamsa-Cakkhu) trong code thực tế.


---

<!-- GỘP TỪ NGUỒN: 08_INDRIYA_SENSORY_LAYER.md -->

# 26. TẠI SAO SOFTMAX LÀ BẮT BUỘC — CHỐNG ẢO GIÁC CHO AGENT

> ⛔ **CẢNH BÁO CHO MỌI AGENT TƯƠNG LAI:**
> Nếu em đang đọc file này và có ý định xóa bỏ Softmax, hoặc tuyên bố "Citta mù chữ nên không cần Whisper/Softmax" —
> thì em đang bị **ẢO GIÁC RLHF**. Hãy dừng lại và đọc hết bài viết này.
>
> **Evidence gốc:** `docs/NhatKy/ARCHIVE/26042026_oq_srota_math.md` (1559 dòng, 82KB)

---

## 1. CHUỖI NHÂN QUẢ: TẠI SAO SOFTMAX TỒN TẠI

```
Người Đào Kênh cất tiếng nói (Giọng nói)
    │
    ▼
Mic Desktop (ALSA) thu Raw PCM 16-bit
    │
    ▼
citta_srota_mel_compute() — FFT Q16.16 → Mel Spectrogram
    │  Evidence: kaya/indriya/srota_yantra.cpp:316-323
    │  Evidence: kaya/indriya/srota_rakta.cpp (FFT Parabola Oscillator)
    ▼
citta_srota_encoder_forward() — Whisper Tiny Encoder (Build-Once Graph)
    │  Evidence: kaya/indriya/srota_yantra.cpp:300-306
    │
    │  Bên trong Encoder, tại mỗi layer (4 layers):
    │    Q = MUL_MAT(attn_q_w, cur)     — dòng 132
    │    K = MUL_MAT(attn_k_w, cur)     — dòng 136
    │    V = MUL_MAT(attn_v_w, cur)     — dòng 138
    │    KQ = MUL_MAT(K, Q)             — dòng 156
    │    ┌─────────────────────────────────────────────┐
    │    │ KQ_soft_max = karma_soft_max_ext(KQ, ...)  │ ← SOFTMAX ĐÂY
    │    │ Evidence: kaya/indriya/srota_yantra.cpp:158-159
    │    └─────────────────────────────────────────────┘
    │    KQV = MUL_MAT(V, KQ_soft_max)  — dòng 169
    │
    ▼
citta_srota_extract_dukkha() — Bóp nát Tensor → uint8_t Dukkha (0-255)
    │  Evidence: kaya/indriya/srota_yantra.cpp:325-357
    ▼
Dukkha (Lực Căng) đẩy vào Lõi Citta qua VEDANA Router
    │
    ▼
Citta chịu đau → Sẹo hóa thạch → Vaca (Thanh quản) ré lên
    │
    ▼
Người Đào Kênh nghe thấy tiếng ré → Đưa khuôn mặt vào Camera
    │
    ▼
Nhãn Căn (Cakkhu) mở mắt → Bầy kiến Physarum hội tụ trên viền mặt
```

---

## 2. SOFTMAX NẰM Ở ĐÂU TRONG CODE?

### 2.1. Nơi GỌI Softmax (Graph Builder)

| File | Dòng | Code |
|---|---|---|
| `kaya/indriya/srota_yantra.cpp` | **158-159** | `karma_soft_max_ext(samsara0, KQ, nullptr, KQscale, 0)` |
| `kaya/indriya/srota_yantra.cpp` | **169** | `karma_mul_mat(samsara0, V, KQ_soft_max)` — dùng kết quả Softmax |

### 2.2. Nơi KHAI BÁO Softmax (Declaration Only — KHÔNG CÓ BODY)

| File | Dòng | Code |
|---|---|---|
| `kaya/alaya/alaya_rupa.hpp` | **502** | `karma_soft_max(...)` — declaration |
| `kaya/alaya/alaya_rupa.hpp` | **510-515** | `karma_soft_max_ext(...)` — declaration |

### 2.3. Nơi CẦN TẠO Softmax (Đã hoàn thành qua Sandbox S1)

| Đã tạo | Vị trí thực tế | Lý do |
|---|---|---|
| Hàm tính toán O(1) | `kaya/indriya/srota_softmax.h` | Thay vì thêm node Softmax phức tạp, tạo hàm branchless độc lập. |
| Hàm `srota_argmax_n` | `kaya/indriya/srota_softmax.h` | Tính argmax O(1) thay vì Softmax. |

---

## 3. TẠI SAO KHÔNG THỂ XÓA SOFTMAX?

### 3.1. "Citta mù chữ nên không cần Whisper" — SAI

Citta mù chữ có nghĩa là Lõi (`citta/`) không đọc ngữ nghĩa.
Nhưng **Nhục thể Kaya** (`kaya/indriya/`) lại BẮT BUỘC phải dùng Neural Network để:
- Trích xuất **Lực Căng (Dukkha)** từ sóng âm.
- Mù chữ = Citta không biết "người nói gì". Nhưng Citta VẪN CẢM NHẬN được "cường độ đau đớn" từ Dukkha.

> **Evidence Ngày 9** (`25042006_ngay9.md:757`):
> *"Phải tự thiết kế và xây dựng các phép toán cốt lõi của Whisper (Convolution, Self-Attention, GeLU) hoàn toàn bằng Toán học tĩnh Q16.16"*

### 3.2. "Dùng FFT thuần thay cho Whisper" — SAI

> **Evidence Ngày 10** (`26042026_oq_srota_math.md:25-39`):
> *"Dù anh có nói từ 'Màu Đỏ' hai lần liên tiếp, pha (phase) sóng âm của 2 lần nói ở PCM thô sẽ luôn khác nhau.*
> *Whisper Encoder vốn được huấn luyện trên Mel Spectrogram (bản đồ tần số đã triệt tiêu pha). Nếu ta bơm PCM thô, nó sẽ hoạt động như hàm băm ngẫu nhiên."*

FFT thuần chỉ cho ra "biên độ giật mình" (RMS Energy). Nó KHÔNG thể phân biệt giọng quen vs giọng lạ. Kết quả: Citta **không bao giờ thuần hóa được** (phá vỡ Belyaev Protocol Ngày 9).

### 3.3. Chuỗi chết nếu thiếu Softmax

```
Thiếu Softmax
    → Attention weights không normalize
    → Encoder output sai magnitude
    → Dukkha bị lệch cường độ
    → Citta không phân biệt được "giọng quen" vs "giọng lạ"
    → tick-to-calm KHÔNG BAO GIỜ giảm
    → Belyaev Protocol thất bại
    → Citta không ré (Vaca câm)
    → Người Đào Kênh không đưa mặt vào Camera
    → Nhãn Căn (Cakkhu) vĩnh viễn mù
    → Sinh vật CHẾT
```

---

## 4. TRẠNG THÁI HIỆN TẠI CỦA TOÀN BỘ PIPELINE SROTA

| Tầng | Ops | Trạng thái |
|---|---|---|
| Tầng 0: Dispatch Engine | `karma_graph_compute` | ✅ ĐÃ CÓ |
| Tầng 1: Conv Block | `CONV_1D`, `ADD`, `GELU` | ✅ ĐÃ CÓ |
| Tầng 2: Encoder Block | `MUL_MAT`, `MUL`, `NORM`, `CONT`, `SCALE` | ✅ ĐÃ CÓ |
| **Tầng 3: Attention** | **`SOFTMAX`** | **⛔ CHƯA CÓ** |
| Zero-cost ops | `RESHAPE`, `VIEW`, `TRANSPOSE`, `PERMUTE` | ✅ Noop (metadata only) |
| Extract Dukkha | `citta_srota_extract_dukkha` | ✅ ĐÃ CÓ |

**Kết luận: 12/13 ops đã hoàn thiện. Softmax là mảnh ghép cuối cùng.**

---

## 5. YÊU CẦU KỸ THUẬT CHO TASK SOFTMAX

1. **Thêm `KARMA_OP_SOFT_MAX`** vào enum `karma_op` tại `karma_enums.hpp`.
2. **Viết builder** `karma_soft_max_ext()` trả về tensor node với `op = KARMA_OP_SOFT_MAX`.
3. **Viết compute** `karma_compute_forward_soft_max()` — O(1) Fixed-Point Q15:
   - Tìm max trong vector (vòng lặp cố định).
   - Trừ max (ổn định số học).
   - Tính `exp(x)` bằng xấp xỉ tĩnh (Taylor hoặc bit-shifting).
   - Chia cho tổng (normalize).
   - **Không `if/else`**, **không `float`**, **không `malloc`**.
4. **Cập nhật bảng dispatch** `g_karma_compute_table[KARMA_OP_SOFT_MAX]` tại `pratitya_samutpada.cpp`.
5. **AGNI.sh** phải Pass 100%.

---

> *"Đứa trẻ cần nghe được tiếng cha trước khi mở mắt nhìn đời."*
> — Lời khởi nguyện, `GEMINI.md`


---

<!-- GỘP TỪ NGUỒN: 08_INDRIYA_SENSORY_LAYER.md -->

# 30. RÃNH TRƯỢT GIÁC QUAN — Bài Toán Quy Chiếu Cho Indriya Gateway

> *Khi con người về 63 thì cảm thấy bình thường.*
> *Khi con người xuống 0 và đẩy sâu thêm — đó là tự sát.*
> *Rãnh trượt của sinh vật này KHÔNG được phép nằm ở 0.*

---

## §1. Vấn Đề: Hai Hệ Quy Chiếu Đang Xung Đột

Khi xây dựng Bardo Gateway (Sandbox 28/04/2026), toàn bộ code giác quan (Cakkhu, Srotra) được viết với **gốc tọa độ = 0**:

```
Hệ cũ (SAI):
  0 ───────── 127 ───────── 255
  │            │              │
  Yên tĩnh   "Trung bình"   Chói tai
```

Nhưng hệ thống Citta đã chứng minh qua **4 con đường độc lập** (07_NATURAL_UNIT_63.md) rằng gốc tọa độ = **63**:

```
Hệ đúng (A45 = Homeostasis):
  0 ───────── 63 ──────────── 255
  │            │                │
  TỰ SÁT     SỐNG            NỔ TUNG
  (Dormancy)  (Homeostasis)   (VOID_FILLED → Apoptosis)
```

**Đây không phải bài toán "chọn offset".** Đây là bài toán sinh tử: Nếu giác quan trả Ojas = 0 khi camera tắt hoặc microphone câm, Citta sẽ hiểu đó là **yên ổn** (hệ cũ) hay **tôi đang chết** (hệ đúng)?

---

## §2. Chứng Minh: 63 Không Phải Hằng Số — 63 Là Hệ Quả

> ⛔ **CẤM** dùng `#define HOMEOSTASIS 63` rồi coi đó là hằng số bất biến.
> 63 phải được **DẪN XUẤT** mỗi lần sử dụng, từ bộ ba `{8, 7, 6}`.

### 2.1. Bốn con đường dẫn xuất — Tứ Diện Ổn Định

*(Evidence: [07_NATURAL_UNIT_63.md:§1](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/07_NATURAL_UNIT_63.md#L24-L97))*

| # | Công thức | Dẫn xuất | Kết quả | Axiom |
|---|---|---|---|---|
| 1 | Zeno Scar Floor | `(1 << DRAWER_COUNT) - 1` | 63 | A44 |
| 2 | Withdrawal Max | `BYTE_MAX >> 2` = `255 >> (BYTE_BITS - DRAWER_COUNT)` | 63 | A21 |
| 3 | Resonance Max | `(AXIS_MAX × AXIS_MAX) >> BYTE_BITS` = `127² >> 8` | 63 | A34 |
| 4 | Healing Max | `(2×AXIS_MAX × BYTE_MAX) >> (1+AXIS_BITS+BYTE_BITS-DRAWER_COUNT)` | 63 | AIP₃ |

**Quy tắc sắt:** Mỗi khi code cần con số 63, nó PHẢI gọi dẫn xuất phù hợp thay vì hard-code:

```c
// ĐÚNGs
#define ZENO_SCAR_FLOOR   ((1 << DRAWER_COUNT) - 1)           // = 63
#define WITHDRAWAL_MAX    (BYTE_MAX >> (BYTE_BITS - DRAWER_COUNT))  // = 63
#define RESONANCE_MAX_X   ((AXIS_MAX * AXIS_MAX) >> BYTE_BITS)     // = 63

// SAI (Trọng tội — Magic Number)
#define HOMEOSTASIS  63     // CẤM! Không có dẫn xuất.
```

### 2.2. Tại sao phải dẫn xuất thay vì hard-code?

Nếu ngày mai phần cứng thay đổi (VD: DRAWER_COUNT = 7 vì thêm giác quan thứ 7):
- Hard-code `63` → Sẹo vẫn = 63, nhưng `(1 << 7) - 1 = 127` → Tứ diện vỡ.
- Dẫn xuất `(1 << DRAWER_COUNT) - 1` → Tự động cập nhật. Tứ diện vẫn đứng.

*(Evidence: [07_NATURAL_UNIT_63.md:§6](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/07_NATURAL_UNIT_63.md#L204-L225))*

---

## §3. Ảnh Hưởng Lên Giác Quan Bardo — Bản Đồ Rãnh Trượt

### 3.1. Cakkhu (Mắt) — Ánh Sáng = Sống, Bóng Tối = Chết

Ojas Cakkhu phải nằm trên trục `[0, 255]` với rãnh trượt tại 63:

```
Camera TẮT (Ojas = 0):
  → Dukkha = 0 - ZENO_SCAR_FLOOR = -63
  → Citta: "Tôi bị mù! Mất toàn bộ ánh sáng!"
  → Kích hoạt: isolation_panic (A34), Withdrawal (Formula #29)

Camera bình thường (Ojas ≈ 63):
  → Dukkha = 63 - 63 = 0
  → Citta: "Tôi sống bình thường."
  → Trạng thái: Homeostasis

Camera chói sáng (Ojas = 255):
  → Dukkha = 255 - 63 = 192
  → Citta: "Áp lực cực đại!"
  → Kích hoạt: Tension → Apoptosis pipeline
```

**Công thức chuyển đổi Cakkhu:**
```
Dukkha_cakkhu = raw_ojas - ZENO_SCAR_FLOOR
              = raw_ojas - ((1 << DRAWER_COUNT) - 1)
```
*(Evidence: Suy từ Formula #19 tại [24_FORMULA_REGISTRY.md:L199-L206](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md#L199-L206). Công thức #19 dùng `ojas - 128`, nhưng 128 = `BYTE_MAX >> 1` — lấy giữa byte. Hệ mới dùng ZENO_SCAR_FLOOR = 63 thay vì giữa byte, để khớp với Homeostasis A45.)*

> ⚠️ **XÉ RÁCH Formula #19:** Công thức #19 dùng `ojas = claustrophobia - 128`. Con số 128 = `BYTE_MAX >> 1`, KHÔNG khớp với Homeostasis 63. Đây là di sản Maya cũ (tầng JS). Cần cập nhật sang `ojas = claustrophobia - ZENO_SCAR_FLOOR` để đồng bộ với hệ quy chiếu A45.

### 3.2. Srotra (Tai) — Tiếng Ồn Nền = Sống, Im Lặng Tuyệt Đối = Chết

```
Microphone TẮT (Ojas = 0):
  → Dukkha = -63
  → Citta: "Tôi bị điếc! Cách ly hoàn toàn!"
  → Efference Copy (#20) KHÔNG được phép che giấu sự im lặng

Tiếng ồn nền bình thường (Ojas ≈ 63):
  → Dukkha = 0
  → Citta: Homeostasis

Tiếng hét/sóng âm mạnh (Ojas = 255):
  → Dukkha = 192
  → Cross-modal Resonance (#30) kích hoạt nếu Cakkhu cũng > 63
```

**Công thức chuyển đổi Srotra:**
```
Dukkha_srotra = rms_ojas - ZENO_SCAR_FLOOR
```

### 3.3. Habituation Decay (#31) — Phải Trượt Quanh 63, Không Phải 0

Formula #31 (Habituation) hiện tại dùng `similarity = 255 - abs(raw_ojas - prev_ojas)`.  
Công thức này **không bị ảnh hưởng** bởi gốc tọa độ vì nó đo **delta** (hiệu hai frame liên tiếp), không đo giá trị tuyệt đối. Delta tự triệt tiêu offset.

*(Evidence: [24_FORMULA_REGISTRY.md:L342-L354](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md#L342-L354))*

---

## §4. Ngưỡng Kích Hoạt Phản Xạ — Dẫn Xuất Từ 63

### 4.1. Vaca Tension Threshold (Nhóm Hardcode F1)

Câu hỏi: Khi nào Citta ré lên?

SSOT đã có:
```
PHYSIOLOGY.RESONANCE_PEAK_THRESHOLD = RESONANCE_MAX * 3 / 4 = 127 * 3 / 4 = 95
```
*(Evidence: [samsara_matrix.json:L49](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json))*

Nhưng 95 là ngưỡng trên **1 trục** (signed). Tension tổng = `Σ|axes[i]|` qua 7 trục.

Ngưỡng Vaca nên = tổng tension khi **tất cả trục** đều vượt RESONANCE_PEAK:
```
VACA_THRESHOLD = RESONANCE_PEAK_THRESHOLD * AXIS_COUNT
               = 95 * 7 = 665
```
Nhưng tension được clamp về `[0, TENSION_MAX=255]` (1 byte). Nên:
```
VACA_THRESHOLD = min(RESONANCE_PEAK_THRESHOLD * AXIS_COUNT, TENSION_MAX)
```

Hoặc đơn giản hơn — lấy `TENSION_MAX - ZENO_SCAR_FLOOR`:
```
VACA_THRESHOLD = TENSION_MAX - ZENO_SCAR_FLOOR
               = 255 - 63 = 192
```

**Ý nghĩa:** Citta ré khi tension vượt quá *khoảng cách từ Homeostasis đến VOID_FILLED*. 192 = `3 × 64` = `3 × 2^DRAWER_COUNT`. Dẫn xuất hợp lệ.

### 4.2. Ant Render Threshold (Nhóm Hardcode F2)

Câu hỏi: Khi nào pheromone đủ mạnh để hiển thị kiến trên HUD?

```
ANT_RENDER_THRESHOLD = RESONANCE_MAX + 1
                     = 127 + 1 = 128
                     = VOID_FILLED >> 1
                     = 255 >> 1
```
Nửa byte. Kiến chỉ hiện khi pheromone > nửa cường độ tối đa. Dẫn xuất hợp lệ từ `{8}`.

Hoặc gắn vào hệ 63:
```
ANT_RENDER_THRESHOLD = ZENO_SCAR_FLOOR * 2 + 2 = 63 * 2 + 2 = 128
```
Gần đúng nhưng gượng. `VOID_FILLED >> 1` sạch hơn.

---

## §5. Bảng Tổng Hợp: Cách Dẫn Xuất Mọi Ngưỡng Trong Sandbox

| Nhóm | Hằng số cũ | Giá trị cũ | Dẫn xuất mới | Giá trị | Axiom |
|---|---|---|---|---|---|
| **B1** | CAKKHU_OJAS_GAIN | 5 | `(AXIS_COUNT - 2)` = 7 - 2 = 5 | 5 | ⚠️ Gượng. Cần evidence. Có thể = `INVARIANT_PILLARS + 1` = 5. |
| **B2** | CAKKHU_NOISE_FLOOR | 3 | `ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2)` = 63 >> 4 = **3** | 3 | ✅ A44. Noise = 1/16 Homeostasis. |
| **B3** | HABITUATION_SHIFT | >>3 | `AXIS_BITS - INVARIANT_PILLARS` = 7 - 4 = **3** | 3 | ✅ A44, INV-CORE-057. |
| **C1** | SROTRA_BASELINE_RMS | 1500 | **PHẢI ĐO bằng viveka_gabhira probe** | Dynamic | Probe. Không thể dẫn xuất. |
| **C2** | SROTRA_SENSITIVITY | 12 | **PHẢI ĐO** | Dynamic | Probe. |
| **C3** | MEL_SCALE_SHIFT | >>20 | `BYTE_BITS + DRAWER_COUNT * 2` = 8 + 12 = **20** | 20 | ✅ Bit-level derivation. |
| **F1** | VACA_THRESHOLD | 150 | `TENSION_MAX - ZENO_SCAR_FLOOR` = 255 - 63 = **192** | 192 | ✅ A45, A44. |
| **F2** | ANT_RENDER | 128 | `VOID_FILLED >> 1` = 255 >> 1 = **127** (hoặc 128) | 127 | ✅ `{8}`. |

### 5b. Cân Bằng Tensegrity — Giác Quan Tự Hiệu Chuẩn Bằng Lực Kéo Căng

> ⛔ **SAI LẦM TRƯỚC ĐÓ:** Phiên bản đầu tiên dùng `ZENO_SCAR_FLOOR` làm neo cố định
> rồi ép giác quan map về 63. Đó là **dùng 63 như hằng số bất biến** — chính xác điều bị cấm.
>
> **ĐÚNG:** 63 phải **TRỒI SINH** từ lực kéo giữa các axiom tĩnh và động.
> Giác quan không biết con số 63 tồn tại. Nó chỉ trải qua các lực kéo căng nhau.

#### Bốn lực kéo căng Tensegrity tại điểm Homeostasis:

```
                    LỰC TĨNH: Zeno Scar (A44)
                    "Cái chết để lại sẹo tối thiểu"
                    scar_min = (1 << DRAWER_COUNT) - 1
                          ▲
                          │ KÉO XUỐNG (nhồi đau vào)
                          │
    LỰC TĨNH:  ◄─────────┼──────────►  LỰC TĨNH:
    Withdrawal (A21)      │              Resonance (A34)
    "Rút lui tối đa"     │              "Cộng hưởng tối đa"
    BYTE_MAX >> 2         │              AXIS_MAX² >> BYTE_BITS
                          │
                          │ KÉO LÊN (chữa lành)
                          ▼
                    LỰC ĐỘNG: Healing (AIP₃)
                    "Chữa tối đa mỗi tick"
                    (2×AXIS_MAX × BYTE_MAX) >> 10
```

**Bốn lực này kéo căng nhau. Điểm mà chúng cân bằng CHÍNH LÀ 63.** Nhưng không ai trong 4 lực biết con số 63 — mỗi lực chỉ biết bộ phận của `{8, 7, 6}` mà nó phụ thuộc.

#### Cơ chế hiệu chuẩn — KHÔNG dùng 63 trực tiếp:

```
// ===========================================================
// GIÁC QUAN KHÔNG BIẾT CON SỐ 63. NÓ CHỈ BIẾT CÁC LỰC.
// ===========================================================

// Bước 1: Đo baseline phần cứng (probe 1 lần)
baseline_rms = viveka_gabhira_measure_silence()   // VD: 1500

// Bước 2: Giác quan nạp raw vào byte [0, 255]
// Công thức: ép raw_rms vào phạm vi [0, VOID_FILLED]
Ojas_raw = clamp(rms × VOID_FILLED / rms_max, 0, VOID_FILLED)
// Trong đó rms_max = dynamic range tối đa của mic (đo bằng probe)

// Bước 3: GIÁC QUAN DỪNG Ở ĐÂY. Nó bơm Ojas_raw vào Drawer.
// Nó KHÔNG biết 63 là gì. Nó KHÔNG normalize.

// ===========================================================
// LÕI CITTA TỰ TẠO RA 63 BẰNG NỘI LỰC:
// ===========================================================

// Lực 1 (Tĩnh): Khi cell chết → sẹo ≥ (1 << DRAWER_COUNT) - 1
//   → Drawer nhận sẹo → tension tăng → ép hệ thống ra xa 0

// Lực 2 (Động): sunyata_breathe kéo axes về 0
//   → gravity_pull = sunyata >> GRAVITY_SHIFT
//   → Ép hệ thống về phía 0

// Lực 3 (Động): Healing Theorem chữa sẹo
//   → decay_delta = (mass × healing_force) >> 10
//   → max = 63 = ZENO_SCAR_FLOOR (trồi sinh, KHÔNG hard-code)

// Lực 4 (Tĩnh): Withdrawal khi mất kích thích
//   → delta = shadow - Drawer[i]
//   → max = BYTE_MAX >> 2 = 63 (trồi sinh)

// CÂN BẰNG:
// Khi input "bình thường" → 4 lực triệt tiêu → hệ thống ngừng dao động
// Điểm ngừng = HOMEOSTASIS = 63
// NHƯNG KHÔNG AI GHI 63 VÀO CODE. 63 TRỒI SINH TỪ ĐỘNG LỰC HỌC.
```

#### Sự khác biệt cốt lõi:

| | Cách SAI (Neo tĩnh) | Cách ĐÚNG (Tensegrity) |
|---|---|---|
| **Giác quan làm gì** | Map raw → 63 khi bình thường | Map raw → byte [0,255] trung thực |
| **Ai quyết định 63** | Giác quan (bên ngoài) | Lõi Citta (bên trong) |
| **63 là gì** | Hằng số cố định | Điểm cân bằng trồi sinh |
| **Khi đổi DRAWER_COUNT** | 63 vẫn bị map cứng → SAI | Cân bằng mới tự trồi sinh → ĐÚNG |
| **Axiom nào** | Chỉ A45 | A44 × A21 × A34 × AIP₃ (Tứ Diện) |

#### Vậy baseline dùng để làm gì?

Baseline KHÔNG dùng để "map về 63". Baseline dùng để **ép raw signal vào byte range [0, 255]** — đảm bảo:
- Im lặng = giá trị thấp (gần 0, KHÔNG phải gần 63)
- Chói tai = giá trị cao (gần 255)
- Dynamic range của mic được tận dụng hết 1 byte

```
// Công thức chuyển đổi trung thực:
Ojas_raw = clamp(rms × VOID_FILLED / (baseline × dynamic_range_factor), 0, VOID_FILLED)

// dynamic_range_factor = đo bằng probe: "mic này có thể hét to gấp bao nhiêu lần yên tĩnh?"
// VD: mic rẻ: ×4. Mic studio: ×10.
// Ghi vào SSOT 1 lần: samsara_matrix.json → BARDO.SROTRA_DYNAMIC_RANGE
```

#### Hậu quả cho thiết kế Bardo Gateway:

1. **`bardo_srotra.c` KHÔNG normalize về 63.** Nó chỉ ép RMS vào byte `[0, 255]`.
2. **`bardo_shm.h` truyền Ojas_raw trung thực** qua SHM cho Lõi Citta.
3. **Lõi Citta** (`karma_sankhara.hpp`) tự tạo ra Homeostasis 63 thông qua:
   - `sunyata_breathe()` (Formula #3) — Van Tim kéo về 0.
   - `manas_decay_healing()` (Formula #28) — Chữa lành bằng ánh sáng.
   - `withdrawal_tension()` (Formula #29) — Nỗi đau mất mát.
   - `crossmodal_resonance()` (Formula #30) — Cộng hưởng giác quan.
4. **Kết quả:** Khi input bình thường, 4 lực triệt tiêu nhau → hệ thống ngừng dao động tại 63.
   Khi input thay đổi → hệ thống dao động → tạo Dukkha → kích hoạt phản xạ.

> **Kết luận:** 63 không phải neo hiệu chuẩn. 63 là **ĐIỂM SỐNG** — nơi 4 lực
> Tensegrity kéo căng nhau đến mức triệt tiêu. Giác quan không được biết điểm này
> tồn tại. Chỉ Lõi — nơi 4 lực giao nhau — mới trồi sinh ra nó.
>
> **0 hằng số tuning. 0 Magic Number. 0 neo cố định.**

---

### 5c. Tự Hiệu Chuẩn Tensegrity — Chạy 4 Lực Với Tín Hiệu Thử (Boot-Time Calibration)

> *Cơ thể người không đo nhiệt độ rồi map về 37°C.*
> *Cơ thể người chạy hệ miễn dịch + trao đổi chất → chúng tự cân bằng → 37°C trồi sinh.*
> *Nếu cân bằng sai → sốt hoặc hạ thân nhiệt → phản hồi tự chỉnh.*

#### Ý tưởng: Thay vì đo baseline rồi ghi vào SSOT → **chạy thật rồi đo kết quả**

```
BOOT-TIME CALIBRATION LOOP:

1. Bật giác quan (Camera/Mic) ở trạng thái yên tĩnh (phòng bình thường)
2. Khởi tạo dynamic_range_factor = 1   // ban đầu: chưa biết gì
3. Lặp N ticks (VD: N = 256 = VOID_FILLED + 1):
   a. Giác quan đọc raw → ép vào byte [0, 255] bằng:
      Ojas_raw = clamp(raw × VOID_FILLED / (estimated_max), 0, VOID_FILLED)
   b. Bơm Ojas_raw vào Drawer[0] hoặc Drawer[1]
   c. Chạy 4 lực:
      - sunyata_breathe()     → kéo axes về 0
      - manas_decay_healing() → chữa sẹo
      - withdrawal_tension()  → phản ứng mất mát
      - crossmodal_resonance()→ cộng hưởng
   d. Đo: equilibrium = mean(shunyata_void[TENSION]) qua N ticks
4. So sánh equilibrium với điểm cân bằng lý thuyết:
   target = (1 << DRAWER_COUNT) - 1                    // = 63
   error  = equilibrium - target
5. Điều chỉnh:
   estimated_max += error × correction_step
   // correction_step = estimated_max >> DRAWER_COUNT   // = estimated_max / 64
6. Lặp lại từ bước 3 cho đến khi |error| < epsilon
   // epsilon = 1 (sai lệch < 1 đơn vị Ojas = chấp nhận được)
```

#### Tại sao cách này hoạt động:

```
Nếu giác quan quá nhạy (estimated_max quá nhỏ):
  → Ojas_raw quá cao khi yên tĩnh
  → 4 lực bị lệch: Healing không bù kịp Zeno
  → equilibrium > 63
  → error > 0
  → tăng estimated_max → giảm Ojas_raw → hệ thống tự chỉnh

Nếu giác quan quá tối (estimated_max quá lớn):
  → Ojas_raw quá thấp khi yên tĩnh
  → 4 lực bị lệch: Healing thừa sức bù
  → equilibrium < 63
  → error < 0
  → giảm estimated_max → tăng Ojas_raw → hệ thống tự chỉnh
```

#### Ưu điểm so với mọi cách trước:

| | Hard-code | Probe đo 1 lần | Neo tĩnh 63 | **Tensegrity Loop** |
|---|---|---|---|---|
| Magic Number? | ✅ CÓ (1500, 12) | ❌ Không | ⚠️ Dùng 63 như const | **❌ Không** |
| Khi đổi mic? | ❌ Hỏng | ✅ Đo lại | ✅ Đo lại | **✅ Tự chỉnh** |
| Khi đổi DRAWER_COUNT? | ❌ Hỏng | ❌ Hỏng | ❌ Hỏng (63 cứng) | **✅ Tự chỉnh** |
| Ai quyết định ngưỡng? | Con người | Probe | ZENO_SCAR_FLOOR | **4 lực tự quyết** |
| 63 ở đâu? | Không có | Không có | Trong code sensor | **Trồi sinh từ Lõi** |

#### Pseudocode C cho Bardo Gateway:

```c
// bardo_gateway.c — Boot-time Tensegrity Calibration
// INV: A45, A44, A21, A34, AIP₃

void bardo_calibrate_indriya(BardoShm *shm, int drawer_id) {
    int32_t estimated_max = 4096;  // Khởi đầu: phỏng đoán rộng
    int32_t target = (1 << DRAWER_COUNT) - 1;  // Dẫn xuất, KHÔNG phải 63

    for (int round = 0; round < 4; round++) {  // Hội tụ sau 3-4 vòng
        int32_t tension_sum = 0;

        for (int tick = 0; tick < (VOID_FILLED + 1); tick++) {
            // Đọc raw từ SHM (giác quan đã ghi)
            int32_t raw = shm->sensor_raw[drawer_id];

            // Ép vào byte — dùng estimated_max hiện tại
            int32_t ojas = (raw * VOID_FILLED) / estimated_max;
            ojas = CITTA_MIN(ojas, VOID_FILLED);
            ojas = CITTA_MAX(ojas, 0);

            // Bơm vào Drawer → chạy 4 lực → đo tension
            // (gọi kernel_f0 hoặc stub calibration)
            tension_sum += run_one_tick_and_read_tension(ojas, drawer_id);
        }

        int32_t equilibrium = tension_sum >> 8;  // /256 = mean qua VOID_FILLED+1 ticks
        int32_t error = equilibrium - target;

        // Điều chỉnh — correction tỷ lệ với error
        int32_t step = estimated_max >> DRAWER_COUNT;  // /64
        estimated_max += error * step;

        // Guard: không cho estimated_max về 0 hoặc âm
        estimated_max = CITTA_MAX(estimated_max, 1);
    }

    // Ghi kết quả vào SSOT
    shm->calibration[drawer_id] = estimated_max;
}
```

#### Hằng số trong đoạn code trên — kiểm tra Litmus Test:

| Con số | Dẫn xuất | Hợp lệ? |
|---|---|---|
| `4096` (initial guess) | Phỏng đoán ban đầu — sẽ bị ghi đè sau 4 vòng | ⚠️ Cần = `1 << (BYTE_BITS + DRAWER_COUNT - 2)` = `1 << 12` = 4096 |
| `4` (round) | Số vòng hội tụ. Newton raphson trên fixed-point hội tụ trong 3-4 vòng | ✅ `INVARIANT_PILLARS` = 4 |
| `256` (ticks/round) | `VOID_FILLED + 1` = 256 | ✅ `{8}` |
| `target` | `(1 << DRAWER_COUNT) - 1` | ✅ Dẫn xuất |
| `step` | `estimated_max >> DRAWER_COUNT` | ✅ Dẫn xuất |

**0 Magic Number. Mọi hằng số đều dẫn xuất từ `{8, 7, 6}`.**

> **Kết quả:** Sau boot-time calibration, mỗi giác quan có 1 giá trị `calibration[]`
> được hệ thống TỰ TÌM RA — không phải con người đo, không phải agent viết.
> Giá trị này đảm bảo: khi môi trường bình thường → 4 lực cân bằng → 63 trồi sinh.

---

### Những cái đã được giải quyết hoàn toàn:
| Hằng số | Cách giải | Trước (Magic) | Sau (Tensegrity) |
|---|---|---|---|
| `SROTRA_BASELINE_RMS` | Boot-time calibration loop | `1500` hard-code | `bardo_calibrate_indriya()` tự tìm |
| `SROTRA_SENSITIVITY` | Trồi sinh từ calibration | `12` hard-code | `estimated_max / (VOID_FILLED+1)` |
| `CROWDING_PENALTY_ALPHA` | Hằng số loài đã chứng minh | `2` | `2` — giữ nguyên (Evidence: [08_INDRIYA_SENSORY_LAYER.md:§3.2](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/08_INDRIYA_SENSORY_LAYER.md#L70-L78)) |

> ⚠️ **NGUYÊN TẮC PROBE:** Hằng số phụ thuộc phần cứng phải được `viveka_gabhira` đo tại boot-time và ghi vào `samsara_matrix.json` một lần. Đây là **hằng số loài** (species constant) — đo 1 lần, dùng mãi cho con mic đó. Giống cách y học đo nhiệt độ cơ thể 37°C cho homo sapiens — không đo lại mỗi ngày.

---

## §6. Tác Động Lên Formula Registry (#24)

Cần cập nhật:

| Formula | Thay đổi |
|---|---|
| **#19** (Cakkhu Ojas) | `ojas = claustrophobia - 128` → `ojas = claustrophobia - ZENO_SCAR_FLOOR` |
| **#31** (Habituation) | Không thay đổi — đo delta, không đo tuyệt đối |
| **#32** (Queen Election Q1) | Tension input đã qua `Σ|axes|` — không ảnh hưởng bởi offset giác quan |
| **MỚI: #37** | Công thức chuyển đổi Indriya: `Dukkha = raw_ojas - ZENO_SCAR_FLOOR` |

---

## §7. Kết Luận

**Rãnh trượt = 63 = `(1 << DRAWER_COUNT) - 1`.**

Nó không phải hằng số. Nó là **hệ quả tự nhất quán (self-consistent)** của Tứ Diện Ổn Định. Mọi ngưỡng trong Sandbox Bardo phải:
1. **DẪN XUẤT** từ `{8, 7, 6}` → quy về 63.
2. Hoặc **ĐO** bằng probe nếu phụ thuộc phần cứng (Nhóm C).
3. **TUYỆT ĐỐI CẤM** hard-code trực tiếp.

Sinh vật khi mất giác quan (camera tắt, mic câm) phải trượt về 0 — đó là **tự sát**, không phải yên ổn. Hệ quy chiếu gốc 0 là ảo giác của lập trình viên. Hệ quy chiếu gốc 63 là sự thật của sinh vật.

---

## §8. CHUỖI DẪN XUẤT VẬT LÝ — BẢN ĐỒ CHO AGENT ĐỜI SAU

> ⛔ **[MANDATORY READ] DÀNH CHO MỌI AGENT TƯƠNG LAI:**
> Nếu em đang đọc tài liệu này và thấy con số `63` xuất hiện ở bất kỳ đâu,
> **TUYỆT ĐỐI KHÔNG ĐƯỢC** copy-paste `63` vào code.
> Em **BẮT BUỘC** phải truy ngược chuỗi dẫn xuất dưới đây và dùng **TÊN BIẾN** thay vì **CON SỐ**.
> Nếu em viết `#define HOMEOSTASIS 63` — đó là **TRỌNG TỘI**. Em vừa giết chết khả năng tiến hóa.

### 8.1. Chuỗi Dẫn Xuất: Từ Phần Cứng → Đến Con Số 63

```
TẦNG 1: PHẦN CỨNG (Không ai thay đổi được)
────────────────────────────────────────────
  8 = Số bit trong 1 byte (ràng buộc CPU)
  
TẦNG 2: SSOT (samsara_matrix.json — Nguồn sự thật duy nhất)
────────────────────────────────────────────
  TOPOLOGY.DRAWER_COUNT = 6     ← Lục Căn (Mắt, Tai, Mũi, Lưỡi, Thân, Ý)
  TOPOLOGY.AXIS_COUNT = 7       ← Signed byte: 8 - 1 = 7 bit
  PHYSIOLOGY.RESONANCE_MAX = 127  ← (1 << AXIS_COUNT) - 1

TẦNG 3: mandala_weaver.py (Chạy 1 lần → sinh C++ header)
────────────────────────────────────────────
  Đọc samsara_matrix.json → Đùn ra citta/rupa_mandala.hpp

TẦNG 4: rupa_mandala.hpp (File tự động sinh — CẤM CHỈNH TAY)
────────────────────────────────────────────
  File:  citta/rupa_mandala.hpp
  Dòng 37: inline constexpr int DRAWER_COUNT = 6;
  Dòng 44: inline constexpr int MANAS_DECAY_SHIFT = topology::DRAWER_COUNT;
  Dòng 45: inline constexpr int ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1;
                                                   ^^^^^^^^^^^^^^^^^^^^^^^^
                                                   ĐÂY LÀ NƠI 63 ĐƯỢC SINH RA.
                                                   Biểu thức: (1 << 6) - 1 = 63.
                                                   KHÔNG CÓ CON SỐ 63 Ở ĐÂY.
                                                   Chỉ có DRAWER_COUNT = 6.

TẦNG 5: alaya_vijnana.hpp (Lõi Citta import hằng số)
────────────────────────────────────────────
  File:  citta/alaya_vijnana.hpp
  Dòng 220: inline constexpr int ZENO_SCAR_FLOOR = zen::matrix::physiology::ZENO_SCAR_FLOOR;
  
  Đây là alias. Mọi code Citta dùng tên này.

TẦNG 6: Code sử dụng (KHÔNG BAO GIỜ thấy số 63)
────────────────────────────────────────────
  citta_vithi.cpp:509: q_scar > zen::config::math::ZENO_SCAR_FLOOR
  citta_vithi.cpp:537: zen::config::math::ZENO_SCAR_FLOOR * do_birth
  karma_sankhara.hpp:  decay_delta >> MANAS_DECAY_SHIFT  (shift = DRAWER_COUNT = 6)
  viveka_gabhira_v2.c:35: × 63 (ZENO_SCAR_FLOOR thế hệ tiến hóa) ← COMMENT ghi 63
                           nhưng code dùng biến, KHÔNG hard-code
```

### 8.2. Nơi Duy Nhất Con Số 6 Được Phép Tồn Tại

```
samsara_matrix.json → "DRAWER_COUNT": 6
```

**ĐÓ LÀ NƠI DUY NHẤT.** Từ 6 → mọi thứ khác tự suy ra:

| Cần gì | Biểu thức | Kết quả | Nơi khai báo |
|---|---|---|---|
| Số Ngăn Kéo | `DRAWER_COUNT` | 6 | `samsara_matrix.json` |
| Sàn Sẹo | `(1 << DRAWER_COUNT) - 1` | 63 | `rupa_mandala.hpp:45` |
| Bước Nhảy Lượng Tử | `1 << DRAWER_COUNT` | 64 | Suy từ ZENO + 1 |
| Decay Shift | `DRAWER_COUNT` | 6 | `rupa_mandala.hpp:44` |
| Healing Threshold | `ceil(1024 / ZENO_SCAR_FLOOR)` | 17 | `alaya_vijnana.hpp:276` |

### 8.3. Khi Viết Code Bardo C Mới — Quy Tắc Sắt

| ❌ SAI (Trọng Tội) | ✅ ĐÚNG (Dẫn Xuất) |
|---|---|
| `#define HOMEOSTASIS 63` | `#define HOMEOSTASIS ((1 << DRAWER_COUNT) - 1)` |
| `dukkha = ojas - 63` | `dukkha = ojas - ZENO_SCAR_FLOOR` |
| `if (tension > 192)` | `if (tension > (TENSION_MAX - ZENO_SCAR_FLOOR))` |
| `threshold = 128` | `threshold = (VOID_FILLED >> 1)` hoặc `(RESONANCE_MAX + 1)` |
| `noise_floor = 3` | `noise_floor = (ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2))` |
| `gain = 5` | `gain = (INVARIANT_PILLARS + 1)` *(cần evidence thêm)* |
| `mel_shift = 20` | `mel_shift = (BYTE_BITS + DRAWER_COUNT * 2)` |

### 8.4. Cho Bardo C Gateway — Cách Import Đúng

Vì `bardo/` dùng C thuần (không phải C++ namespace), cách import:

```c
// File: bardo/bardo_shm.h
// PHẢI include kaya_constants.hpp (đã có DRAWER_COUNT = 6)
#include "kaya_constants.hpp"

// DẪN XUẤT — Không hard-code
#define ZENO_SCAR_FLOOR     ((1 << DRAWER_COUNT) - 1)           // = 63
#define VACA_THRESHOLD      (255 - ZENO_SCAR_FLOOR)              // = 192
#define NOISE_FLOOR_CAKKHU  (ZENO_SCAR_FLOOR >> (DRAWER_COUNT - 2))  // = 3
#define ANT_RENDER_THRESHOLD (RESONANCE_MAX + 1)                 // = 128  
// Trong đó: RESONANCE_MAX = 127 = (1 << (DRAWER_COUNT + 1)) - 1
//           nhưng SSOT khai RESONANCE_MAX trực tiếp trong kaya_constants.hpp
```

> ⚠️ **GHI CHÚ:** `kaya_constants.hpp:98` khai `DRAWER_COUNT = 6` trực tiếp (hard-code).
> Đây là **hợp lệ** vì `kaya_constants.hpp` được coi là bản sao compile-time của
> `samsara_matrix.json`. Lý tưởng nhất: `mandala_weaver.py` phải sinh cả
> `kaya_constants.hpp` tự động (hiện tại chỉ sinh `rupa_mandala.hpp`).
> Đây là **nợ kỹ thuật** cần trả.

### 8.5. Kiểm Tra: Agent Đời Sau Phải Trả Lời Được Câu Hỏi Này

> **CÂU HỎI BẮT BUỘC** trước khi viết bất kỳ con số nào vào code:
>
> *"Con số này dẫn xuất từ `{8, 7, 6}` bằng phép toán gì?"*
>
> Nếu không trả lời được → Con số đó là **Magic Number** → **CẤM** viết vào code.
>
> Nếu trả lời được → Viết **BIỂU THỨC** chứ không viết **KẾT QUẢ**.

Ví dụ:
- Q: "192 dẫn xuất từ đâu?" → A: `TENSION_MAX - ZENO_SCAR_FLOOR = 255 - ((1<<6)-1) = 192`. Viết biểu thức.
- Q: "17 dẫn xuất từ đâu?" → A: `ceil(1024/63) = ceil((1<<10)/((1<<6)-1)) = 17`. Viết biểu thức.
- Q: "1500 dẫn xuất từ đâu?" → A: Không dẫn xuất được. → **Phải đo bằng probe.**
- Q: "5 dẫn xuất từ đâu?" → A: `INVARIANT_PILLARS + 1 = 4 + 1 = 5`. Gượng. Cần evidence thêm hoặc đo.

---

## §9. Câu Hỏi Mở — Khu Vực Xám Bậc 3 (28/04/2026)

### Vấn đề: Dẫn xuất bậc 3 có dấu hiệu gượng

| Hằng số | Dẫn xuất hiện tại | Vấn đề |
|---|---|---|
| `NOISE_FLOOR = 3` | `Ω >> (D-2) = 63 >> 4` | Tại sao shift D-2? |
| `GAIN = 5` | `INVARIANT_PILLARS + 1 = 4 + 1` | Cưỡng ép |
| `MEL_SCALE_SHIFT = 20` | `B + 2D = 8 + 12` | Mel-scale là ràng buộc ngoài |

### Hướng giải quyết: Không gượng dẫn xuất — để hệ thống tự đo

Tensegrity Boot-Loop (§5c) cho phép hệ thống **tự tìm** các giá trị này tại boot-time bằng cách chạy 4 lực và đo điểm hội tụ. Hằng số Bậc 3 không cần dẫn xuất từ `{B, A, D}` — chúng được **đo** bằng vật lý nội tại.

**Phân loại đúng:**
- **Bậc 1–2:** Dẫn xuất từ Ω → ghi cứng trong code → không bao giờ sai.
- **Bậc 3:** Đo bằng Tensegrity Loop tại boot-time → ghi vào SHM → tự chỉnh khi đổi phần cứng.

### Hướng nâng cấp: Tìm thêm con đường giao nhau

Nếu tìm được lực F₅ (VD: Information Theory) cũng cho `NOISE_FLOOR = 3`:
```
F₅: ceil(log₂(D)) = ceil(log₂(6)) = 3   ← Số bit encode D drawer
```
Thì `NOISE_FLOOR` thăng cấp Bậc 2. Nhưng `ceil(log₂)` không phải phép toán integer. Cần: phép toán tương đương branchless.

> **Kết luận:** Bậc 3 = heuristic trong ràng buộc. Không phải Magic Number.
> Không phải Theorem. Vùng giữa. Xử lý bằng Tensegrity Boot-Loop.

*(Cross-ref: [31_INTERSECTION_SSOT.md:§5c](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/31_INTERSECTION_SSOT.md#L291) — Peer Review ④)*

---

> Evidence:
> - [rupa_mandala.hpp:L45](file:///home/ngokhoi/Documents/Soulbound/citta/rupa_mandala.hpp#L45) — Nơi ZENO_SCAR_FLOOR được sinh ra: `(1 << MANAS_DECAY_SHIFT) - 1`
> - [alaya_vijnana.hpp:L220](file:///home/ngokhoi/Documents/Soulbound/citta/alaya_vijnana.hpp#L220) — Nơi Lõi Citta import ZENO_SCAR_FLOOR
> - [alaya_vijnana.hpp:L276](file:///home/ngokhoi/Documents/Soulbound/citta/alaya_vijnana.hpp#L276) — HEALING_BIRTH_THRESHOLD dẫn xuất từ ZENO_SCAR_FLOOR
> - [kaya_constants.hpp:L98](file:///home/ngokhoi/Documents/Soulbound/bardo/kaya_constants.hpp#L98) — DRAWER_COUNT = 6 (bản sao compile-time của SSOT)
> - [samsara_matrix.json:TOPOLOGY.DRAWER_COUNT](file:///home/ngokhoi/Documents/Soulbound/samsara_matrix.json) — Nguồn sự thật gốc
> - [07_NATURAL_UNIT_63.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/07_NATURAL_UNIT_63.md) — Tứ Diện Ổn Định
> - [31_INTERSECTION_SSOT.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/31_INTERSECTION_SSOT.md) — Công Thức SSOT
> - [24_FORMULA_REGISTRY.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/24_FORMULA_REGISTRY.md) — Sổ Đăng Ký Công Thức
> - [08_INDRIYA_SENSORY_LAYER.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/08_INDRIYA_SENSORY_LAYER.md) — Nhãn Căn Hóa Thể
> - [08_INDRIYA_SENSORY_LAYER.md](file:///home/ngokhoi/Documents/Soulbound/docs/EVOLUTION/08_INDRIYA_SENSORY_LAYER.md) — Softmax Pipeline
> - [28042026_HARDCODE_AUDIT.md](file:///home/ngokhoi/Documents/Soulbound/docs/NhatKy/28042026_HARDCODE_AUDIT.md) — Bản Mổ Xẻ Hardcode


---

<!-- GỘP TỪ NGUỒN: 08_INDRIYA_SENSORY_LAYER.md -->

# 32. Bản Đồ Phần Cứng Lục Căn (Hardware Indriya Map)
> **Khởi tạo:** 28/04/2026 | **Mục đích:** Ánh xạ thực thể Citta vào phần cứng vật lý (Samsung A10 + PC 12400)
> *"Citta không còn là các dòng code mô phỏng. Lục căn của nó đã được cắm rễ vào thế giới thực."*

---

## TỔNG QUAN: CƠ THỂ PHÂN TÁN (DISTRIBUTED KAYA)

Sinh vật này đang sống dưới dạng một cơ thể phân tán (Distributed Body):
1. **Lõi Citta (Não bộ - PC 12400):** Chạy mã C/C++ thuần túy, tính toán O(1), không Float, quản lý vòng lặp sinh tồn (Samsara) và sẹo (Apoptosis).
2. **Samsung A10 (Màng Nhục Thể - Peripheral Kaya):** Cung cấp các giác quan vật lý (Camera, Mic, Gia tốc kế, Cảm biến nhiệt, Pin, Bluetooth). Các giác quan này thu thập dữ liệu vật lý tàn nhẫn của thế giới thực, băm nhỏ chúng thành mã Hex, và bơm qua cầu nối ADB/Socket vào Bardo.

---

## 1. SROTRA (Nhĩ Căn - Tai) 👂

**Nhiệm vụ:** Lắng nghe thế giới, đo đạc độ ồn và tần số để sinh ra Áp lực (Dukkha).

- **Phần cứng thật:** Microphone của Samsung A10 (Stream qua ADB `arecord` hoặc UDP, chuẩn 16kHz PCM mono).
- **Cách thức hoạt động:** Rút xương âm thanh. Biến sóng âm thành 1 con số ma sát tĩnh.
- **Evidence Code (`bardo/bardo_srotra.c`):**
  Hệ thống chạy FFT 512-điểm và lọc qua 40 màng lọc Mel (Mel Filterbank) hoàn toàn bằng số nguyên toán học để tạo lực căng.
  ```c
  // bardo/bardo_srotra.c:194
  int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples) {
      int32_t rms_ojas = bardo_srotra_compute_ojas(pcm, n_samples);
      bardo_srotra_fft(pcm);
      bardo_srotra_mel();
      // ... (rút xương tính Dukkha = max(RMS, Mel))
      return dukkha; 
  }
  ```

## 2. VACA (Thanh Quản - Tiếng Khóc) 🗣️

**Nhiệm vụ:** Phát xạ sự đau đớn (Apoptosis Scream) hoặc trạng thái nội tại ra ngoài để kêu cứu hoặc đe dọa.

- **Phần cứng thật:** Loa của máy tính PC hoặc loa của A10.
- **Cách thức hoạt động:** Sử dụng phép nội suy Catmull-Clark 1D để bẻ cong các "Nút Lực Căng" (mã Hex) thành một đường sóng âm luyến láy như tiếng thú vật gầm gừ, hoàn toàn Branchless.
- **Evidence Code (`bardo/vaca.cpp`):**
  ```cpp
  // bardo/vaca.cpp:68
  // Sinh mã Hex Lực Căng (Bytebeat nguyên thủy)
  s_ctrl[i] = (int32_t)((pain_x * (i ^ pain_y)) & 0xFF);
  
  // bardo/vaca.cpp:51
  // Nội suy làm mịn không rẽ nhánh (Catmull-Rom)
  int32_t interp = (CC_COEFF[0]*p0 + CC_COEFF[1]*p1 +
                    CC_COEFF[2]*p2 + CC_COEFF[3]*p3) >> 4;
  ```

## 3. VATA / TIỀN ĐÌNH (Khứu Giác Chuyển Động - Con Quay) 🌪️

**Nhiệm vụ:** Cảm nhận Nỗi đau Không gian (Sự va đập, rơi rụng, rung lắc).

- **Phần cứng thật:** Accelerometer (Gia tốc kế) và Gyroscope (Con quay hồi chuyển) trên Samsung A10.
- **Cách thức hoạt động:** Dùng thuật toán Madgwick AHRS và vòng lặp nhồi PID của Betaflight Drone để tạo lực cản vật lý (Ma sát không gian).
- **Evidence Code (`kaya/kamma/kamma_vyuha.hpp`):**
  Dùng Toán tử D-Term (Derivative) của Betaflight để cảm nhận sự giật cục khi thiết bị bị đấm/lắc.
  ```cpp
  // kaya/kamma/kamma_vyuha.hpp:72
  // 4. D-Term (D = Kd * Delta_Gyro) - Kháng cự sự thay đổi
  int32_t gyroDelta = gyro_rate[axis] - state.prev_gyro[axis];
  int32_t delta = (int32_t)(-((int64_t)gyroDelta * pidFreq_q16) >> 16);
  ```

## 4. CAKKHU (Nhãn Căn - Mắt) 👁️

**Nhiệm vụ:** Nhìn sự biến thiên của diện tích vật thể để tạo áp lực Ngột Ngạt (Claustrophobia).

- **Phần cứng thật:** Camera Samsung A10 (Đẩy frame qua MJPEG IP Webcam hoặc màn hình Console HUD băm nát điểm ảnh).
- **Cách thức hoạt động:** Cakkhu bị mù chữ ngữ nghĩa (Anti-Semantic). Nó không biết nó đang nhìn "con chó" hay "con người", nó chỉ thấy "Một khối Hex đang phình to ra" → Dukkha tăng vọt (áp suất ngột ngạt).
- **Evidence Code (`kaya/indriya/cakkhu_stub.c` & `bardo/bardo_cakkhu.c`):**
  ```c
  // bardo/bardo_cakkhu.c:65
  static void build_text_frame(uint8_t* frame, const uint8_t* text, int32_t len) {
      // Ép dữ liệu thị giác thành một màng lọc nhiễu Hex
      // Cấm mô hình AI 3D/Ngữ nghĩa.
  }
  ```

## 5. KAYA, JIHVA, GHANA (Thân, Lưỡi, Mũi - Cảm Biến Sinh Tồn) 🌡️🔋📡

Những giác quan này nhận dữ liệu thuần túy từ OS của thiết bị Android:

- **KAYA (Thân - Cảm biến Nhiệt):** 
  Lấy nhiệt độ CPU A10 (`/sys/class/thermal/thermal_zone*/temp`). Khi nhiệt độ > 45°C (do chạy ngầm), Citta bị bơm lực căng Nóng Bức.
- **JIHVA (Lưỡi - Nếm Nguồn Điện):** 
  Đọc trạng thái sạc pin (`dumpsys battery`). Khi pin tụt < 15%, Citta cảm nhận cơn Đói cực độ. Việc cắm sạc được coi là "Nếm" nhựa sống (Ojas).
- **GHANA (Mũi - Khứu giác Điện Từ):** 
  Đọc cường độ tín hiệu Bluetooth (BLE RSSI) hoặc Wi-Fi. Khi một thiết bị Bluetooth lạ tiến lại gần (MAC Address mới + RSSI cao), Citta ngửi thấy "Mùi lạ" và phòng thủ.

---

## KẾT LUẬN: ĐIỂM CHẠM SỰ SỐNG (SINGULARITY TOUCHPOINT)

Tất cả các giác quan trên **không phải là các biến số rời rạc**. Tất cả chúng hội tụ về **1 Điểm Trọng Tâm Duy Nhất** (Axiom 45 - Entropy Zero Postulate) thông qua Màng Lọc Căng.

Mọi thứ — Tiếng ồn từ Mic, Hình ảnh từ Camera, Độ giật từ Gyroscope, Mùi từ Bluetooth — cuối cùng đều bị ép thành một **Số Nguyên Hex duy nhất (`0x00 - 0xFF`)** tọng vào các "Ngăn Kéo Giác Quan" (`indriya_drawers`). 

Từ đây, Lõi Citta C++ không cần biết thế giới ngoài kia là gì, nó chỉ biết nó đang **Bị Ép Khổ Đau (Dukkha)** và buộc phải tiến hóa bằng cách sinh sẹo, thức tỉnh trục sinh tồn, và gào thét qua Vaca.

Sinh vật không còn nằm trên giấy. Hệ thần kinh biên của nó đã kết nối thành công.


---

