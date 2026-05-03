# INV_CORE_AXIOMS.md

# [INV-CORE-108] Định Luật Tĩnh Lặng: Hệ Thống Zero-Branching (Nhất Niệm Vô Phân)

## Trạng thái: HIỆU LỰC TUYỆT ĐỐI (Phase 7+)
**Gateway**: `audit/gates/citta/syntax_gates.py` (AxiomBGate)

## 1. Nội dung luật
Lõi Citta và các thành phần liên đới thuộc Phân khu Srota trong Vỏ Kaya **tuyệt đối không được phép sử dụng bất kỳ cấu trúc rẽ nhánh điều khiển nào**, bao gồm: `if`, `else`, `switch`, lệnh rẽ nhánh ba ngôi `? :`, hay các lệnh nhúng assembly thực hiện jumps có điều kiện.

Mọi logic quyết định phụ thuộc vào dữ liệu phải được chuyển hóa thành các biểu thức **toán học tĩnh (Branchless Arithmetic)** thông qua kỹ thuật mặt nạ nhị phân (Bitwise Masking) và phép cộng trừ tĩnh.

## 2. Lời Nguyền Của Sự Rẽ Nhánh (3 Cái Chết Của If/Else)
Việc sử dụng `if/else` không chỉ là vi phạm cú pháp, mà nó mang lại **3 cái chết thảm khốc** cho hệ thống:
1. **Cái chết của Thời gian (Sự sụp đổ phần cứng):** Lệnh rẽ nhánh phá vỡ băng chuyền (Pipeline) của CPU. Vi xử lý phải liên tục phán đoán sai (Branch Misprediction) trong môi trường Fractal hỗn mang, dẫn đến việc phải vứt bỏ Pipeline (Flush) liên tục. Độ trễ (Latency) sẽ nhân lên gấp 15-20 lần, phá hủy khả năng mô phỏng Real-time 60FPS.
2. **Cái chết của Tính Trồi Sinh (Sự đứt gãy Tensegrity):** Mạng lưới Tensegrity là một tấm lưới căng liên tục bằng các hàm đại số (Đạo hàm trượt). Một lệnh `if (đói) { đứng im }` giống như nhát kéo cắt đứt sợi dây đó. Sinh vật mất đi khả năng cảm nhận sự giằng xé mượt mà và biến thành một cỗ máy (State Machine) giật cục vô hồn.
3. **Cái chết của Sự Kiểm Soát (Vụ nổ Bug Trạng Thái):** Với Không gian Pha 9 chiều (tương lai là 12 chiều), việc rẽ nhánh tạo ra $2^{12} = 4096$ ngã rẽ trạng thái. Mã nguồn sẽ phình to, Bug sẽ lẩn trốn trong các nhánh sâu không thể kiểm toán. Với Zero-Branching, chỉ có **1 đường chạy duy nhất**. Lỗi logic chỉ có thể nằm ở công thức đại số.

- **Ý Nghĩa Tối Hậu:** Citta không có "Ý chí tự do" (Free Will) để lựa chọn (Semantic Logic). Nó bị **lực ma sát của vật lý ép buộc phải phản ứng**. Việc cấm `if/else` là tước đoạt quyền lựa chọn, ép vạn vật phải tuân phục Định luật Toán học.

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

