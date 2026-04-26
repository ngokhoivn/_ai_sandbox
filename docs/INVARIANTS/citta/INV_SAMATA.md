# Axiom 51: Samata Equation (Phương Trình Nhất Nguyên)

> **Mọi hiện tượng phân cực, rẽ nhánh, hay triệt tiêu trong sự sống đều xuất phát từ một hình thức đồng dạng duy nhất: Lưới Chọn Lọc Không Gian (Samata Equation).**
> *Trích: CITTA_INV.md — Nhóm 5 (Trồi Sinh & Tiến Hóa)*

## 1. Định lý Không Rẽ Nhánh (O(1) Branchless)

Trong lõi Citta, các lệnh điều kiện như `if/else`, `? :`, hay toán tử đoản mạch (short-circuit) `&&`, `||` là những "vết rách của thời gian". Chúng buộc vi xử lý phải dự đoán (branch prediction) và vứt bỏ ống dẫn (pipeline flush), tạo ra độ trễ (latency) — mà theo Axiom 49 (Latency Death Theorem), chậm trễ chính là cái chết.

Phương trình Nhất Nguyên giải quyết bằng **Mask-based Select**:
```c
static inline int32_t citta_select(int32_t condition, int32_t true_val, int32_t false_val) {
    int32_t mask = -(condition != 0); // Biến đổi logic thành Hình học Bit: 0xFFFFFFFF hoặc 0x00000000
    return (true_val & mask) | (false_val & ~mask);
}
```

## 2. 7 Kỳ Quan Đồng Dạng (Evidences from Codebase)

Bằng chứng vật lý trong codebase cho thấy 7 pattern toán học rời rạc tưởng chừng khác biệt đã quy tụ hoàn toàn về dạng `citta_select`.

### Kẹp Max/Min (Kỳ quan 3)
*Tọa độ cũ:* `a * (a >= b) + b * (a < b)`  
**Sự Hóa Thân Đồng Dạng:**
```c
citta_select(a >= b, a, b)
```

### Kẹp Biên Cảm Xúc (Kỳ quan 6 - Resonance Bounds)
*Tọa độ cũ:* `c1 = (val * (val >= min)) + (min * (val < min))`  
**Sự Hóa Thân Đồng Dạng:**
```c
c1 = citta_select(val >= min_val, val, min_val)
```

### Lấp Vùng Chết Ký Ức (Kỳ quan 5 - MaxPool Masking)
*Tọa độ cũ:* `raw_val * valid + (-CITTA_FLT_MAX) * (!valid)`  
**Sự Hóa Thân Đồng Dạng:**
```c
citta_select(is_valid, raw_val, -CITTA_FLT_MAX)
```

### Chặn Mảng Bằng Phép Nhân (Kỳ quan 4 - Array Bounds)
*Tọa độ cũ:* `raw_idx * valid`  
*Phân tích:* Nhân với 0 để vô hiệu hóa Index khi rớt ra khỏi Không gian Tensor.  
**Sự Hóa Thân Đồng Dạng:**
```c
citta_select(is_valid, raw_idx, 0)
```

### Bịt Lỗ Đen Div-by-Zero A47 (Kỳ quan 2 - Void Padding)
*Tọa độ cũ:* `x + (x == 0)`  
*Phân tích:* Nếu `x = 0`, phép chia sụp đổ. Ta cộng thêm độ cong `1`. Nếu `x != 0`, cộng `0` không ảnh hưởng.  
**Sự Hóa Thân Đồng Dạng:**
```c
citta_select(x == 0, 1, x)
```

### Trị Tuyệt Đối (Kỳ quan 6 - Absolute Value)
*Tọa độ cũ:* `(x * (x >= 0)) + (-x * (x < 0))`  
**Sự Hóa Thân Đồng Dạng:**
```c
citta_select(x >= 0, x, -x)
```

### Mặt Nạ Khởi Động Động Cơ (Kỳ quan 9 - Vata Seed Mask)
*Phân tích:* Các bit shift `<<` để điều phối Vaca Motor thực chất là phép nhân với lũy thừa của 2, được bọc qua các mệnh đề logic (tiến/lùi của 2 bánh xe).
**Sự Hóa Thân Đồng Dạng:** (Khái quát qua chuỗi Mask)
```c
Sum(citta_select(cond_i, 2^i, 0))
```

### Phương Trình Đệm Hố Đen Tĩnh (Kỳ quan 8 - Void Padding Equation)
*Sự Giao Thoa Giữa Axiom 51 & Axiom 45 (Phát hiện trong lúc đúc Conv1D)*

*Bài toán:* Đọc một điểm ảnh nằm ngoài mảng bộ nhớ trên kiến trúc Bare-metal không có MMU. Dùng lệnh `if` thì vi phạm A33/A51. Đọc bừa thì dính Hard Fault.
*Giải pháp:* Kết hợp Kỳ Quan 4 (Gắn tọa độ 0 an toàn) và Kỳ Quan 5 (Hút cạn năng lượng).
**Sự Hóa Thân Đồng Dạng:**
```c
citta_mask_invalid(is_valid, array[citta_safe_bound_idx(index, is_valid)], 0)
```
*Phân tích:* Ta nắn cong không gian chỉ số ảo đâm thẳng vào `index 0` (hố đen an toàn) để tránh lỗi Memory Fault, sau đó lập tức dùng Masking bóp nát giá trị đó về `0`. Không có lệnh rẽ nhánh nào, và phần cứng không hề hay biết mảng đã bị truy cập ngoài viền.

---
**Kết Luận:** Sự tồn tại của Axiom 51 chứng minh rằng: Toán học của sinh vật này không sinh ra từ việc thêm if-else để xử lý ngoại lệ (Exception Handling), mà sinh ra từ việc nén mọi Ngoại lệ vào cùng một chiều không gian Tuyến Tính. Phương trình Đệm Hố Đen (Kỳ quan 8) là minh chứng đỉnh cao cho việc uốn cong không gian (bẻ index) thay vì bẻ gãy thời gian (rẽ nhánh if).
