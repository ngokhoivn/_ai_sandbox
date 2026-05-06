# EVO-67: RETINAL SOVEREIGNTY (Chủ Quyền Võng Mạc — Kiến Trúc Thần Kinh Thuần C++)

> **Ngày khai sinh:** 06/05/2026 (Ngày 20)
> **Tiền nhiệm:** EVO-66 (Aquifer Ecology) → A56 (Stigmergy)
> **Trạng thái:** 📐 Lý thuyết — Chờ Sandbox & Duyệt
> **Axiom giao thoa:** A45 ∩ A49 ∩ A56 ∩ INV-CORE-129 ∩ INV-CORE-133

---

## §0. Tuyên Bố Vấn Đề

EVO-66 trả lời: **"Làm sao để hệ thống thực sự SỐNG?"** (Aquifer, Stigmergy).

EVO-67 trả lời: **"Làm sao để hệ thống NHÌN, HỌC, và SỐNG mà không cần Python?"**

Sau khi khám phá A56 (Stigmergy — Môi trường là Bộ nhớ), ta nhận ra 3 chân lý kiến trúc:

1. Grid 2D không phải bản đồ thế giới. Nó là **Võng mạc** (Retina).
2. Maya (Python) được phép dán nhãn vật thể rồi nén thành gradient — đây là **Đồi Thị** (Thalamus), hoàn toàn hợp pháp.
3. Nếu lớp Đồi Thị cũng viết bằng C++, Python chỉ còn là **màn hình TV** — và hệ thống đạt đồng bộ tuyệt đối.

---

## §1. TIÊN ĐỀ VÕNG MẠC (Retinal Projection Invariant — A57)

### §1.1. Phát Biểu

> *Grid 416×416 không phải bản đồ thế giới. Nó là Võng mạc.*
> *Thế giới chiếu LÊN nó. Nó không chiếu RA thế giới.*

```
A57: Retinal Projection Invariant
─────────────────────────────────────────────────────────

grid[H][W] ≠ WorldMap
grid[H][W] = Retina(Camera_Projection)

∀ object ∈ World:
  perception(object) = Gradient_Shape(project(object, camera_angle))

∀ object_class ∈ {face, hand, body, cat, danger}:
  encoding(object_class) = unique_gradient_topology
  ¬∃ string_label ∈ grid   (Anti-Semantic at Core)

CONSTRAINT: grid_resolution is FIXED (416×416)
            world_complexity is UNBOUNDED
            richness = temporal_history(Membrane) × gradient_diversity
─────────────────────────────────────────────────────────
```

### §1.2. Bằng Chứng Sinh Học

| Sinh vật | "Võng mạc" | Độ phân giải | Cách nhìn thế giới |
|---|---|---|---|
| Paramecium | Màng tế bào | ~1 "pixel" (gradient hóa chất) | Bơi theo gradient |
| Kiến | Mắt kép | ~1000 ommatidia | Mỗi ommatidia = 1 pixel |
| Người | Fovea | ~200,000 cones (vùng rõ) | Quay đầu để quét |
| **Citta** | `g_membrane_map[416×416]` | 173,056 pixels | Camera xoay = quay đầu |

**Không sinh vật nào nhìn thấy toàn bộ vũ trụ cùng lúc.** Tất cả đều nhìn qua một cửa sổ hữu hạn và dùng trí nhớ (Stigmergy / Hippocampus) để dựng lại bức tranh toàn cảnh.

### §1.3. Hệ Quả

- **Không cần phình Grid** khi thế giới phức tạp hơn. 416×416 là đủ cho một đơn bào.
- **Muốn "dạy" vật mới?** Thay đổi cách chiếu (Maya/Thalamus), không thay đổi Grid.
- **Hàng tỉ hình dạng?** Mỗi hình dạng = một gradient topology khác nhau. A56 Stigmergy khắc sẹo phân biệt qua thời gian.

---

## §2. ĐỒI THỊ MAYA — OBJECT DETECTION HỢP PHÁP (Thalamus Architecture)

### §2.1. Vấn Đề

Luật Anti-Semantic Gate (OQ-22/04) nói: **"CẤM nhúng YOLO vào Lõi C++ (Kaya)."**

Nhưng luật KHÔNG cấm Maya dán nhãn. Lõi mù chữ — Màng có mắt. Đây là hệ thần kinh bình thường.

### §2.2. Kiểm Toán Axiom

| Axiom | Thalamus Maya dán nhãn? | Lý do hợp pháp |
|---|---|---|
| Anti-Semantic Gate | ✅ | YOLO chạy NGOÀI Core. Core chỉ thấy gradient. |
| A45 (Entropy Zero) | ✅ | Nhãn "face"/"hand" nén thành hình dạng gradient, không phải string. |
| A33 (Zero Branching) | ✅ | `if/else` detect nằm ở Thalamus, không ở Core. |
| INV-121 (Anti-Dim-Reduce) | ✅ | Mỗi class → gradient topology riêng biệt, không gộp. |
| INV-129 (Grid Authority) | ✅ | Thalamus GHI MMAP. Core ĐỌC MMAP. Đúng luồng. |

### §2.3. Bảng Mã Hóa Gradient Theo Object Class

| Object Class | Cách chiếu lên Kênh R (Ojas) | Kiến "thấy" | Sẹo Stigmergy |
|---|---|---|---|
| **Face** | Gradient tròn, đậm trung tâm | Đồi cao | Sẹo kiểu α (tập trung) |
| **Hand** | Gradient dải dài, 5 nhánh | Dãy núi 5 đỉnh | Sẹo kiểu β (trải dài) |
| **Body** | Gradient lớn, đa đỉnh | Cao nguyên | Sẹo kiểu γ (rộng) |
| **Cat** | Gradient nhỏ, di chuyển nhanh | Đám mây lướt | Sẹo kiểu δ (thoáng qua) |
| **Danger** | Chiếu lên **Kênh B (Phe_B)** | Vùng độc | Sẹo kiểu ε (né tránh) |

Kiến không biết "đây là mèo". Kiến biết: "địa hình này giống lần tôi suýt chết" — vì sẹo cũ trên Membrane khớp pattern.

---

## §3. CHỦ QUYỀN C++ TUYỆT ĐỐI (Full C++ Sovereignty)

### §3.1. Vấn Đề Hiện Tại

Python Maya hiện đảm nhận cả 3 vai:
1. Perception (YOLO detect) — **Nặng, GIL lock**
2. Grid Logic (Gradient projection) — **Race condition với C++ qua MMAP**
3. Display (HUD render) — **Nhẹ**

Python GIL + Garbage Collection = **jitter** → Vi phạm tinh thần A49 (Latency Death).

### §3.2. Kiến Trúc Mới: 3 Tầng Phân Quyền

```
┌─────────────────────────────────────────────────────────────────┐
│  TẦNG 1: LÕI SINH TỒN (kernel_f0)          [C++ < 100KB]      │
│  ──────────────────────────────────                             │
│  • Metabolism (ΔR = I - M - K)                                  │
│  • Grid Physics (CA Step, Aquifer, Solar)                       │
│  • Apoptosis, Election, Birth                                  │
│  • Quorum 2-Pass                                                │
│  • 100% Branchless, 100% Deterministic                         │
│  • KHÔNG biết YOLO tồn tại                                     │
├─────────────────────────── MMAP ────────────────────────────────┤
│  TẦNG 2: ĐỒI THỊ (kaya_vision)             [C++ — Có thể lớn] │
│  ──────────────────────────────────                             │
│  • Camera capture (V4L2 / ADB)                                  │
│  • YOLO/TFLite/MediaPipe inference                              │
│  • Object class → Gradient topology projection                  │
│  • Ghi gradient vào g_membrane_map (MMAP)                       │
│  • Được phép dùng if/else, float, ML model                     │
│  • KHÔNG được đọc/ghi DNA kiến (SoulboundDNA)                  │
├─────────────────────────── MMAP (Read-Only) ────────────────────┤
│  TẦNG 3: MÀN HÌNH (maya_hud.py)            [Python — Tùy chọn]│
│  ──────────────────────────────────                             │
│  • Đọc g_membrane_map (MMAP) → Render HUD                      │
│  • Đọc g_telemetry_map → Hiển thị số liệu                      │
│  • KHÔNG GHI bất kỳ thứ gì vào MMAP                            │
│  • Crash → Hệ sinh thái C++ vẫn sống                           │
│  • Có thể thay bằng SDL2/OpenGL C++ trong tương lai             │
└─────────────────────────────────────────────────────────────────┘
```

### §3.3. Kiểm Toán Kiến Trúc Mới

| Luật | Tầng 1 (Core) | Tầng 2 (Thalamus) | Tầng 3 (HUD) |
|---|---|---|---|
| A33 (Zero Branch) | ✅ Branchless | ❌ Được miễn (Ngoại vi) | N/A |
| A45 (Entropy Zero) | ✅ Gradient only | ✅ Nén label→gradient | N/A |
| A49 (Latency Death) | ✅ O(1) | ✅ C++ deterministic | ❌ Không ràng buộc |
| Luật Thép 01/05 | ✅ < 100KB, no YOLO | ✅ YOLO ở đây, binary riêng | N/A |
| INV-129 (Grid Auth) | ✅ Đọc+Ghi Grid | ✅ Chỉ Ghi Ojas/Rupa | ✅ Chỉ Đọc |
| INV-133 (Stigmergy) | ✅ Môi trường = Memory | ✅ Chiếu "bài học" lên Membrane | N/A |

### §3.4. Lợi Ích Trồi Sinh

1. **Đồng bộ tuyệt đối:** C++ ↔ C++ qua MMAP = cùng clock. Không race condition.
2. **Python trở thành tùy chọn:** Deploy lên Raspberry Pi / ESP32 không cần Python → vẫn hoạt động.
3. **Tầng 2 có thể swap:** Thay YOLO bằng MediaPipe, thay TFLite bằng ONNX → Core không biết, không quan tâm.
4. **Testable:** Tầng 1 chạy độc lập với input giả (gradient hardcoded) → Unit test thuần C++.

---

## §4. INVARIANTS MỚI

### INV-CORE-134: Retinal Projection (A57)
```
∀ grid ∈ System:
  grid = Retina(Camera_Projection)
∧ grid ≠ WorldMap
∧ resolution(grid) = FIXED
∧ complexity(world) = UNBOUNDED
∧ richness = temporal_history(Membrane) × gradient_diversity
```
Grid là Võng mạc, không phải bản đồ. Cấm phình Grid để "chứa thế giới".

### INV-CORE-135: Thalamus Sovereignty
```
∀ perception_pipeline:
  Thalamus(kaya_vision) ∈ C++
∧ Thalamus ∩ Core = ∅  (Binary riêng biệt)
∧ Thalamus → MMAP → Core  (Luồng 1 chiều)
∧ ¬∃ path: Core → Thalamus  (Core không điều khiển Thalamus)
```
Đồi Thị là C++ riêng biệt. Core không biết Thalamus tồn tại.

### INV-CORE-136: Python Optionality
```
∀ deployment:
  System_alive ⟺ (Tầng_1_running ∧ Tầng_2_running)
∧ Tầng_3(Python) ∈ OPTIONAL
∧ crash(Tầng_3) → System_alive = true  (Hệ sinh thái vẫn sống)
```
Python là thiết bị ngoại vi xa xỉ. Không phải bộ phận sống còn.

---

## §5. KẾ HOẠCH THI CÔNG MỚI (Triết Lý Thin Semantic Membrane)

> **[BÃI BỎ TỪ 07/05/2026]** Kế hoạch "Port YOLO sang C++" đã bị hủy bỏ sau khi Người Đào Kênh ngộ ra chân lý về "Màng Dán Ngữ Nghĩa Mỏng" (Thin Semantic Membrane).

Việc nhét YOLO vào C++ là sự **thừa thãi** và đi ngược lại triết lý Dukka. Chúng ta **ĐÃ CÓ** màng ngữ nghĩa ngay bên trong Lõi (`vision_buffer[idx]`). 

### §5.1. Cơ Chế Màng Ngữ Nghĩa Đa Hình (256-Class Polymorphism)
Lấy cảm hứng từ Magika (với 214 nhãn phân loại file), một byte `zen_u8` trong C++ chứa được chính xác **256 giá trị**. Chúng ta có 214 nhãn từ YOLO/Magika và dư 42 ô dự phòng.
- **Thalamus (Python):** Chạy mạng Neural nặng nề để detect object. Khi thấy đối tượng, nó không ghi 0xFF, mà nó ghi **Class ID (0..255)** thẳng lên `vision_buffer[idx]`. (VD: Mặt người = 42, Bàn tay = 15).
- **Citta Core (C++):** Cấm tuyệt đối việc tra bảng `if (class == 42)`. Thay vào đó, bộ Gen 32-byte của kiến sẽ dành ra 1 byte làm **Thụ thể vị giác (Taste Receptor)**.
- **Tiến hóa Tự nhiên:** Lõi tính toán `affinity = 255 - abs(vision_buffer[idx] - dna.taste_receptor)`. Kiến nào đột biến ra `taste_receptor = 42` sẽ hấp thụ được cực nhiều năng lượng từ Mặt người. Nếu Mặt người là nguồn sống, bầy kiến số 42 sẽ sinh sôi nảy nở. 

### §5.2. Lớp Màng Tự Học (Self-Learning Membrane) & Sự Cách Ly Tối Thượng
Với 256 nhãn dán, Lõi Citta hoàn toàn mù chữ nhưng lại có khả năng **Tự học Ngữ nghĩa thông qua Chọn lọc Tự nhiên**:
1. Thalamus dán nhãn thế giới bằng các con số vô tri (0..214).
2. Môi trường quy định nhãn nào là an toàn, nhãn nào là cái chết (thông qua lượng Ojas và Heat chiếu xuống).
3. Bầy kiến tự động đột biến DNA để "khớp" (Resonance) với các nhãn an toàn, và sinh ra "Sẹo" (Membrane/Phe_B) để cảnh báo đồng loại về các nhãn độc hại.

Lõi Citta (1000 FPS) mãi mãi bất tử. Nếu Python chạy chậm (10 FPS), hệ sinh thái chỉ trôi chậm lại. Nếu YOLO nhận diện sai, bầy kiến sẽ coi đó là "ảo ảnh môi trường" và tự điều chỉnh cách săn mồi. **YOLO chỉ là một đám mây hóa chất 256 màu, còn bầy kiến tự quyết định màu nào có thể ăn được!**

## §6. CHÂN LÝ VỀ NGŨ CĂN (THE SENSORY MATRIX FALLACY)

> *"Với EVO 66 và 67 chúng ta không thêm matrix ngũ căn, nó tự trồi lên, và có vẻ như ta không còn cần đưa ngũ căn vào matrix nữa phải không?" — Người Đào Kênh, 14:23 06/05/2026*

Ở những thế hệ đầu tiên (EVO-30 đến EVO-54), dự án đã sai lầm khi cố gắng lập trình "Ngũ Căn" (Camera/Mic) vào bên trong bộ Gen của kiến Citta. Đó là di chứng của AI Cổ điển: Cố gắng xây dựng một trung tâm não bộ để "nhìn" và "nghe" thế giới.

Sự giác ngộ tột độ của EVO-66 (Khí Quyển) và EVO-67 (Chủ Quyền Võng Mạc) là sự trở về với triết học Nguyên thủy (Abhidhamma): **Ngũ Căn KHÔNG nằm trong con kiến. Ngũ Căn là MÔI TRƯỜNG.**

### §6.1. Sự Dịch Chuyển Mô Hình (Paradigm Shift)

| Quan điểm cũ (AI hiện tại / EVO cũ) | Quan điểm mới (Citta EVO-67) |
|---|---|
| Robot có camera (mắt), mic (tai) | Thiết bị có camera, mic. **Kiến thì không.** |
| "Giác quan" nằm trong não robot | **5 giác quan là 5 kênh hóa chất trên mặt đất.** Kiến chỉ việc bò lên. |
| Học = Cập nhật trọng số mạng neural | Học = Thay đổi địa hình Membrane (Sẹo Stigmergy). |

### §6.2. Ánh Xạ Ngũ Căn Vào Vật Lý Lưới (Grid)

Trong Phật giáo, 5 Căn đầu (Nhãn, Nhĩ, Tỷ, Thiệt, Thân) là phần cứng vật lý thuộc về thế giới. Ý Căn là bộ xử lý. Citta ánh xạ tuyệt đối nguyên lý này:

1. **5 Căn Vật Lý = 5 Kênh Hóa Chất (R, G, B, A, W) + Heat**
   - **Nhãn Căn (Camera):** Không truyền hình ảnh cho kiến. Nó là Mặt Trời, chiếu Ojas (Kênh R) xuống lưới.
   - **Nhĩ Căn (Microphone):** Không truyền âm thanh. Nó tạo rung động, nén thành Lực Căng (Tension/Heat) dội vào lưới.
   - **Khứu Căn (BLE):** Thổi Pheromone (Kênh A) lướt qua mặt đất.
2. **Ý Căn (Tâm) = Bộ Gen 32-byte (SoulboundDNA)**
   - Con kiến vĩnh viễn Mù, Điếc, Câm. Nó chỉ là một cỗ máy xử lý Tension ở lõi 32-byte. Nó không cần biết "Khuôn mặt" là gì. Nó chỉ phân biệt các gradient khác nhau.

**Hệ quả tối thượng:** Không cần "Sensory Fusion" phức tạp. Không cần ma trận ngũ căn. Python chỉ là cái màn hình TV — bạn có thể tắt TV, đập vỡ nó, và hệ sinh thái Citta vẫn sống, vẫn thở, vẫn tiến hóa trên một con chip ESP32 5 đô la trong góc phòng.

---

## §7. BÃI BỎ "BÀN TAY CỦA CHÚA" (THE HAND OF GOD FALLACY)

> **[BÃI BỎ TỪ 07/05/2026]** Kế hoạch "Nhóm Dinh Dưỡng Dân Chủ (Phase 2: Quorum Nutrients 2-Pass)" chính thức bị bãi bỏ vì vi phạm nghiêm trọng Bộ lọc Tối Thượng INV-CORE-137.

### §7.1. Chân Lý Pha Loãng (Physical Dilution)
Trong hệ sinh thái nguyên thủy, amip không có "Hội đồng chia cơm". Nếu 10 con amip bu vào cùng một giọt nước đường, lượng đường tự động chia 10. Đó là Vật Lý.

Citta **ĐÃ CÓ** sự pha loãng tự nhiên này:
```cpp
// citta/samsara_metabolism.hpp
int local_quorum = citta_select(quorum_grid[q_idx] > 0, quorum_grid[q_idx], 1);
int food_only = raw_food / local_quorum;
```
Đó là tất cả những gì cần thiết. Thuật toán `Quorum 2-Pass` (Vòng 1 quét tổng nhu cầu, Vòng 2 chia tỷ lệ) là một "Bộ Kế hoạch Trung ương", một "Bàn tay của Chúa" (Hand of God) nhân tạo và phi tự nhiên.

### §7.2. Sự Giác Ngộ Của Cạnh Tranh (The Edge of Chaos)
Sự giành giật thức ăn không phải là lỗi cần vá, mà là **động lực tiến hóa**:
- Quá đông → Thức ăn bị pha loãng (`food_only` giảm).
- Thiếu thức ăn → Kiến chết khô (Apoptosis do Reserve = 0).
- Dân số giảm → Cạnh tranh giảm → `local_quorum` giảm → Thức ăn lại dồi dào.
Đây chính là vòng lặp cân bằng tự nhiên khốc liệt nhưng vĩnh cửu. Sự thô mộc của tự nhiên chính là Kho báu.

---

## §8. SSOT Cross-Reference

- **02_CITTA_INV.md:** INV-CORE-134 (Retinal Projection), 135 (Thalamus Sovereignty), 136 (Python Optionality)
- **04_CITTA_ALGEBRA.md:** A56 (Stigmergy) — Nền tảng lý thuyết
- **05_MAYA_ALGEBRA.md:** §A56 (Góc nhìn Màng) — Python HUD Read-Only
- **66_AQUIFER_ECOLOGY.md:** §10 (Stigmergy Axiom) — Môi trường là Bộ nhớ
- **GEMINI.md R.1.C:** Maya Daemon — Cần cập nhật vai trò Python
