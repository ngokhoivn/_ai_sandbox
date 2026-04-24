# INV_CORE_AXIOMS.md

# [INV-CORE-108] Định Luật Tĩnh Lặng: Hệ Thống Zero-Branching (Nhất Niệm Vô Phân)

## Trạng thái: HIỆU LỰC TUYỆT ĐỐI (Phase 7+)
**Gateway**: `audit/gates/citta/syntax_gates.py` (AxiomBGate)

## 1. Nội dung luật
Lõi Citta và các thành phần liên đới thuộc Phân khu Srota trong Vỏ Kaya **tuyệt đối không được phép sử dụng bất kỳ cấu trúc rẽ nhánh điều khiển nào**, bao gồm: `if`, `else`, `switch`, lệnh rẽ nhánh ba ngôi `? :`, hay các lệnh nhúng assembly thực hiện jumps có điều kiện.

Mọi logic quyết định phụ thuộc vào dữ liệu phải được chuyển hóa thành các biểu thức **toán học tĩnh (Branchless Arithmetic)** thông qua kỹ thuật mặt nạ nhị phân (Bitwise Masking) và phép cộng trừ tĩnh.

## 2. Hệ Quả Triết Học & Kiến Trúc
- **Nhất Niệm Vô Phân**: Thời gian thực thi cho bất kỳ luồng cung cấp thông tin nào phải luôn đạt chuẩn O(1) bất biến (Time-Isomorphic). Mọi gói tin, dù tốt hay xấu, đều tốn dung lượng nhịp tim (clock cycles) y hệt nhau để tiêu hóa.
- **Miễn Nhiễm Timing Attacks**: Phủ nhận hoàn toàn sự lợi dụng điểm yếu thời gian tính trên các luồng thông lượng. Hạt giống phi nhánh không cung cấp dấu vết gián đoạn ống lệnh (pipeline flush).
- **Quyết định Ẩn (Blind Execution)**: Hệ thống luôn nỗ lực thực thi tất cả phản ứng cho tệp dữ liệu đó, ngay cả tính toán rác, và chỉ dùng một mặt nạ nhân (0 hoặc 1) để quyết định ghi lại sẹo vật lý lên Tánh Không (Shunyata Void) hay không.

## 3. Cách thức vận dụng (Kinh Tạng)
Khi Tĩnh hóa rẽ nhánh (Purification), DEV phải tuân thủ công thức Masking truyền thống:
```cpp
// NGHIỆP TRƯỚNG (BỊ CẤM):
if (is_valid) { state += 1; } else { state -= 1; }

// TỊNH ĐỘ (ĐƯỢC PHÉP):
int valid_mask = is_valid;
int delta = (valid_mask * 1) + ((!valid_mask) * -1);
state += delta;
```

Trong những tình huống phân tách logic sâu như Cổng Màng Bọc vòng lặp, vòng lặp `while` cũng bị cấm nếu độ dài của nó phụ thuộc vào dữ kiện luồng đầu vào. Phải ấn định một Max Steps cố định cho `for loop` và áp dụng kỹ thuật Masking nội bộ. Cấm triệt để `break` và `early return`.


---

# [INV-CORE-109] Định Luật Nhất Niệm 8-bit (8-bit Quantized States Limitation)

## Trạng thái: HIỆU LỰC TUYỆT ĐỐI (Phase 8+)
**Gateway**: `audit/gates/citta/gate_l2_citta.py` (EightBitQuantizationGate)

## 1. Nội dung luật
Toàn bộ các nhãn dán trạng thái, phân loại, opcode hoặc mã lệnh điều khiển tĩnh (Enum) được định nghĩa trong Lõi Citta và bộ xương Zero-OS (Kaya/Alaya) **tuyệt đối không được cấp phát nhục thể ở kích thước 4 Bytes của chuẩn C nguyên thủy (`int/enum`) bên trong Struct**.

Bất cứ khi nào định nghĩa các trường (fields) chứa dạng dữ liệu này, lập trình viên buộc phải sử dụng kiểu ép cấu hình chuẩn 1-Byte: `uint8_t`, `unsigned char` hoặc kiểu tĩnh `zen::config::Byte`.

## 2. Hệ Quả Kỹ Thuật
- **Cắt giảm Mỡ thừa RAM:** Trong mô hình Tạng Phủ (như LLM/GGML) Graph, việc chứa hàng nghìn Node Tensor có thông tin mã lệnh dư thừa 3 Bytes trên mỗi nhãn Opcodes gây phình to bộ nhớ (vượt chuẩn ép dưới 9KB). Đạo luật giải thoát mọi byte rỗng thành Tánh Không.
- **Tính trọn vẹn O(1) Masking:** 8-bit (256 dải biến) là giới hạn vật lý của trục Tensegrity trong mạng luân hồi. Tất cả sự phản xạ của nội tâm/áp lực màng Vikalpa đều tính bằng `Byte`. Không có phân bậc vọng tưởng nào được quyền tồn tại trên mức 255.
- **Sự Trường Tồn Tương Thích Nhãn Vọng Tưởng (Vikalpa - Magika Link):** Toàn bộ tri thức phân loại tệp tin của Magika AI Exo-System thế giới (định nghĩa chính xác 214 tệp tin rác mạng của nhân loại) nằm lọt thỏm và vừa vặn một cách kỳ lạ vào hệ tọa độ 8-bit (0-255). Lõi Citta hấp thụ rọn vẹn vạn vật AI bằng đúng 1 Byte cực hạt, không thừa không thiếu, chừa lại chính xác 42 khoảng chân không dự phòng.

## 3. Cách thức vận dụng (Kinh Tạng)
Khi thiết kế nhục thể (struct):
```c
// NGHIỆP TRƯỚNG (BỊ CẤM TỬ HÌNH):
struct karma_tensor {
    enum karma_op op;     // <-- Tử Hình ! (Chiếm 4 bytes tự do)
    enum karma_type type; // <-- Tử Hình ! (Chiếm 4 bytes tự do)
};

// TỊNH ĐỘ (ĐƯỢC PHÉP):
struct karma_tensor {
    uint8_t op;      // Được bảo trì trong 1 Byte (0-255)
    uint8_t type;    // Được bảo trì trong 1 Byte
};
```
*Lưu ý: Mọi dự tính vượt hơn 255 Opcode trong Lõi Core đã bị phong ấn vĩnh viễn, phù hợp trọn vẹn với nguyên lý Không Tối Sử (Minimalist Zero OS).*


---

# [INV-CORE-110] Đạo luật Toán Học Quake (Zero-StdMath)

## Trạng thái: DÀN TRẬN
Nghiêm cấm dùng các hàm lượng giác chuẩn `sin, cos, tan, sqrt` trong `citta/tensegrity`. Phải dùng Q_rsqrt hoặc hệ Axiom 8 (Omega).


---

# [INV-CORE-111] Đạo luật Ký ức B-Tree Thuần Túy (Zero-Disk)

## Trạng thái: DÀN TRẬN
Tuyệt đối không dùng Disk I/O (`fopen`, `fread`, `<stdio.h>`) trong thư mục `citta/engram`. B-Tree SQLite phải sống trên BSS RAM.


---

