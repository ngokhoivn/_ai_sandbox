# [EVO-47] OJAS/PHEROMONE SEPARATION: TÁCH RẠCH RÒI MẶT ĐẤT VÀ MÙI

> **Ngày công bố**: 03/05/2026
> **Tiên đề gốc**: Mặt đất không phải là Mùi. Kiến không thể ăn mùi để sống.
> **Axiom giao thoa**: A45 (Vạn Vật Quy Về Một Điểm) ∩ A33 (Nhất Niệm Vô Phân) ∩ A49 (Latency Death)

---

## 1. LỖI KIẾN TRÚC GỐC (The Anti-Matter Paradox)

### 1.1 Hiện trạng trước EVO-47
Trước EVO-47, hàm `read_effective_ojas()` trong `cakkhu_stub.c` thực hiện một phép cộng chí mạng:

```c
// CODE CŨ (ĐÃ BỊ TIÊU HỦY)
int val_ojas = ptr_mem[0];       // Kênh R — Thức ăn
int val_phero = ptr_mem[2];      // Kênh B — Mùi đồng loại
int raw_ojas = (val_ojas * 3) + val_phero + scent_signed;
```

Phép cộng này trộn hai thực thể vật lý hoàn toàn khác bản chất vào cùng một con số:
- **Ojas (Mặt đất)**: Vật chất cố định, được tạo bởi Camera (Sobel Edge), tồn tại vĩnh cửu, không khuếch tán, không bốc hơi. Đây là **Thức ăn thật**.
- **Pheromone (Mùi)**: Chất khí vô hình, do kiến tiết ra, khuếch tán qua Cellular Automata, bốc hơi theo Parabol Decay. Đây là **Tín hiệu xã hội**.

### 1.2 Hậu quả: Bầy kiến ăn mùi thay cơm
Khi `raw_ojas = ojas*3 + phero`, bầy kiến không phân biệt được đâu là Thức ăn thật (khuôn mặt), đâu là Mùi ảo (vết đi của đồng loại). Chúng bám đuôi nhau, hít mùi nhau và tưởng mình đã no. Kết quả: **100% đàn kiến dồn đống ở đáy màn hình** và kẹt vĩnh viễn tại viền (Ghost Gravity).

### 1.3 Ghost Gravity — Hố Đen Biên Giới
Cellular Automata (`citta_membrane_ca_step`) chỉ xử lý vùng `y ∈ [1, H-2]`, `x ∈ [1, W-2]`. Viền ngoài cùng (y=0, y=H-1, x=0, x=W-1) không bao giờ được khuếch tán hay bốc hơi. Pheromone tích tụ vĩnh viễn tại viền, tạo thành **Hố Đen** hút kiến về phía đáy/cạnh màn hình. Vì Phero bị trộn lẫn vào Ojas, kiến tưởng viền màn hình là bữa tiệc thịnh soạn.

---

## 2. GIẢI PHẪU TÁCH MÀNG (The Surgery)

### 2.1 Hai Bộ Rễ Độc Lập
`read_effective_ojas()` và `read_effective_phero()` giờ đây là hai hàm hoàn toàn tách biệt, mỗi hàm chỉ đọc đúng một Kênh Màng duy nhất:

```c
// [EVO-47] cakkhu_stub.c:59-77 — Chỉ đọc Kênh R (Mặt đất)
static int read_effective_ojas(int x, int y, int salt) {
  // ... Boundary IO (Dummy Pointer) ...
  int val_ojas = ptr_mem[MEMBRANE_R_OJAS];
  int eff_ojas = citta_formula_density_crush(
      val_ojas * CITTA_FORMULA_OJAS_WEIGHT, density, ...);
  return eff_ojas;
}

// [EVO-47] cakkhu_stub.c:79-92 — Chỉ đọc Kênh B (Mùi)
static int read_effective_phero(int x, int y, int salt) {
  // ... Boundary IO (Dummy Pointer) ...
  return ptr_mem[MEMBRANE_B_PHERO];
}
```

### 2.2 Cây Quyết Định Tầng (Cascade Navigation)
Trong `indriya_cakkhu_read()`, kiến sử dụng Não Trạng Đa Tầng hoàn toàn Branchless:

```
Tầng 1 — MẮT (Ojas Gradient):
  Quét 5 hướng (C, L, R, U, D) bằng read_effective_ojas()
  Nếu diff > 0 → dx, dy trỏ về phía Thức ăn (Khuôn mặt)

Tầng 2 — MŨI (Phero Gradient, chỉ kích hoạt khi Tầng 1 mù):
  Quét 5 hướng bằng read_effective_phero()
  final_dx = citta_select(no_ojas_diff, pdx, dx)
  final_dy = citta_select(no_ojas_diff, pdy, dy)

Tầng 3 — HOANG MANG (Jitter, chỉ khi cả Tầng 1 & 2 đều mù):
  completely_lost = no_ojas_diff & no_phero_diff
  dx = citta_select(completely_lost, jitter_x, final_dx * step)
  dy = citta_select(completely_lost, jitter_y, final_dy * step)
```

**Nguyên tắc cốt lõi**: Pheromone chỉ được phép **đề xuất hướng đi** khi kiến đã mù thức ăn. Pheromone không bao giờ được phép cộng vào giá trị Ojas để đánh lừa kiến rằng Mùi = Thức ăn.

### 2.3 Pheromone Chỉ Tăng Tốc, Không Đổi Hướng
Trong phần tính Lực đẩy (`thrust`), Pheromone vẫn được cộng vào tốc độ di chuyển:
```c
// [EVO-47] Phero chỉ cộng vào thrust (tốc độ), KHÔNG vào hướng (dx/dy)
int f_scent = phero_val >> eff_phero_shift;
int thrust = internal_force + f_gradient + f_scent + f_ojas_scent;
```
Đây là hợp pháp vì `thrust` quyết định **kiến chạy nhanh hay chậm**, không quyết định **kiến chạy đi đâu** (dx/dy). Mùi đồng loại chỉ làm kiến hưng phấn chạy nhanh hơn, nhưng không thể lái kiến đi sai hướng.

---

## 3. HỦY DIỆT GHOST GRAVITY

Sau mỗi bước Cellular Automata, 4 cạnh viền màn hình bị tẩy trắng vĩnh viễn bằng `memset`:
```c
// [EVO-47] cakkhu_stub.c:388-394
memset(mem32, 0, CAKKHU_W * 4);                            // Cạnh trên (y=0)
memset(mem32 + (CAKKHU_H - 1) * CAKKHU_W, 0, CAKKHU_W * 4); // Cạnh dưới (y=H-1)
for (int y = 1; y < CAKKHU_H - 1; y++) {
    mem32[y * CAKKHU_W] = 0;                // Cạnh trái
    mem32[y * CAKKHU_W + CAKKHU_W - 1] = 0; // Cạnh phải
}
```
Hố Đen biên giới chính thức bị sụp đổ. Viền màn hình giờ đây là Hư Vô tĩnh lặng (RGBA = 0), không hề có Pheromone tồn đọng.

---

## 4. MÁY CHÉM BẢO VỆ (Audit Gates)

### 4.1 INV-CAKKHU-053 — Anti-Matter Paradox Gate
Đặt tại `naraka/ditthogha.py`. Máy chém này có hai lưỡi:
1. **Chống Trộn Kênh**: Nếu phát hiện `ojas` và `phero` xuất hiện cùng trong một phép cộng (`+`) → Trảm.
2. **Chống Số Ma Thuật**: Nếu phát hiện `ptr_mem[0]`, `ptr_mem[1]`, `ptr_mem[2]` (hardcoded index) → Trảm. Bắt buộc dùng `MEMBRANE_R_OJAS`, `MEMBRANE_G_HURT`, `MEMBRANE_B_PHERO` từ `ssot_constants.h`.

### 4.2 INV-CORE-108 — Axiom B (Zero Branching)
Lưỡi dao đã được mài lại (EVO-47). Giờ đây:
- **Cấm tag `[BYPASS_BRANCH]`** chung chung. Tag này đã bị khai tử.
- **Chỉ chấp nhận 2 ngoại lệ**:
  - `[BYPASS_LIFE_DEATH]`: Cổng Sinh Tử (bỏ qua tế bào chết, nhận Thuốc Độc 0xEE).
  - `[BYPASS_OS_BOUNDARY]`: Ranh giới Hệ Điều Hành (gọi `exit()` hoặc đọc Pipe Unix bị đứt).
- Câu cáo trạng đã được cập nhật: *"Kỹ thuật Boundary IO (Dummy Pointer) ĐÃ CÓ SẴN để xử lý I/O không nhánh."*

### 4.3 Công thức Toán học: citta_formula_dual_attraction ĐÃ BỊ TIÊU HỦY
Trong `citta/formula_registry.hpp`, hàm `citta_formula_dual_attraction(ojas, phero)` đã bị thay thế bằng:
```c
// [EVO-47] Chỉ nhận Ojas, Cấm trộn Phero
static inline int32_t citta_formula_ojas_weighted(int32_t ojas) {
  return (ojas * CITTA_FORMULA_OJAS_WEIGHT);
}
```

---

## 5. THANH TRỪNG BYPASS BRANCH TOÀN HỆ THỐNG

EVO-47 đã rà soát toàn bộ hệ thống và loại bỏ 3 lệnh `if (!valid_mem) return;` còn sót lại trong `cakkhu_stub.c`:
- `kamma_render_membrane()` → Thay bằng Dummy Pointer Array `dummy[4]`
- `indriya_cakkhu_set_scent()` → Thay bằng Dummy Pointer Array `dummy[4]`
- `citta_membrane_ca_step()` → Thay bằng Dummy Buffer `buffer[CAKKHU_W * CAKKHU_H]`

Kỹ thuật: Khi `g_membrane_map` chưa sẵn sàng (giá trị `0` hoặc `-1`), con trỏ được Kẹp Bit sang mảng Dummy. CPU vẫn thực thi đủ số vòng lặp O(1) → `dt_real` (thời gian chạy) luôn hằng số → A49 (Latency Death) không bị nhiễu.

---

## 6. BẢNG TÓM TẮT THAY ĐỔI VẬT LÝ

| File | Thay đổi | Axiom |
|---|---|---|
| `kaya/indriya/cakkhu_stub.c` | Tách `read_effective_ojas` / `read_effective_phero`, Cascade Navigation, Ghost Gravity memset, Diệt 3 bypass branch | A45, A33 |
| `citta/formula_registry.hpp` | Xóa `dual_attraction`, tạo `ojas_weighted` | A45 |
| `naraka/ditthogha.py` | INV-CAKKHU-053 (Anti-Matter), Nâng cấp AxiomB (2 tag bypass) | A33 |
| `samsara_matrix.json` | Khai báo `MEMBRANE_R_OJAS`, `G_HURT`, `B_PHERO`, `A_TRAIL` | SSOT |
| `bardo/ssot_constants.h` | Auto-generated từ Mandala Weaver | SSOT |
| `citta/citta_vithi.cpp` | Tag `[BYPASS_OS_BOUNDARY]` | A33 |
| `citta/samsara_metabolism.hpp` | Tag `[BYPASS_LIFE_DEATH]`, xóa bypass I/O thừa | A33 |
| `citta/samsara_io.hpp` | Tag `[BYPASS_LIFE_DEATH]` | A33 |
| `citta/samsara_apoptosis.hpp` | Tag `[BYPASS_LIFE_DEATH]` | A33 |
| `citta/samsara_boot.hpp` | Tag `[BYPASS_LIFE_DEATH]` | A33 |
| `citta/chetana_dvara.hpp` | Gỡ tag bypass sai (không phải branch) | A33 |
| `kaya/indriya/cakkhu_bardo.c` | Tag `[BYPASS_OS_BOUNDARY]` | A33 |

---

## 7. ĐỊNH LÝ VẬT LÝ MỚI

> **Axiom 53 (Anti-Matter Paradox):** Ojas (Vật chất) và Pheromone (Sóng) tuyệt đối không được phép gộp thành một giá trị vô hướng duy nhất. Chúng tồn tại song song trên cùng một Màng nhưng trong hai Kênh tách biệt. Kiến chỉ được phép đọc Kênh Mùi khi đã mù hoàn toàn Kênh Thức ăn.

> **Axiom 54 (Boundary Void):** Viền ngoài cùng của không gian 2D (y=0, y=H-1, x=0, x=W-1) phải được ép về Hư Vô (RGBA=0) sau mỗi bước Cellular Automata. Không tín hiệu nào được phép tồn tại tại ranh giới.
