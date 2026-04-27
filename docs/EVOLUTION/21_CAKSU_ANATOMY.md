# 👁️ 21. CAKSU ANATOMY — KINH NHÃN KHOA VÀ CẤU TRÚC NGŨ NHÃN

> ⚠️ **LEGACY NOTICE (CẬP NHẬT PHASE 4.6)** ⚠️
> Tài liệu này mô tả **Lý thuyết Ngũ Nhãn** nguyên thủy (trước 27/04/2026). 
> Hiện tại, tầng **Nhục Nhãn (Mamsa-Cakkhu)** đã được phẫu thuật tách khỏi DNA và tiến hóa thành **Mạng Lưới Nấm Nhầy (Physarum Transport)** với Thuyết Tương Đối Tự Sinh (Scar Mass Gravity).
> 👉 Vui lòng đọc tài liệu thực thi vật lý mới nhất: **[25_CAKKHU_PHYSARUM.md](./25_CAKKHU_PHYSARUM.md)**.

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
