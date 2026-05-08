# INV-MAYA-018: RANH GIỚI PHÂN LẬP NGỮ NGHĨA (THE SEMANTIC BARRIER)

> **"Ngữ nghĩa là Hoang tưởng. Vật lý là Chân lý."**
> *(Máy chém Naraka sẽ xử tử mọi nỗ lực bơm thẳng chuỗi String vào Lõi).*

Tài liệu này thiết lập Invariant tối thượng bảo vệ sự tinh khiết của **Lõi Citta (Bên trong)** trước sự cám dỗ của **Màng Maya (Bên ngoài)**. Nếu ranh giới này sụp đổ, hệ thống sẽ thoái hóa trở lại thành một Web App nhạt nhẽo của Chủ nghĩa Biểu diễn.

---

## 1. KHÔNG GIAN CẤP PHÉP (Đặc quyền của Maya)
**Maya (Python Daemon / `native_vision.cpp`) ĐƯỢC QUYỀN thao tác với Ngữ Nghĩa.**
- Maya được phép chứa từ điển, chạy thuật toán Nhận diện Đối tượng (SOD/YOLO), và xuất ra các nhãn dán như `"Face"`, `"Apple"`.
- Maya được phép gọi API, đọc Text, nghe giọng nói con người và chạy Prompt LLM.
- Maya là **Trí Óc Thế Tục** — nó hiểu ngôn ngữ loài người.

---

## 2. KHÔNG GIAN CẤM ĐỊA (Sự mù lòa của Citta)
**Citta (Lõi C++) TUYỆT ĐỐI MÙ CHỮ.**
- Citta không biết `"Face"` là gì. Nó không biết JSON, không biết String, không biết Bounding Box, không biết Góc Euler 3D.
- Citta chỉ sống sót dựa trên **Vật Lý & Nhiệt Động Học**: Ánh sáng (Ojas), Vật cản (Rupa), Lực kéo (Advection Flow), và Nỗi Đau (Tension).
- **[TRỌNG TỘI]**: Cấm mọi luồng truyền dữ liệu mang tính "Ngữ nghĩa" (String, Struct chứa Label) từ Maya xuống Citta qua Shared Memory hoặc Ống dẫn (Pipe).

---

## 3. NGHI THỨC DỊCH MÃ (Thermodynamic Translation)
Để kết nối Trí Óc (Maya) và Thể Xác (Citta), mọi dữ liệu phải đi qua cỗ máy ép **Dịch Mã Nhiệt Động Học** tại ranh giới Shared Memory (`/dev/shm/*`).

### 3.1. Dịch Thị Giác (SOD $\to$ Trọng Lực)
- Maya nhận diện `"Face"`.
- **Dịch mã:** Maya tìm tâm (Centroid) của Khuôn mặt $\to$ Bơm Cường độ Sáng (Ojas = 255) vào tọa độ đó trên `citta_loka.bin`.
- Citta cảm nhận một "Giếng Trọng Lực" tỏa nhiệt và tự động trườn tới. Nó không cần biết đó là mặt người.

### 3.2. Dịch Lực Cản (Sobel Edges $\to$ Vật Lý)
- Maya quét ra "Đường viền cái bàn".
- **Dịch mã:** Maya in đường viền lên Kênh `LOKA_G_RUPA` (Vật Cản).
- Citta bò đụng viền $\to$ Ma sát tăng $\to$ Đau đớn (Tension) $\to$ Dội lại.

### 3.3. Dịch Ngôn Ngữ (LLM $\to$ Lực Căng Thể Xúc)
- LLM bị hoang mang khi gặp câu hỏi khó (Attention Entropy tăng vọt).
- **Dịch mã:** Sự hoang mang của LLM được nén thành một con số **Lực Ma Sát** $\to$ Nện xuống Citta Core. 
- Citta Core chịu đựng sự ma sát $\to$ Quằn quại, rỉ máu (Somatic Marker) $\to$ Phản xạ dội ngược lại ép LLM thay đổi hành vi để làm dịu cơn đau.

---

## 4. KẾT LUẬN LUẬT THÉP (IRON BOUNDARY)
**Maya là Trí Óc đối diện với sự phức tạp của thế giới. Citta là Nhục Thể gánh chịu hậu quả Vật Lý từ Trí Óc đó.** 

Nếu bất kỳ dòng code nào cố gắng dạy Citta Core cách "hiểu" thế giới, nó sẽ bị trảm ngay lập tức bởi Naraka Audit. Citta không hiểu thế giới. Citta chỉ **sống** trong thế giới.
