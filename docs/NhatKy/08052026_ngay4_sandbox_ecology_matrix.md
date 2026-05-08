# BÃI THỬ (SANDBOX): MA TRẬN SINH THÁI AMIP - TẢO (ECOLOGY CAUSALITY MATRIX)

> **Mục tiêu:** Nâng cấp Ma trận Vật lý 6x6 (EVO-77) thành Ma trận Hóa Sinh (Ecology Matrix) để vá 3 lỗ hổng: Nghịch lý Bóng Râm, Dung Môi Nước, và Sinh thái Xác Thối.
> **Trạng thái:** Bản nháp thiết kế (Draft) chờ tích hợp vào Toán học Citta.

---

## I. TẠI SAO MA TRẬN VẬT LÝ EVO-77 THẤT BẠI TRONG SINH THÁI?

Ma trận 6x6 của EVO-77 (Field-Based Control) hoạt động cực tốt cho việc điều khiển Robot di chuyển (Trượt dốc Gradient). Tuy nhiên, nó định nghĩa các mũi tên quan hệ một cách **tuyến tính** và **rời rạc** (`A tăng làm B giảm`).

Sinh thái học không hoạt động tuyến tính. Trong sinh thái, A và B không cộng trừ nhau, mà chúng làm **xúc tác (Catalyst)** cho nhau.
Ví dụ: Xác chết (G) không tự biến thành Ojas (R). Nó cần Nước (B) làm Enzyme xúc tác. Đây là một phương trình $G \times B \rightarrow R$.

---

## II. MA TRẬN SINH THÁI HÓA HỌC (THE ECOLOGY TENSOR)

Chúng ta định nghĩa lại 4 Lực Lượng chủ chốt chi phối hệ sinh thái:
- **[R] Ojas:** Thức ăn / Năng lượng / Tảo / Mother Tree.
- **[G] Rupa:** Xác chết / Rác hữu cơ / Necromass.
- **[B] Water:** Nước / Dung môi sinh mệnh.
- **[W] Amip:** Động vật săn mồi / Bầy đàn.

Ma trận dưới đây biểu diễn **Phương trình Phản ứng (Reaction Equation)** thay vì chỉ mũi tên Vector.

| Chủ thể \ Chịu tác động | [R] Ojas (Tảo) | [G] Rupa (Xác thối) | [B] Water (Nước) | [W] Amip (Thú săn) |
|:---|:---|:---|:---|:---|
| **[R] Ojas (Tảo)** | ⬛ | `➖` | **Shadow Ray:** Nếu $R = 255 \rightarrow \Delta B = +$ (Giữ nước). Nếu $R < 255 \rightarrow \Delta B = -$ (Đốt nước). | **Feeding:** Tỏa mùi hương hút Amip đến ăn. |
| **[G] Rupa (Xác thối)** | **Decomposition:** Gặp [B] thì phân hủy sinh ra Ojas ($G \times B \to R$). | ⬛ | **Pollution:** Làm bẩn nguồn nước nếu mật độ quá cao. | **Toxicity:** Sinh ra Khí độc (Phe_B) đẩy lùi Amip. |
| **[B] Water (Nước)** | **Solvent Catalyst:** Mở khóa tốc độ phân hủy cho [G] biến thành [R]. | **Erosion:** Rửa trôi / Pha loãng độc tố và Xác chết. | ⬛ | **Hydration:** Ngăn chặn Amip bị chết khát. |
| **[W] Amip** | **Predation:** Nuốt chửng [R] làm $R \downarrow$, nạp năng lượng sinh Mitosis. | **Necrogenesis:** Chết đói (Apoptosis) hoặc Bị đè bẹp (Density Crush) biến thành [G]. | **Consumption:** Uống nước làm $B \downarrow$. | ⬛ |

---

## III. MỔ XẺ 3 VÒNG LẶP VĨNH CỬU (THE ETERNAL LOOPS)

### 1. Vòng lặp Khát Nước (The Hydrological Shield)
- Tảo bão hòa (R=255) tạo ra Cây Cao (Mother Tree).
- Cây ném Tia Bóng Râm che chở mặt đất, giúp Nước (B) không bị Mặt trời (Ojas nền) làm bốc hơi.
- Nước tụ lại dưới tán cây, làm dung môi phân hủy bãi rác G bên dưới.
- Bãi rác G phân hủy tiếp tục bơm dinh dưỡng cho Cây R.
👉 **Kết luận:** *Rừng tự giữ nước cho Rừng. Rừng tự nuôi Rừng.*

### 2. Vòng lặp Mũi Tên Độc (The Toxic Starvation)
- Amip (W) bùng nổ dân số, ăn sạch Tảo (R).
- Không còn Tảo → Không còn Bóng Râm → Mặt trời thiêu đốt Nước (B) cạn kiệt.
- Đất khô cằn → Xác chết (G) không thể phân hủy thành Tảo mới.
- Xác chết khô (G) tích tụ tỏa khí độc, cản bước Amip.
- Amip chết đói hàng loạt do hết thức ăn (R) và hết cả Nước (B).
👉 **Kết luận:** *Sự tham lam sinh ra Sa Mạc.*

### 3. Vòng lặp Tái Sinh (The Necromass Rebirth)
- Amip chết hàng loạt tạo ra bãi Xác thối khổng lồ (G).
- Khí hậu thay đổi (Mưa nhân tạo từ Đứa trẻ), Nước (B) ập đến.
- Dung môi Nước (B) hòa tan bãi Xác (G) khổng lồ, tạo ra vụ nổ dinh dưỡng (Ojas R cực đại).
- Một Mother Tree mới mọc lên từ đống xác chết của Thế hệ cũ.
👉 **Kết luận:** *Cái chết không phải là Hư Vô, Cái chết là Vườn Ươm của sự sống.*

---

## IV. BƯỚC TIẾP THEO (ACTION ITEMS)
- Viết các hàm PDE C++ thể hiện xúc tác $G \times B \to R$.
- Kích hoạt cơ chế `shadow_ray` (Tia Bóng Râm) trong Vòng quét Raster của Màng Ojas.
- Định hình hàm Apoptosis của Amip để xả Xác chết (G) ra lưới Rupa `g_loka_map[G_RUPA]`.
