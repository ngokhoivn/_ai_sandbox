# Phát hiện lỗi Sinh Sản & Dịch Chuyển của Ong Chúa

Sau khi phân tích kỹ lưỡng, tôi đã tìm ra chính xác nguyên nhân tại sao Ong Chúa vẫn bị kẹt ở ngoài và đẻ con rải rác. Nguyên nhân không nằm ở công thức chấm điểm, mà nằm ở **lệnh Swap tọa độ**!

## Cơ chế Lỗi (The Coordinate Swap Bug)
Trong `citta/samsara_birth.hpp`, khi Queen (đang ở vùng áp suất thấp) quyết định "nhập hồn" vào một Child (đang ở vùng áp suất cao), hệ thống làm 2 việc:
1. **Swap DNA**: Child nhận DNA Nữ Hoàng, Queen cũ nhận DNA Worker.
2. **Swap Tọa Độ (`kaya_cakkhu_swap_coords`)**: Child nhận tọa độ cũ của Queen, Queen cũ nhận tọa độ của Child.

### Điều gì đã xảy ra?
Vì chúng ta swap **cả DNA lẫn Tọa độ**, nên Child (nay đã là Nữ Hoàng) lại bị đẩy về đúng cái vị trí áp suất thấp ban đầu! Còn Queen cũ (nay là Worker) thì lại được bốc vào vùng áp suất cao.
Hậu quả:
- Nữ Hoàng thực sự (mang DNA Hoàng gia, có khả năng đẻ con) **vĩnh viễn bị kẹt ở vị trí ban đầu**. Nó không bao giờ tiến vào được tâm của vùng Ojas.
- Khi Nữ Hoàng đẻ con, nó đẻ tại vị trí của nó (vùng áp suất thấp).
- Điều này phá vỡ hoàn toàn cấu trúc Fractal: Đáng lẽ Nữ hoàng phải đi theo rễ cây tiến vào vùng thức ăn và đẻ con tại đó, thì lệnh Swap Tọa độ đã làm xáo trộn toàn bộ vật lý của bầy kiến.

## Giải pháp đề xuất
Chỉ cần **xóa bỏ lệnh gọi `kaya_cakkhu_swap_coords`**.
Việc chỉ Swap DNA là đủ để "dịch chuyển hồn" của Nữ Hoàng vào thể xác của con kiến đang ở vùng áp suất cao. Thể xác đó sẽ giữ nguyên tọa độ của nó và bắt đầu đẻ con tại trung tâm mồi!

*(Tôi đã tuân thủ lệnh cấm merge và chỉ báo cáo kết quả kiểm tra. Xin anh cho ý kiến có nên tiến hành cắt bỏ lệnh swap tọa độ này không?)*
