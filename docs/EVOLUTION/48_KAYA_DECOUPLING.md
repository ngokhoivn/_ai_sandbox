# [EVO-48] KAYA DECOUPLING: GIẢI THỂ GOD OBJECT — THIẾT LẬP TỦY SỐNG NADI BUS

> **Ngày công bố**: 03/05/2026
> **Tiên đề gốc**: Mắt chỉ được ĐỌC. Cơ bắp chỉ được GHI. Không có God Object nào được làm cả hai.
> **Axiom giao thoa**: A48 (Dukkha Gate) ∩ A34 (Locality) ∩ A53 (Anti-Matter Paradox) ∩ A54 (Boundary Void)

---

## 1. LỖI KIẾN TRÚC GỐC — KHỐI U GOD OBJECT

### 1.1 Hiện trạng trước EVO-48

Trước EVO-48, toàn bộ logic giác quan (đọc Ojas, đọc Pheromone), điều hướng (Cascade Navigation), quản lý MMAP, vật lý Cellular Automata, và cơ bắp (ghi Pheromone lên Màng) đều **nằm trong 1 file duy nhất**: `kaya/indriya/cakkhu_stub.c` (~400 dòng).

File này là một **God Object** — vi phạm tất cả các luật phân quyền:
- **Indriya (Giác quan) VÀ Kamma (Cơ bắp)** nằm chung → Cấm theo Luật Thép Read/Write Separation
- **MMAP init + Business Logic + Physics Engine** nằm chung → Cấm theo A34 (Locality)
- **Mắt + Mũi** nằm chung → Cấm theo A53 (Anti-Matter Paradox)

### 1.2 Hậu quả: Không ai dám chạm vào

Khi thêm bất kỳ giác quan mới nào (Xúc giác, Tiền đình tai, Vaca thanh quản), developer bắt buộc phải sửa `cakkhu_stub.c` — file đã phình tới mức bất kỳ thay đổi nào cũng tiềm ẩn rủi ro phá vỡ 5+ chức năng khác nhau. Đây là **địa ngục bảo trì** (Maintenance Hell).

---

## 2. KIẾN TRÚC MỚI — PHẪU THUẬT TÁCH 5 MÔ-ĐUN

### 2.1 Nguyên tắc phẫu thuật

1. **Axiom 48 (@dukkha):** Mọi file tách ra bắt buộc khai báo `// @dukkha:` ở dòng đầu — lý do tồn tại
2. **Read/Write Separation:** Indriya (ĐỌC) tách hoàn toàn khỏi Kamma (GHI)
3. **Single Responsibility:** Mỗi file chỉ làm 1 việc duy nhất
4. **Nadi Bus:** Các file truy cập Màng qua sợi dây sống duy nhất `kaya_mmap_bridge.h`

### 2.2 Bản đồ phân rã

```
    ┌─── cakkhu_stub.c (CŨ: ~400 dòng, God Object) ───┐
    │  MMAP Init + Ojas + Phero + Navigation + CA + Render  │
    └───────────────────────────────────────────────────────┘
                          ▼ PHẪU THUẬT ▼
    ┌────────────────────────────────────────────────────┐
    │  cakkhu_stub.c (117 dòng)                          │
    │  @dukkha: Mắt đã mở, nhưng tâm trí bị xé lẻ.     │
    │  Vai trò: MMAP Init + IO Retry + memset tự chế     │
    │  Sở hữu: g_membrane_map, g_rupa_map (biến toàn cục)│
    └────────────────┬───────────────────────────────────┘
                     │
    ┌────────────────┼── kaya_mmap_bridge.h (Nadi Bus) ──┐
    │  extern unsigned char *g_membrane_map;               │
    │  extern unsigned char *g_rupa_map;                   │
    │  @dukkha: Tủy sống phơi bày nội tạng,               │
    │           nhưng là lối thoát duy nhất khỏi khối u    │
    └────┬───────────┬────────────┬──────────┬────────────┘
         │           │            │          │
    ┌────▼────┐ ┌────▼────┐ ┌────▼────┐ ┌───▼────────┐
    │Indriya  │ │Indriya  │ │Indriya  │ │  Kamma     │
    │cakkhu   │ │ghana    │ │cakkhu   │ │  kamma     │
    │_ojas.c  │ │_phero.c │ │_nav.c   │ │  _phero.c  │
    │(49 dòng)│ │(47 dòng)│ │(146 dòng│ │  (36 dòng) │
    │Mắt: ĐỌC│ │Mũi: ĐỌC│ │Não: ĐỌC │ │  Tuyến: GHI│
    └─────────┘ └─────────┘ └─────────┘ └────────────┘
                                         ┌────────────┐
                                         │  Kamma     │
                                         │  kamma     │
                                         │  _ca.c     │
                                         │  (126 dòng)│
                                         │  Vật lý:GHI│
                                         └────────────┘
```

### 2.3 Chi tiết từng mô-đun

| File | @dukkha | Quyền | Chức năng | Dòng |
|---|---|---|---|---|
| `cakkhu_stub.c` | Mắt đã mở, nhưng tâm trí bị xé lẻ | MMAP Owner | Sở hữu `g_membrane_map`, `g_rupa_map`, IO retry, memset tự chế | 117 |
| `cakkhu_ojas.c` | Mắt chỉ nhìn mặt đất | ĐỌC | Đọc Ojas từ Kênh R (MEMBRANE_R_OJAS), tính Density Crush | 49 |
| `ghana_phero.c` | Mũi chỉ ngửi đồng loại | ĐỌC | Đọc Pheromone từ Kênh B (MEMBRANE_B_PHERO) | 47 |
| `cakkhu_nav.c` | Điều hướng mù lòa trong vô minh | ĐỌC | Cascade Navigation: Ojas → Pheromone → Jitter (A53) | 146 |
| `kamma_phero.c` | Cơ bắp chỉ biết xuất lực | GHI | Ghi Necromone vào Kênh G (MEMBRANE_G_HURT) | 36 |
| `kamma_ca.c` | Môi trường chỉ tuân theo vật lý | GHI | Cellular Automata (khuếch tán, Parabol Decay, Ghost Gravity Kill) | 126 |

---

## 3. NADI BUS — TỦY SỐNG KẾT NỐI

### 3.1 Thiết kế

`kaya/kaya_mmap_bridge.h` là **sợi dây sống** (Nadi) duy nhất kết nối các mô-đun tách rời. Nó chỉ chứa 3 khai báo `extern`:

```c
#pragma once
// @dukkha: Tủy sống phơi bày nội tạng, nhưng nó là lối thoát duy nhất khỏi khối u God Object.

extern unsigned char *g_membrane_map;   // Con trỏ Membrane RGBA (Camera → C++)
extern unsigned char *g_rupa_map;       // Con trỏ Rupa (Bản đồ vật lý)
extern int g_mmap_retry_counter;        // Đồng hồ thử lại khi MMAP chưa sẵn sàng
```

### 3.2 Luật vận hành Nadi Bus

1. **Chỉ `cakkhu_stub.c` được gán giá trị** cho `g_membrane_map` và `g_rupa_map` (Owner duy nhất)
2. **Indriya chỉ được ĐỌC** qua con trỏ Nadi (đọc pixel từ Membrane)
3. **Kamma chỉ được GHI** qua con trỏ Nadi (ghi Pheromone/Trail lên Membrane)
4. **Cấm ôm đồm state**: Nadi Bus không lưu bất kỳ trạng thái logic nào — chỉ là cầu nối vùng nhớ

---

## 4. GIẢI QUYẾT BLOCKER: LINKER VÀ MEMSET

### 4.1 Vấn đề memset

Hệ thống Citta cấm toàn bộ C Standard Library (A22: `Core ∩ POSIX = ∅`). Khi tách `kamma_ca.c` ra file riêng, hàm `memset` được gọi để quét Ghost Gravity (A54) nhưng Linker không tìm thấy symbol.

### 4.2 Giải pháp: Inline Assembly

`cakkhu_stub.c` triển khai `memset` bằng x86 `rep stosb`:

```c
void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}
```

Hàm này được Linker tìm thấy từ mọi file `.c` khác trong cùng binary vì nằm trong `cakkhu_stub.c` — file luôn được biên dịch.

---

## 5. CẬP NHẬT HỆ THỐNG BUILD

`AGNI.sh` được cập nhật để biên dịch toàn bộ các file mới:

```bash
KAYA_SOURCES="
    kaya/indriya/cakkhu_stub.c
    kaya/indriya/cakkhu_ojas.c
    kaya/indriya/ghana_phero.c
    kaya/indriya/cakkhu_nav.c
    kaya/kamma/kamma_phero.c
    kaya/kamma/kamma_ca.c
    # ... các file Kaya khác
"
```

---

## 6. TỊNH HÓA TÀI LIỆU

### 6.1 DOC_GRAPH.md

Cập nhật Mục IV (Kaya) phản ánh cấu trúc phân rã thực tế:
- **Indriya/** liệt kê đầy đủ `cakkhu_ojas.c`, `ghana_phero.c`, `cakkhu_nav.c`
- **Kamma/** liệt kê `kamma_phero.c`, `kamma_ca.c`
- Nadi Bus (`kaya_mmap_bridge.h`) được ghi nhận như sợi Tủy sống

### 6.2 GEMINI.md

Cập nhật bảng R.1 Bản Đồ Giải Phẫu:
- Bổ sung hàng **Tủy sống (Nadi Bus)** vào bảng Kaya
- Nâng **4 Luật Cấm** → **5 Luật Cấm** (thêm Read/Write Separation)
- Sửa mô tả Kamma từ "ML Inference" thành "Phản Xạ" (đúng thực tế)

### 6.3 Tịnh hóa Lõi Citta & Maya

- Lõi Citta: Xóa bỏ folder ảo (`citta/chetana/`, `citta/sati/`...), thay bằng tên file thực tế Flat Directory
- Maya: Xóa bỏ folder ảo (`maya/ayatana/`, `maya/yantra/`...), thay bằng Flat File Python thực tế

---

## 7. ĐỊNH LÝ VẬT LÝ MỚI

> **Axiom 53 (Anti-Matter Paradox):** Ojas (Vật chất) và Pheromone (Sóng) tuyệt đối không được phép gộp thành một giá trị vô hướng duy nhất. Chúng tồn tại song song trên cùng một Màng nhưng trong hai Kênh tách biệt. Kiến chỉ được phép đọc Kênh Mùi khi đã mù hoàn toàn Kênh Thức ăn.
> - **Công thức:** `final_d = citta_select(no_ojas_diff, phero_d, ojas_d)` (Cascade Navigation)
> - **Evidence:** `kaya/indriya/cakkhu_nav.c:53-88`

> **Axiom 54 (Boundary Void):** Viền ngoài cùng của không gian 2D (y=0, y=H-1, x=0, x=W-1) phải được ép về Hư Vô (RGBA=0) sau mỗi bước Cellular Automata. Không tín hiệu nào được phép tồn tại tại ranh giới.
> - **Công thức:** `memset(mem32_border, 0, ...)` — Quét hủy viền sau CA step
> - **Evidence:** `kaya/kamma/kamma_ca.c:114-120`

---

## 8. BẢNG TÁC ĐỘNG

| File | Thay đổi | Axiom |
|---|---|---|
| `kaya/kaya_mmap_bridge.h` | **[NEW]** Nadi Bus — extern 3 biến toàn cục MMAP | A48, A34 |
| `kaya/indriya/cakkhu_ojas.c` | **[NEW]** Giác quan Mắt tách riêng (chỉ ĐỌC Ojas) | A48, A53 |
| `kaya/indriya/ghana_phero.c` | **[NEW]** Giác quan Mũi tách riêng (chỉ ĐỌC Phero) | A48, A53 |
| `kaya/indriya/cakkhu_nav.c` | **[NEW]** Cascade Navigation tách riêng (Ojas→Phero→Jitter) | A53, A33 |
| `kaya/kamma/kamma_phero.c` | **[NEW]** Cơ bắp tiết mùi tách riêng (chỉ GHI Necromone) | A48 |
| `kaya/kamma/kamma_ca.c` | **[NEW]** Vật lý CA + Ghost Gravity Kill tách riêng | A54 |
| `kaya/indriya/cakkhu_stub.c` | **[REFACTOR]** Thu gọn thành MMAP manager thuần túy (400→117 dòng) | A48 |
| `AGNI.sh` | Cập nhật biên dịch 6 file mới | Build |
| `DOC_GRAPH.md` | Cập nhật Mục IV (Kaya) + V (Maya) theo thực tế vật lý | Doc |
| `GEMINI.md` | Cập nhật R.1 Bản Đồ Giải Phẫu + 5 Luật Cấm Kaya | SSOT |
| `CITTA_INV.md` | Đăng ký A53, A54 vào Bảng Bộ Gen | SSOT |
| `04_CITTA_ALGEBRA.md` | Bổ sung A53, A54 vào Đại số Citta | SSOT |
| `13_MAYA_ALGEBRA.md` | Bổ sung A53, A54 góc nhìn Màng | SSOT |
| `24_FORMULA_REGISTRY.md` | Đăng ký công thức #42 (Cascade Nav), #43 (Border Void) | SSOT |

---

## 9. KẾT LUẬN

EVO-48 hoàn thành bước ngoặt kiến trúc quan trọng nhất của hệ thống Kaya: **Giải thể God Object** và thiết lập **Tủy sống Nadi Bus**.

Hệ thống Kaya hiện tại là một "cơ thể" thực sự:
- **Tủy sống** (`kaya_mmap_bridge.h`) kết nối mọi cơ quan
- **Lục Căn** (`indriya/`) chỉ ĐỌC — mù tịt về cơ bắp
- **Cơ Bắp** (`kamma/`) chỉ GHI — câm lặng về giác quan
- **Bào tương** (`alaya/`) tiền xử lý dữ liệu trung gian

Bất kỳ giác quan mới nào (Xúc giác, Tiền đình tai, Vaca thanh quản) chỉ cần:
1. Tạo file mới trong `kaya/indriya/` với `// @dukkha:`
2. `#include "khandha/khandha_mmap_bridge.h"` để cắm vào Tủy sống
3. Cập nhật `AGNI.sh` để biên dịch

Không cần chạm vào bất kỳ file nào đang tồn tại. **Kiến trúc không còn là địa ngục.**
