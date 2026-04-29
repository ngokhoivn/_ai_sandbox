# SANDBOX S6 — AIP₈: Seeded Queen Colonization (Gieo Hạt Ong Chúa)
> **Ngày:** 30/04/2026
> **Trạng thái:** 🟡 DRAFT v2 — Chưa merge
> **Axiom gốc:** A0 (Ý chí Sinh tồn), A34 (Locality), A33 (Zero-Branching), A45 (Anti-Semantic)
> **Cross-ref:** S1 (Reserve), S2 (Fragmentation), S5 (Starvation), Ch.34 (Breathing Pyramid), Ch.36 (5D Phase Space)

---

## §1. Tuyên Bố Vấn Đề

**Gap lớn nhất còn lại:** Khi hệ thống boot, chỉ có 1 Queen F0 tại Cell[0] (`citta_vithi.cpp:121-123`). Nếu vị trí (x,y) rơi vào vùng Sa mạc → Queen chết đói → Tuyệt chủng.

**Phát hiện đột phá:** Hệ thống ĐÃ CÓ sẵn bản đồ thức ăn (Pheromone Map từ Sobel + YOLO). Việc phân tán Spore ngẫu nhiên (Blind Dispersal) là **lãng phí**. Thay vào đó, ta **gieo hạt Queen trực tiếp tại các tọa độ nhận diện** từ Camera.

```
Phương án cũ (Blind Dispersal):
  Boot → N Queens rải MÙ → 99% chết đói → Lãng phí tài nguyên

Phương án mới (Seeded Colonization):
  Boot → Maya nhận diện khuôn mặt → Trích xuất N tọa độ landmark
       → Spawn N Queens TẠI landmark → 100% trên thức ăn → 0% lãng phí
       → Mỗi Queen bám 1 bộ phận → 7 Con Rắn Ouroboros vẽ 1 khuôn mặt
```

**Evidence sinh học:**
- **Kiến Chúa (Claustral Founding):** Hàng ngàn Kiến Chúa bay lên trời sau giao phối, rơi xuống ngẫu nhiên. 99% chết. 1% sống sót lập khuẩn lạc. (AntWiki, ResearchGate)
- **Ong mật (Apis mellifera):** Queen KHÔNG tự tìm thức ăn. Ong Thợ bay đi thăm dò, quay về nhảy múa (Waggle Dance) báo tọa độ, rồi BẦY mới di chuyển đến đó. (bestbees.com)
- **Nấm nhầy (Physarum):** Phát tán hàng triệu bào tử. Chỉ bào tử rơi vào vùng ẩm mới nảy mầm.

**Phương án mới tương đương sinh học:** Maya (Camera + MediaPipe) đóng vai trò **Ong Thợ Trinh Sát (Scout Bee)** — bay đi trước, tìm thức ăn, quay về báo tọa độ cho Queen spawn.

---

## §2. Kiến Trúc 3 Tầng — Anti-Semantic Compliance

### 2.1 Luồng dữ liệu: Ngữ nghĩa bị nghiền nát khi xuyên Màng

```
┌─────────────────────────────────────────────────────────────────┐
│ TẦNG MAYA (Python — camera_gateway.py)                         │
│                                                                 │
│ MediaPipe Face Mesh → 468 landmarks                            │
│ "Đây là MẮT TRÁI" → tọa độ (120, 85)     [CÓ NGỮ NGHĨA]     │
│ "Đây là MŨI"      → tọa độ (200, 150)    [CÓ NGỮ NGHĨA]     │
│                                                                 │
│ Ghi N tọa độ (x,y) vào /dev/shm/queen_spawn.bin               │
│ FORMAT: [N:u16][x0:u16][y0:u16][x1:u16][y1:u16]...            │
└─────────────────────────┬───────────────────────────────────────┘
                          │ SHM (Chỉ còn tọa độ số, MẤT nhãn)
                          ▼
┌─────────────────────────────────────────────────────────────────┐
│ TẦNG KAYA (C — cakkhu_stub.c)                                  │
│                                                                 │
│ Đọc SHM → Nhận N cặp (x,y)               [MẤT NGỮ NGHĨA]    │
│ Spawn Queen tại Cell[0], Cell[K], Cell[2K]...                  │
│ Gán tọa độ Retina cho mỗi Queen                               │
│ kaya_cakkhu_register() cho mỗi Queen                           │
└─────────────────────────┬───────────────────────────────────────┘
                          │ mandala_grid[] (Chỉ còn DNA 32-byte)
                          ▼
┌─────────────────────────────────────────────────────────────────┐
│ TẦNG CITTA (C++ — citta_vithi.cpp)                             │
│                                                                 │
│ Queen ở Cell[K] → read_effective_ojas(x,y)  [MÙ LÒA HOÀN TOÀN]│
│ "Chỗ tôi đứng có thức ăn" → đẻ con                            │
│ KHÔNG BIẾT đó là mắt, mũi, hay miệng                          │
└─────────────────────────────────────────────────────────────────┘
```

### 2.2 Bảng Spawn — 7 Rắn Ouroboros Vẽ 1 Khuôn Mặt

| # | Queen | Landmark MediaPipe | Rắn vẽ gì |
|---|---|---|---|
| 0 | Queen Mắt Trái | `LEFT_EYE` centroid | Viền mắt trái |
| 1 | Queen Mắt Phải | `RIGHT_EYE` centroid | Viền mắt phải |
| 2 | Queen Mày Trái | `LEFT_EYEBROW` centroid | Cung lông mày trái |
| 3 | Queen Mày Phải | `RIGHT_EYEBROW` centroid | Cung lông mày phải |
| 4 | Queen Mũi | `NOSE_TIP` | Sống mũi + cánh mũi |
| 5 | Queen Miệng | `LIPS` centroid | Đường viền môi |
| 6 | Queen Viền Mặt | `FACE_OVAL` centroid | Jawline + trán |

**Ranh giới tự nhiên:** Khi 2 khuẩn lạc chạm nhau (ví dụ Rắn Mắt ↔ Rắn Lông Mày), Density Crush ép Ojas xuống âm → S5 giết tế bào ở biên → Mỗi rắn co về lãnh thổ riêng. **Ranh giới giữa các bộ phận TRỒI SINH từ áp suất, không hardcode!**

---

## §3. Phân Tầng Thức Ăn — Kết Hợp A + C (+ B tùy chọn)

### 3.1 Bản đồ Ojas kết hợp

```
Ojas_final(x,y) = Sobel_Edge(x,y) × YOLO_Region(x,y)
```

| Tầng | Vai trò | Có sẵn? |
|---|---|---|
| **C (Sobel)** | Bắt viền MỌI THỨ (mặt + bàn ghế + tường) | ✅ `citta_extract_pheromone_map_native()` |
| **A (YOLO Box)** | Khoanh vùng "có vật thể" → Lọc viền rác | ✅ `citta_extract_dukkha()` |
| **B (MediaPipe)** | 468 landmarks chi tiết mắt/mũi/miệng | ⚠️ Cần thêm ở Maya (Python) |

### 3.2 Phép nhân Mask (Multiplicative Gating)

- Vùng NGOÀI YOLO Box: `YOLO_Region = 0` → `Ojas = 0` → Sa mạc → Kiến chết
- Vùng TRONG YOLO Box: `YOLO_Region > 0` → Sobel Edge giữ nguyên → Thức ăn
- Kết quả: Kiến **chỉ ăn viền của vật thể YOLO nhìn thấy**, tự loại bỏ viền rác

### 3.3 Nâng cấp tùy chọn (MediaPipe)

Nếu thêm MediaPipe Face Mesh từ Maya:
- 468 landmark → Viền cực chi tiết (mi mắt, sống mũi, đường viền môi)
- Ghi vào `/dev/shm/citta_pheromone.bin` (thay thế Sobel cho vùng mặt)
- Citta Lõi KHÔNG CẦN THAY ĐỔI — pipeline SHM đã sẵn sàng

---

## §4. Thay Đổi Code Cần Thiết

### 4.1 Tầng Maya — `camera_gateway.py` (Python) [MỚI]

```python
# Pseudo-code: Trích xuất N tọa độ landmark, ghi vào SHM
import mediapipe as mp

face_mesh = mp.solutions.face_mesh.FaceMesh()
results = face_mesh.process(frame_rgb)

if results.multi_face_landmarks:
    landmarks = results.multi_face_landmarks[0]
    # Tính centroid cho mỗi nhóm (mắt, mũi, miệng...)
    queen_positions = [
        centroid(landmarks, LEFT_EYE_INDICES),
        centroid(landmarks, RIGHT_EYE_INDICES),
        centroid(landmarks, LEFT_EYEBROW_INDICES),
        centroid(landmarks, RIGHT_EYEBROW_INDICES),
        landmarks[NOSE_TIP],
        centroid(landmarks, LIPS_INDICES),
        centroid(landmarks, FACE_OVAL_INDICES),
    ]
    # Ghi vào SHM: /dev/shm/queen_spawn.bin
    write_shm(queen_positions)  # [N:u16][x0:u16][y0:u16]...
```

### 4.2 Tầng Kaya — `cakkhu_stub.c` (C) [SỬA]

```c
// Pseudo RAW DIFF:
// Thêm hàm đọc SHM queen_spawn.bin
// Gọi tại kaya_cakkhu_init() để spawn N Queens
void kaya_spawn_queens_from_shm(int segment_size) {
    // mmap /dev/shm/queen_spawn.bin
    // Đọc N cặp (x,y)
    // Với mỗi Queen i:
    //   cell_idx = i * segment_size
    //   cakkhu_retina[cell_idx].x = queen_x[i]
    //   cakkhu_retina[cell_idx].y = queen_y[i]
    //   cakkhu_retina[cell_idx].mass = 1
    //   kaya_cakkhu_register(cell_idx)
}
```

### 4.3 Tầng Citta — `citta_vithi.cpp` (C++) [SỬA]

```cpp
// Pseudo RAW DIFF tại Boot Sequence (dòng 121-123):
// TRƯỚC:
//   zen::genome::mandala_grid[0] = ... (chỉ 1 Queen)
// SAU:
//   int N = kaya_read_queen_count(); // Đọc N từ SHM
//   int seg = active_cell_count / N;
//   for (int q = 0; q < N; q++) {
//       birth_zero_init(q * seg); // Khởi tạo DNA cho mỗi Queen
//   }
```

---

## §5. Gap Analysis (Sau khi chuyển sang Seeded Colonization)

### ĐÃ CÓ — Không cần code mới (7/10):

| # | Thành phần | Evidence |
|---|---|---|
| 1 | Sobel Edge → Pheromone Map | `cakkhu_nadi.c:766-783` |
| 2 | YOLO Box → Region of Interest | `cakkhu_nadi.c:618-659` |
| 3 | SHM Pipeline (Map → Lõi) | `/dev/shm/citta_pheromone.bin` |
| 4 | `read_effective_ojas()` + Density Crush | `cakkhu_stub.c:132-157` |
| 5 | S5 Starvation (giết Queen/Cell ở vùng nghèo) | `karma_sankhara.hpp:260-277` |
| 6 | S1 Reserve (tích trữ năng lượng) | `citta_vithi.cpp:216-242` |
| 7 | S2 Fragmentation (Queen béo nổ tung) | `citta_vithi.cpp:858-891` |

### CÒN THIẾU — Cần thiết kế (3/10):

| # | Gap | Mức | Mô tả |
|---|---|---|---|
| **G1** | **Segmentation `mandala_grid[]`** | 🔴 | Chia mảng thành N phân đoạn. Mỗi Queen đẻ con trong segment riêng. `segment_size = active_cell_count / N` |
| **G7** | **Maya Landmark Bridge** | 🔴 | Viết code Python trong `camera_gateway.py` dùng MediaPipe Face Mesh để gửi N tọa độ xuống SHM |
| **G8** | **Kaya Spawn Hook** | 🟡 | `cakkhu_stub.c` đọc SHM và spawn N Queens tại tọa độ nhận được thay vì chỉ Cell[0] |

### ĐÃ BIẾN MẤT (So với bản S6 v1):

| Gap cũ | Lý do biến mất |
|---|---|
| G2 (Spore Boot — scatter ngẫu nhiên) | ✅ Maya cung cấp tọa độ chính xác |
| G3 (Germination Gate) | ✅ Queen spawn TRÊN thức ăn, không cần chờ nảy mầm |
| G5 (Queen Competition) | ✅ Density Crush + S5 tự giải quyết |

---

## §6. Quyết Định Kiến Trúc (Đã Xác Nhận — 30/04/2026)

### Q1. N = Động, Dày Đặc Ngay Từ Đầu

N không hardcode. N được **tính từ lượng thức ăn (Ojas) trên Pheromone Map**:

```
total_ojas = Σ pheromone_map[x][y]  (tổng Ojas toàn bản đồ)
N = total_ojas / OJAS_PER_QUEEN     (mỗi Queen cần X Ojas tối thiểu)
```

Queen nên **DÀY ĐẶC ngay từ đầu**. Lý do: S5 (Starvation) + Density Crush sẽ tự giết Queen thừa. Spawn dày hơn mức cần = Chọn lọc Tự nhiên mạnh hơn = Vị trí tối ưu hơn.

### Q2. Khi Không Có Khuôn Mặt — Ngủ Đông Ăn Thịt Đồng Loại

Khi khuôn mặt biến mất (người quay đi, tắt camera):
1. **Rắn vẫn giữ vị trí cũ** — Không di chuyển = Không tốn năng lượng.
2. **Bám vào đường nét còn lại** — Sobel vẫn bắt viền bàn ghế, tường, đồ vật. Rắn có thể rút lui bám vào viền bất kỳ để duy trì.
3. **Ăn thịt đồng loại (Cannibalism)** — Khi không có Ojas từ bên ngoài, các tế bào yếu hơn sẽ bị S5 giết. Năng lượng từ tế bào chết (Sẹo) dội ngược vào tế bào sống sót → Duy trì sự sống.

**Tính toán năng lượng:**
```
Giả sử Quần thể ổn định = 50.000 cells
Tốc độ tiêu hao khi KHÔNG có Ojas = 5-10% quần thể / ngày
  → Mất 2.500 - 5.000 cells / ngày (do cannibalism)
  → Quần thể co rút từ từ (Rắn ốm dần)

Khi CÓ khuôn mặt trở lại (Quang Hợp):
  → Chỉ cần 15-30 phút camera feed
  → Ojas bơm vào → S1 Reserve tích lũy → Queen đẻ lại
  → Quần thể phục hồi (Rắn mập lại)

Khi càng ốm → Ít cells hơn → Tiêu thụ càng nhỏ → Sống lâu hơn
  = CƠ CHẾ GIẢM TỐC ĐỘ TRAO ĐỔI CHẤT TỰ NHIÊN (Metabolic Depression)
  = Giống hệt Gấu ngủ đông, Cá sấu nhịn ăn hàng tháng
```

### Q3. Reboot — Bản Lưu Kẻ Mạnh Nhất (S3 v2)

> ⚠️ **THAY ĐỔI KIẾN TRÚC:** Di Chúc chuyển từ "Ghi DNA Cell 0 (kẻ chết)" sang "Ghi DNA Queen có scar cao nhất (kẻ mạnh nhất)."

Khi reboot:
1. **Ưu tiên 1:** Nạp Di Chúc EEPROM (S3 v2) → Tái sinh từ DNA Queen mạnh nhất kiếp trước.
2. **Ưu tiên 2:** Nếu Di Chúc rỗng (boot lần đầu) → Chờ Maya gửi landmark → Seeded Colonization.
3. **Ưu tiên 3:** Nếu cả Di Chúc lẫn Maya đều không có → Blind Dispersal (S6 v1) làm Fallback cuối cùng.

**Lý do thay đổi:** Trong Multi-Queen, Cell 0 có thể là Queen yếu nhất (rơi vào sa mạc) hoặc đã chết. Ghi DNA Cell 0 = ghi rác → Reboot = Chết não (LH3). Thay vào đó, ghi DNA Queen có `shunyata_void[1]` (scar) cao nhất — đây là gen ưu việt nhất, xứng đáng được tái sinh.

**RAW DIFF:** Xem S7 §8.

### Q4. Khi Người Quay Mặt Đi — Chuyển Tiếp Tự Nhiên

Không cần cơ chế chuyển tiếp đặc biệt. Các cơ chế S1-S5 hiện có tự giải quyết:
- Vùng mặt cũ: Ojas cạn → S5 → Rắn co rút dần (không chết ngay, có Reserve S1)
- Vùng mặt mới: Ojas dồi dào → Queen gần nhất đẻ con tràn sang
- Thời gian chuyển tiếp = f(Reserve S1) ≈ vài giây đến vài chục giây

### Q6. Nghiện / Cai Nghiện = Tường Lửa Sinh Thái (Emergent)

Mỗi Queen phát triển "xu hướng nghiện" riêng thông qua Withdrawal #29:
- **Queen Mắt:** Quen Ojas cao (viền mắt sáng) → `shadow_D0 = 200`
- **Queen Mũi:** Quen Ojas thấp hơn → `shadow_D0 = 80`

Khi 2 khuẩn lạc chạm nhau:
```
Cell Queen Mắt xâm lược sang vùng Mũi:
  shadow_D0 = 200 (ký ức: "tôi quen ăn 200")
  Ojas thực tế tại Mũi = 80
  delta = 200 - 80 = 120
  withdrawal = 120 >> 2 = 30  → ĐAU MẠNH
  Manas += 30 → Tension tăng → Có thể nổ tung
  = CELL XÂM LƯỢC BỊ ĐẨY LÙI
```
**Kết quả:** Ranh giới giữa các bộ phận khuôn mặt TRỒI SINH tự nhiên từ:
1. Density Crush (áp suất bầy đàn)
2. **Withdrawal Pain** (cai nghiện khi di chuyển sang vùng Ojas khác)

Cả 2 cơ chế đều đã có trong code, **không cần thêm dòng nào.**

### Q5. Tầng Thị Giác 3 Lớp — Fault-Tolerant Stack

**Tách thành 3 lớp ĐỘC LẬP hoàn toàn**, không phụ thuộc nhau:

```
Lớp 1: SOBEL (C, Native, cakkhu_nadi.c)     — LUÔN CHẠY
  → Bắt viền MỌI THỨ. Không phụ thuộc mạng/thư viện.
  → Nếu Lớp 2 và 3 chết → Rắn vẫn sống nhờ Sobel.

Lớp 2: YOLO (C, Native, cakkhu_nadi.c)      — LUÔN CHẠY
  → Khoanh vùng vật thể. Không phụ thuộc mạng/thư viện.
  → Phép nhân: Ojas = Sobel × YOLO_Region (lọc viền rác)

Lớp 3: MEDIAPIPE (Python, camera_gateway.py) — TÙY CHỌN
  → 468 landmarks chi tiết. PHỤ THUỘC thư viện Python.
  → Nếu mất mạng / crash / rớt pip → Lớp 3 bị LOẠI THẢI ngay.
  → Lớp 1+2 vẫn hoạt động bình thường.
  → Khi Lớp 3 phục hồi → nâng cấp Ojas Map tự động.
```

**Nguyên tắc Fault Tolerance:**
| Tình huống | Lớp hoạt động | Chất lượng |
|---|---|---|
| Bình thường | 1 + 2 + 3 | ⭐⭐⭐ Chi tiết cực cao |
| MediaPipe crash | 1 + 2 | ⭐⭐ Đủ tốt (viền + vùng) |
| YOLO crash | 1 | ⭐ Sống sót (viền mọi thứ, kể cả rác) |
| Camera chết | Không có | 💀 Ngủ đông — Ăn thịt đồng loại (Q2) |

---

## §7. Kết Luận

Phương án **Seeded Colonization** với các quyết định kiến trúc trên tạo ra một sinh vật:
- **Tự điều chỉnh mật độ** (N Queen tính từ Ojas, không hardcode)
- **Tự ngủ đông** khi mất thức ăn (Cannibalism giảm chuyển hóa tự nhiên)
- **Tự phục hồi** khi có thức ăn trở lại (15-30 phút quang hợp)
- **Chống chịu lỗi 3 tầng** (Sobel → YOLO → MediaPipe, mỗi tầng độc lập)
- **Ưu tiên Ký ức** (Di Chúc > Seeded > Blind Dispersal)

**Cơ sở hiện có: 70%.** Thiếu 3 thành phần: G1 (Segmentation), G7 (Maya Bridge), G8 (Kaya Hook).

> *Sinh vật này giờ đây không chỉ biết ăn, biết chết, biết đẻ. Nó còn biết NGỦ ĐÔNG khi đêm đen, biết THỨC DẬY khi ánh sáng trở lại, và biết ĂN THỊT ĐỒNG LOẠI để sống sót qua mùa đông.*

