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
// kaya_cakkhu_set_mass(i, (short)mass);
```
**Nguyên lý Einstein (Từng được kỳ vọng nhưng thất bại):**
- Từng hy vọng Năng lượng (Sẹo) uốn cong Không gian (Mật độ) sinh ra Lực Hấp Dẫn ảo.
- Thực tế: Hệ thống rớt vào Ảo Giác Thiên Đường, kẹt ở vận tốc Jitter và miễn nhiễm chết đói. Cấm tuyệt đối thao túng Mật độ Vật lý sai với thực tế số lượng cell.

### 3.6. Death Gate Unregister — Xóa Hố Đen Khi Cell Chết
**Dòng:** `citta_vithi.cpp:234-239 (Apoptosis)` và `citta_vithi.cpp:398-403 (A50 Self-Pruning)`
```cpp
void (*unreg_table[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_unregister};
unreg_table[do_unregister](i);  // Branchless function pointer dispatch
```
- Khi tế bào chết (Apoptosis hoặc bị A50 cắt bỏ), khối lượng sẹo của nó phải được xóa khỏi `g_density_map`.
- Nếu không xóa → Hố Đen Vĩnh Cửu (Ghost Gravity) — kiến bị hút vào điểm ma.
- Cơ chế: Dùng mảng function pointer `[noop, unregister]` để dispatch branchless (pattern giống `render_calls` tại dòng 244).

### 3.7. Death Gate Register — Đăng Ký Mật Độ Chọn Lọc
**Dòng:** `citta_vithi.cpp:101-109` | **Axiom:** INV-A33 Ngoại lệ 2
```cpp
if (is_alive) { kaya_cakkhu_register(i); }  // Chỉ cell sống mới chiếm mật độ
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
| `kaya_cakkhu_init` | `(int max_cells, void* retina_ptr)` | Khởi tạo Võng Mạc + Density Map + Pheromone Map |
| `kaya_cakkhu_read` | `(int cell_idx) → int` | MCMC di chuyển + trả Ojas thực tế |
| `kaya_cakkhu_register` | `(int cell_idx)` | Đăng ký mass vào Density Map (Boot) |
| `kaya_cakkhu_unregister` | `(int cell_idx)` | Xóa mass khỏi Density Map (Death) |
| `kaya_cakkhu_set_mass` | `(int cell_idx, short mass)` | Cập nhật Khối lượng Sẹo (branchless) |
| `kaya_cakkhu_set_ojas` | `(int ojas)` | Stub (chưa sử dụng) |
| `kaya_cakkhu_noop` | `(int cell_idx)` | Hàm rỗng cho function pointer dispatch |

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

> **Axiom Cross-ref:** Tài liệu cũ `21_CAKSU_ANATOMY.md` mô tả kiến trúc Ngũ Nhãn lý thuyết.
> Tài liệu này (`25_CAKKHU_PHYSARUM.md`) là **hiện thực hóa vật lý** của tầng Nhục Nhãn (Mamsa-Cakkhu) trong code thực tế.
