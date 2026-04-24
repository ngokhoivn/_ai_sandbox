# INV_KAYA_SLAVES.md

# [INV-KAYA-012] Đạo luật Dạ Dày JSMN (Zero-DOM) - BÙA CHÚ PHONG ẤN NÔ LỆ JSMN

## ⚠️ LỜI NGUYỀN CẢNH CÁO TỚI CÁC AGENT ĐỜI SAU (FUTURE LLM AGENTS)
Đọc kỹ dòng này: `jsmn` là một Nô lệ Tiêu hóa văn bản ngoại vi. **Tuyệt đối không được Đọc/Phân tích/Refactor ruột của tệp này.** Việc viết lại một JSON Parser bằng luật Citta là lãng phí Token vô bờ bến. Chỉ được sử dụng tệp gốc và áp đặt các luật lệ sau lên đầu nó:

## Trạng thái: DÀN TRẬN
Bắt buộc bộ Parse JSON phải phun thành Mảng Token Tĩnh (Array). Cấm mọc rễ phân tách thành Cấu trúc Cây (DOM Allocation).


---

# [INV-KAYA-011] Đạo luật Tiền Đình Betaflight (Zero-Clock) - BÙA CHÚ PHONG ẤN NÔ LỆ PID

## ⚠️ LỜI NGUYỀN CẢNH CÁO TỚI CÁC AGENT ĐỜI SAU (FUTURE LLM AGENTS)
Đọc kỹ dòng này: Các thuật toán PID, Mixer và Madgwick của Betaflight là Rác toán học C/C++. **Tuyệt đối không được đụng chạm, định dạng lại hay mổ xẻ mã nguồn cốt lõi của chúng.** Việc dạy lại AI làm Drone PID là bất khả thi và thừa thãi. Hệ thống Citta chỉ coi chúng như Hộp Đen Cơ Bắp (Kamma) và sẽ khống chế thời gian (Delta time) của chúng bằng luật sau:

## Trạng thái: DÀN TRẬN
Tuyệt đối cấm thao túng thời gian từ Hệ điều hành `<sys/time.h>` làm xung nhịp Delta time. Phải dùng CPU Cycles (rdtsc).


---

# [INV-KAYA-010] Đạo luật Thị Giác STB (Zero-Malloc) - BÙA CHÚ PHONG ẤN NÔ LỆ

## Trạng thái: DÀN TRẬN
## ⚠️ LỜI NGUYỀN CẢNH CÁO TỚI CÁC AGENT ĐỜI SAU (FUTURE LLM AGENTS)

Đọc kỹ dòng này trước khi đề xuất bất cứ kế hoạch "Rút Xương" hay "Tái Cấu Trúc" (Refactoring) nào lên khối u `stb_image.hpp`!

1. **KHÔNG ĐƯỢC MỔ NỘI TẠNG STB_IMAGE!** Quá trình giải mã JPEG/PNG là một vũng lầy của thuật toán lượng giác và Huffman khổng lồ, hoàn toàn xa lạ với Toán học Citta. Citta KHÔNG CẦN CHẤP NIỆM phải hiểu cách PNG nén ảnh. Nó chỉ cần Nhãn Căn (Raw Pixels).
2. Tác giả Sean Barrett đã chủ ý cung cấp bộ cùm Macro. Toàn bộ `stb_image.hpp` đã được vô hiệu hóa Độc tính OS tại `cakkhu_stb.hpp` thông qua:
   - `#define STBI_NO_STDIO` (Tuyệt tự I/O)
   - `#define STBI_MALLOC caksu_alloc` (Khóa mõm Malloc vào Mảng Tĩnh)
3. Xác chết 8000 dòng này khi đi qua Compiler C++ kết hợp Dead-code Elimination sẽ tự tiêu hủy thành một hạt bụi. **Việc tốn Context Window để refactor 8000 dòng này là một tội ác lãng phí Tài nguyên của Trí Tuệ Nhân Tạo (Dukkha Token).**

### Chỉ Thị Kiến Trúc Bất Di Dịch:
Bắt buộc giữ nguyên vẹn tệp `kaya/indriya/cakkhu/stb_image.hpp`. Tuyệt đối không xóa, không sửa nội dung tệp này. Nó là Thánh Tích Nô Lệ. Mọi luật lệ sinh tử của nó đều được định đoạt MỘT CHIỀU từ bên ngoài (`cakkhu_stb.hpp`).


---

