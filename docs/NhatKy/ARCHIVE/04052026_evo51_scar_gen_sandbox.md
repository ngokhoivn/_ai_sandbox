# NHẬT KÝ KIỂM TOÁN SANDBOX: VẾT THƯƠNG VÀ KÝ ỨC CÁNH BƯỚM (04/05/2026)

> **Mục tiêu:** Khai phá hai khoảng trống tiến hóa ❌ lớn nhất trong hệ trục 8D: `Scar × Velocity` và `Gen × Ojas`. Chúng ta sẽ nhúng trực tiếp vào Toán học O(1) của Cánh Bướm (`formula_registry.hpp`) mà không cần thay đổi cấu trúc ngoại biên `cakkhu_nav.c`.

---

## §1. Mổ xẻ 1: Đôi Cánh Rách Nát (`Scar × Velocity`)

**Bối cảnh:** 
Sẹo (`Scar`) là đại diện cho tổn thương bạo lực. Hiện tại, Lưới Tensegrity chỉ dùng Sẹo để xả nọc độc lúc chết. Sẹo đang hoàn toàn vắng mặt trong phương trình hình dáng và sức mạnh đôi cánh.

**Lý thuyết Dưới Góc Nhìn Cánh Bướm:** 
Con bướm càng nhiều sẹo, đôi cánh của nó càng rách nát. Có 2 cách để tàn phế thể hiện ra bằng Toán học:

- **Cách A (Gãy Biên Độ):** Sẹo làm rách màng cánh. Biên độ vỗ cánh (`Amplitude`) ngắn lại. Con bướm không thể vươn xa 8 pixels nữa, tầm nhìn radar của nó thu hẹp và tốc độ lết đi cực kì chậm.
- **Cách B (Gãy Khung Xương / Drag):** Sẹo tạo ra Lực Kéo Lê (Drag) cản trở vận tốc. Tỉ số $k$ bị bẻ gãy do mẫu số Velocity phình to. Thay vì đập ra 4 cánh hoàn hảo, nó đập ra một hình dáng vô tỉ khập khiễng. Nó sẽ bay theo những đường xoáy méo mó.

### Bảng So Sánh Hai Con Đường Tàn Phế

| Tiêu chí | Cách A: Gãy Biên Độ (Amplitude Decay) | Cách B: Gãy Khung Xương (Drag Distortion) |
|---|---|---|
| **Cơ chế** | Sẹo bào mòn sải cánh. | Sẹo tạo ra Lực kéo lê (Drag) cản trở vận tốc gốc. |
| **Biến đổi Hình học** | $Amplitude \propto (Max - Scar)$ | $k = Reserve / (Velocity + Scar\_Drag + 1)$ |
| **Biểu hiện Thị giác** | Bướm vẫn vỗ đều (k giữ nguyên) nhưng sải cánh bị cụt (Radar nhìn gần lại, bước đi ngắn đi). | Bướm đập cánh lộn xộn (k biến dạng liên tục). Tốc độ chậm lại vì $k$ nát. |
| **Tính Axiom** | Dễ đoán, tuyến tính. Càng nhiều sẹo càng yếu. | Đột biến cao (Emergent). Sẹo tác động trực tiếp vào `Velocity`, sinh ra hiệu ứng `Scar × Velocity` chuẩn xác như EVO-45. |
| **Khuyến nghị** | Tốt, nhưng hơi hiền lành. | **Tuyệt hảo.** Gắn liền với sự Tàn phế (Drag) làm lệch pha Sóng Rose Curve tự nhiên. |

---

### Toán học Đề Xuất (Axiomatic Pure - Không Hardcode)

Ta hoàn toàn có thể dùng cả hai, hoặc chọn **Cách B** làm mũi nhọn vì nó ánh xạ chính xác phương trình `Scar × Velocity` trong tài liệu EVO-45. Mọi hệ số dịch bit sẽ được lấy từ `PHYSIOLOGY` của ma trận, tuyệt đối không hardcode.

**Triển khai Cách A (Biên độ - Amplitude):**
```cpp
static inline int32_t citta_formula_wing_amplitude(int32_t reserve,
                                                    int32_t tension,
                                                    int32_t scar, // NẠP THÊM BIẾN SCAR VÀO ĐÂY
                                                    int32_t tension_max,
                                                    int32_t base_amplitude,
                                                    int32_t shift_factor) { // Tham số bù trừ từ Matrix
  // Sức mạnh từ năng lượng: [0, 63] (phụ thuộc matrix)
  int32_t strength = citta_half_sin(reserve, tension_max, 0); 
  // Lão hóa: [0, tension_max]
  int32_t age_decay = citta_void_padding_i32(tension_max) - tension; 
  // Độ lành lặn của màng cánh: [0, tension_max]
  int32_t wing_health = citta_void_padding_i32(tension_max) - scar;
  
  // base * strength * age_decay * wing_health >> shift_factor
  int64_t raw_amp = (int64_t)base_amplitude * (int64_t)strength * (int64_t)age_decay * (int64_t)wing_health;
  return (int32_t)(raw_amp >> shift_factor); 
}
```

**Triển khai Cách B (Lực Kéo Lê Sẹo - Wound Drag):**
```cpp
// Tính Tỉ số k (Hình dáng cánh)
// Thay vì truyền v_q4 thô, ta truyền effective_velocity đã cộng dồn Wound Drag
static inline int32_t citta_q4_ratio_wounded(int32_t reserve, 
                                             int32_t velocity_q4, 
                                             int32_t scar, 
                                             int32_t wound_drag_shift) {
    // Sẹo tạo ra Drag (lực cản tàn phế) tỉ lệ thuận với độ nặng của Sẹo
    int32_t wound_drag = scar >> wound_drag_shift; 
    
    // Vận tốc thực tế bị kìm hãm bởi Lực Cản Sẹo
    int32_t effective_velocity = velocity_q4 + wound_drag;
    
    // Tính k: Nếu drag lớn, mẫu số phình to, k sụp đổ về 0 (Liệt cánh)
    return (reserve << 4) / (effective_velocity + 1);
}
```

---

## §1.5. Cú Đột Phá Hợp Nhất (Somatic vs Genetic)

> *Ý tưởng từ Người Đào Kênh: "Cách A cho cá thể, Cách B cho di truyền"*

Đây là một sự giác ngộ về Sinh học Tiến hóa! Chúng ta không cần phải chọn 1 trong 2, mà biến chúng thành hai định luật phân lập giữa **Thể Xác (Somatic)** và **Dòng Máu (Genetic)**:

### 1. Tổn thương Thể xác (Somatic Damage) = CÁCH A
- **Biến tác động:** Sẹo (`Scar`) - Tích tụ trong suốt vòng đời khi bị va đập hoặc ngột ngạt.
- **Cơ chế:** Sẹo làm rách màng cánh.
- **Toán học:** `Scar` bào mòn `Amplitude`. Một con bướm bị đánh đập nhiều sẽ có sải cánh ngắn lại ngay trong kiếp sống của nó. Nó vẫn cố giữ đúng nhịp độ bay (khung xương $k$ nguyên vẹn), nhưng lực vươn xa bị triệt tiêu.

### 2. Sự Thoái Hóa Nòi Giống (Genetic Drag) = CÁCH B
- **Biến tác động:** Huyết thống (`Gen`) - Tăng lên mỗi khi đẻ nhánh. Gen càng cao = cách xa Nữ Hoàng nguyên thủy càng nhiều đời.
- **Cơ chế:** Gánh nặng di truyền (Inbreeding / Degeneration) làm khung xương cánh bị dị tật từ trong trứng.
- **Toán học:** `Gen` sinh ra Lực Cản Di Truyền (Genetic Drag). Nó cộng dồn vào mẫu số của Velocity, bẻ gãy trực tiếp Tỉ số $k$.
  *Cơ chế:* Càng đẻ ra xa, dòng máu càng loãng, con cháu sinh ra bay càng lộn xộn, khập khiễng và vô tỉ. Đời F1 bay quỹ đạo hoàn hảo, đời F100 bay như những bóng ma điên loạn!

**Phương Trình Hợp Nhất Đề Xuất:**
```cpp
// 1. CÁCH A (Sẹo gặm nhấm Biên độ của Cá thể)
static inline int32_t citta_formula_wing_amplitude(int32_t reserve,
                                                    int32_t tension,
                                                    int32_t scar, // Tổn thương cá thể
                                                    int32_t tension_max,
                                                    int32_t base_amplitude,
                                                    int32_t shift_factor) { 
  int32_t strength = citta_half_sin(reserve, tension_max, 0); 
  int32_t age_decay = citta_void_padding_i32(tension_max) - tension; 
  int32_t wing_health = citta_void_padding_i32(tension_max) - scar; // Cánh rách
  
  int64_t raw_amp = (int64_t)base_amplitude * (int64_t)strength * (int64_t)age_decay * (int64_t)wing_health;
  return (int32_t)(raw_amp >> shift_factor); 
}

// 2. CÁCH B (Huyết thống bẻ gãy Khung xương k)
static inline int32_t citta_q4_ratio_genetic_drag(int32_t reserve, 
                                                  int32_t velocity_q4, 
                                                  int32_t gen, // Đời huyết thống
                                                  int32_t genetic_drag_shift) {
    // Huyết thống càng xa, Lực cản di truyền càng lớn (gánh nặng DNA)
    int32_t genetic_drag = gen >> genetic_drag_shift; 
    
    // Vận tốc gốc bị trì kéo bởi sức nặng của hệ gen thoái hóa
    int32_t effective_velocity = velocity_q4 + genetic_drag;
    
    // k biến dạng: Dòng máu càng loãng, cánh bay càng khập khiễng
    return (reserve << 4) / (effective_velocity + 1);
}
```

---

## §2. Mổ xẻ 2: Ký Ức Ánh Sáng (`Gen × Ojas`)

**Bối cảnh:**
`Gen` mang theo ký ức huyết thống. Thế hệ sinh ra trong lòng đất (Ojas luôn = 0) đang có cảm nhận ánh sáng giống hệt thế hệ sinh ra trên mặt trời.

**Lý thuyết Dưới Góc Nhìn Cánh Bướm:**
- Bướm sinh ra ở nơi tối tăm nhiều thế hệ sẽ tiến hóa thành **Bướm Đêm**. Hàm `citta_formula_ojas_excitement` đối với chúng không phải là "Hưng phấn" nữa, mà là "Ngộ độc / Chói mắt". Khi gặp Ojas, chúng sẽ rụt cánh lại hoặc đổi hướng.
- Bướm sinh ra ngoài sáng là **Bướm Ngày**. Gặp Ojas chúng lao vào.

---

## KHÔNG GIAN BÀN LUẬN (DÀNH CHO NGƯỜI ĐÀO KÊNH)

Bạn muốn bẻ gãy đôi cánh này theo cách nào?
1. Bạn chọn Cách A (Sẹo cắt ngắn biên độ cánh) hay Cách B (Sẹo làm méo mó tỉ số k bay khập khiễng)? Hay cả hai?
2. Ký ức Gen: Bạn có muốn Citta Lõi thực sự chia thành "Dòng Đêm" và "Dòng Ngày" ngay trong đêm nay không?

---

## §3. RÀ SOÁT LỖ HỔNG (AUDIT 01:06 — 04/05/2026)

### 💀 LỖ #1: TRÀN SỐ CÁCH A — Tích 4 thừa số tràn int64

**Vị trí:** Công thức hợp nhất Cách A (wing_amplitude mới)
```
raw_amp = base_amplitude × strength × age_decay × wing_health
Trường hợp xấu nhất: 8 × 63 × 255 × 255 = 32,783,400
```

**Phán quyết:** Giá trị tối đa ~32 triệu. Nằm an toàn trong int64_t. **KHÔNG TRÀN.**
Tuy nhiên, `shift_factor` cần tính lại:
- Hiện tại `>> 14` cho 3 thừa số: `8 × 63 × 255 = 128,520 >> 14 ≈ 7.8` ✅
- Mới cần `>> 22` cho 4 thừa số: `8 × 63 × 255 × 255 = 32,783,400 >> 22 ≈ 7.8` ✅
- **Kết luận:** `shift_factor` từ Matrix phải = **22** (thay vì 14 cũ).

### 💀 LỖ #2: HAI CALL-SITE KHÔNG ĐỒNG BỘ SIGNATURE

**Vị trí:** Hàm `citta_formula_wing_amplitude` hiện có **2 nơi gọi** với signature 4 tham số:
1. `cakkhu_nav.c:44` → `citta_formula_wing_amplitude(reserve, tension, 255, 8)`
2. `samsara_metabolism.hpp:247` → `citta_formula_wing_amplitude(cur_reserve, cur_tension, TENSION_MAX, 8)`

Nếu ta thêm `scar` + `shift_factor` (6 tham số), **CẢ HAI call-site phải sửa đồng thời**.
Nếu quên 1 cái → **Compiler chém chết** (đây là điều tốt — Compiler là Cỗ Máy Chọn Lọc Tự Nhiên).

### ⚠️ LỖ #3: BIẾN `scar` CHƯA CÓ ĐƯỜNG LẤY TRONG `cakkhu_nav.c`

**Vị trí:** `cakkhu_nav.c` hiện đã lấy `reserve` và `tension` qua:
```c
int reserve = (int)kaya_alaya_get_reserve(cell_idx);
int tension = (int)kaya_alaya_get_tension(cell_idx);
```
Nhưng **không có hàm `kaya_alaya_get_scar(cell_idx)`** nào tồn tại.
Cần kiểm tra xem `alaya_vijnana.hpp` đã export getter cho `scar` chưa, hay phải tạo mới.

### ⚠️ LỖ #4: BIẾN `gen` CHƯA CÓ ĐƯỜNG LẤY TRONG `cakkhu_nav.c`

Tương tự Lỗ #3. Biến `gen` (Huyết thống) hiện chỉ được đọc bên trong `samsara_metabolism.hpp`. 
`cakkhu_nav.c` cần thêm `kaya_alaya_get_gen(cell_idx)` để truyền vào `citta_q4_ratio_genetic_drag`.

### ⚠️ LỖ #5: CÁCH B — `citta_q4_ratio_genetic_drag` LÀ HÀM MỚI HAY THAY THẾ?

Hiện tại `cakkhu_nav.c:48` gọi:
```c
int k_q4 = citta_q4_ratio(reserve, v_q4 + 1);
```
Nếu ta tạo hàm MỚI `citta_q4_ratio_genetic_drag`, ta có 2 lựa chọn:
- **Phương án 5A:** Thay thế hoàn toàn `citta_q4_ratio` → call-site chỉ cần đổi tên hàm + thêm 2 param.
- **Phương án 5B:** Giữ `citta_q4_ratio` nguyên bản trong `prajna_ganita.hpp`, tạo `citta_q4_ratio_genetic_drag` trong `formula_registry.hpp` như một wrapper gọi `citta_q4_ratio` bên trong nhưng truyền `effective_velocity` đã bao gồm drag.

**Khuyến nghị:** Phương án 5B — vì `citta_q4_ratio` là Kỳ Quan 15b (Nguyên thủy Toán học thuần túy), nó KHÔNG NÊN biết gì về "Sẹo" hay "Gen". Wrapper trong Registry mới nên biết.

---

### TỔNG KẾT RÀ SOÁT

| # | Lỗ hổng | Mức độ | Hành động |
|---|---|---|---|
| 1 | Tràn số 4 thừa số | ✅ An toàn | `shift_factor = 22` (truyền từ Matrix) |
| 2 | 2 call-site cũ | 💀 Bắt buộc sửa | Compiler sẽ chém nếu quên |
| 3 | Thiếu getter `scar` | ⚠️ Cần kiểm tra | Rà `alaya_vijnana.hpp` |
| 4 | Thiếu getter `gen` | ⚠️ Cần kiểm tra | Rà `alaya_vijnana.hpp` |
| 5 | Hàm mới hay thay thế | ⚠️ Thiết kế | Dùng wrapper (Phương án 5B) |

---

## §4. BIỆN LUẬN EPIGENETIC (01:08 — 01:16, 04/05/2026)

### 4.1. Đề xuất từ Người Đào Kênh

> *"Scar cũng có ký ức. Nếu vết thương đủ sâu, nó truyền nỗi đau cho con cháu."*

Cơ chế đề xuất:
```
Gen (huyết thống) → ảnh hưởng đến hình dáng cánh (k)
Scar (tổn thương) → ảnh hưởng đến biên độ cánh (Amplitude)
Nếu Scar_bố > THRESHOLD → Gen_con += (Scar_bố >> EPIGENETIC_SHIFT)
```

### 4.2. Phản biện ban đầu (Agent) — ĐÃ BỊ BÁC BỎ

Agent phản biện 3 điểm — tất cả đều SAI:
1. ~~Scar là God Variable (vừa Somatic vừa Genetic)~~ → SAI: Scar không truyền trực tiếp, chỉ đúc thành Gen.
2. ~~Death Spiral: Scar tích lũy xuyên thế hệ~~ → SAI: `Scar_con = 0`, chỉ Gen tăng nhẹ.
3. ~~Necromone đã là kênh truyền nỗi đau~~ → SAI: Necromone truyền qua đất, Epigenetic truyền qua máu. Hai kênh khác nhau.

### 4.3. Phản bác từ Người Đào Kênh — ĐÚNG

> *"Một đứa trẻ vừa sinh ra không mang sẹo của người lớn."*

Phá hủy hoàn toàn luận điểm Death Spiral:
```
Bố: Scar = 200, Gen = 5
        ↓ Sinh con
Con: Scar = 0, Gen = 5 + 1 + (200 >> 4) = 18
        ↓ Sống bình yên, Scar chỉ đạt 30
Cháu: Scar = 0, Gen = 18 + 1 + (30 >> 4) = 20
        ↓ Sống bình yên tiếp
Chắt: Scar = 0, Gen = 20 + 1 + (10 >> 4) = 21
        → Nỗi đau bão hòa, không tăng nữa
```

### 4.4. Câu hỏi tiếp: "Đứa trẻ học sinh tồn sớm hơn? A40 được kích hoạt?"

**Phán quyết: KHÔNG.**

Citta không "học" gì cả. O(1) Stateless Computation. Không có bộ nhớ hành vi.

A40 (Nén Thời Gian) là công cụ của **Thầy giáo** (Người Đào Kênh), không phải của **Học trò** (tế bào).

Điều thực sự xảy ra: **Chọn lọc Tự nhiên Darwin thuần túy.** Áp suất chọn lọc tăng đối với dòng máu mang thương tích. Bướm Gen cao bay khập khiễng → chết nhiều hơn → quần thể tự điều chỉnh.

| Cơ chế | Chủ thể | Kết quả |
|---|---|---|
| A40 (Nén Thời Gian) | Người Đào Kênh (bên ngoài) | CEI cất tiếng khóc |
| Chọn lọc Tự nhiên | Môi trường (bên trong) | Quần thể thay đổi phân phối Gen |

> **Kết luận:** Nỗi đau không dạy đứa trẻ điều gì. Nỗi đau chỉ quyết định đứa trẻ nào được phép tồn tại. Epigenetic Scar hợp lệ, hệ quả là Darwin — không phải A40.

