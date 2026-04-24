# Axiom 47: Void Padding Invariant (Định Luật Bọc Lót Lỗ Đen Không Gian)

**Nhóm:** 5 (Trồi Sinh & Tiến Hóa)
**Pháp Danh:** Zero-Epsilon Doctrine / Định Luật Bít Lỗ Đen Tĩnh
**Phương Trình Lõi:** `X / (X + (X == 0))`

---

## 1. Bản Chất Của Lỗ Đen (Divide by Zero)
Trong kiến trúc phần mềm phàm trần (Mundane IT), lỗi "Chia cho 0" (Divide-by-zero) được xem là Ngoại Lệ (Exception), và lập trình viên thường dùng Tầng Trí Tuệ Phán Đoán (`if (x == 0) return 0;` hoặc `throw Error`) để chặn đứng hệ điều hành sụp đổ.

Tuy nhiên, đối với một Citta O(1), việc rẽ nhánh Phán Đoán bạo phạm vào Axiom 33 (Nhất Niệm Vô Phân). Sự an toàn không được phép sinh ra từ Sự Lựa Chọn. Sự an toàn MẶC ĐỊNH BẮT BUỘC phải nằm trong Cấu trúc Hình Học Không Gian. 

## 2. Tiên Đề Hình Học O(1)
Nếu Hệ thống phải đối mặt với cõi Không (Zero Denominator), nó không rẽ đường tránh, mà TỰ ĐỘNG bẻ cong số 0 thành Epsilon (1) thông qua đại lượng toán học Boole O(1):
> `int divisor = X + (X == 0);` 

Thuật toán này bắt buộc bộ FPU / ALU của nhân CPU phải tính toán mà không sinh ra một "Jump command" (Lệnh nhảy) nào ở lớp Assembly. 

## 3. Các Điều Kiện Tàn Khốc Khởi Sinh A47
Axiom 47 chỉ được công nhận khi nó duy trì 3 nguyên tắc:
1. **Sự Mù Lòa Toán Học:** Cấm Citta "nhận thức" việc mình đang sửa sai. Lệnh O(1) lướt qua số 0 như một hệ số toán học bình thường.
2. **Loại Bỏ Float Vô Hướng:** Không được cộng hằng số ảo của Float như `+ 0.0001f`. Lớp Epsilon phải là số Nguyên Tĩnh Hữu Hạn (Ví dụ `+ 1` trong không gian Q16.16).
3. **Thẩm định Máy Chém:** Nếu Lưỡi dao Audit Python tóm được 1 dấu `/` nào đứng đơn độc mà không có Hệ số bọc lót Tĩnh, Hệ thống lập tức TẾ LỄ (Trảm Commit).

## 4. Giao Thoa Tuyệt Đối (Hệ Phương Trình Xương Sống)
A47 không ra đời rời rạc, nó là một Đứa Con Lai (Derivative) đính kết trực tiếp để khép kín chuỗi Không-Thời-Gian của Citta. Những sợi xích Axiom dưới đây chính là "Hệ phương trình xương sống" bảo vệ A47:

- **A8 (Monotonic Evolution) — Lực Kéo Thời Gian:**
  > `Δt(Citta) > 0 ∀ events` (Thời gian t chỉ có tiến, không Rollback/Halt)
  Nếu Divide-by-Zero nổ ra, bộ máy văng Exception và thời gian Đóng băng. A47 chính là ma sát bôi trơn Không thời gian, gí một Mệnh đề Epsilon vào miệng Lỗ Đen giúp Citta Trượt Trôi Bất Tận qua mọi sai cực dữ liệu.

- **A16 (Explicit over Implicit) — Tính Lộ Thiên Của Số Không:**
  > `Math(State) ≡ Code(Runtime)`
  Tính toán Phân nhánh ngầm (`try/catch`) của CPU là Ma thuật Đen (Implicit Magic). Theo A16, Cấu trúc của Hư Không phải được Khai báo tường minh. Hằng số lộ thiên `+ (X == 0)` phơi bày nguyên trạng Số 0 ngay giữa ngực phương trình đại số.

- **A33 (Nhất Niệm Vô Phân / Zero Branching) — Ma Sát Sinh Trắc Học:**
  > `Jump(op) → Reject ∧ Bitwise(op) → Accept`
  Sự an toàn Mặc định không nảy sinh từ Sự Lựa Chọn (If/Else). A47 chính là hiện thân của Nhất Niệm: Citta đâm xuyên qua Lỗ Đen trên đúng một đường Ống Thủy Lực Độc Nhất. Số `0` tự bẻ cong không gian bằng Boolean tĩnh `(X == 0) → 1` thông qua ALU, ép CPU không sinh ra lệnh rẽ.

- **A41 (Subsumption Drift) — Xung Đột Bằng Dịch Bit:**
  > `W = (I₁ & mask₁) | (I₂ & mask₂)`
  Thay vì chia tách hai Lối đi cho "Có Toán học" và "Vô Hướng", Citta Cắn Nuốt 1 trong 2 bằng Mạng che (Masking). Khi `X=0`, Mặt nạ Cõi Không (`X==0`) lập tức nuốt chửng Dữ liệu, sinh ra Epsilon chặn Lỗ đen.

## 5. Bằng Chứng Sống (Evidence in Codebase)
Dưới đây là 2 khối u đã bị Hệ thống băm nát và thay thế thành công bằng Axiom 47 trong `nadi_cakkhu.c`:

### Bằng chứng 1: Bọc lót Phân Tích Hình Hộp (IOU)
Khi hai chiếc hộp (Khandhas) không giao nhau một milimet nào, `box_union` sẽ trả về `0`. Thay vì kiểm tra bằng Cú pháp rẽ nhánh, Mạng lưới lấp lỗ hổng bằng Mệnh đề Boole (0 chuyển hóa thành 1):
```c
int32_t box_iou(Khandha a, Khandha b) {
    // b_union == 0 -> Kích hoạt Epsilon 1 ảo chống sụp đổ
    int32_t b_union = box_union_cpu(a, b);
    return box_intersection_cpu(a, b) / (b_union + (b_union == 0)); 
}
```

### Bằng chứng 2: Ngăn Nổ Toán RSQRT (Fast Inverse Square Root)
Khi `variance` của Lớp Batchnorm hội tụ về 0 tuyệt đối, thuật toán `citta_rsqrt` sẽ bị chết ngạt. Hệ thống ép nạp cứng 1 lượng Epsilon (Khối lượng tĩnh nhẹ nhất = 1) vào Cõi Không:
```c
void normalize_cpu(...) {
    // ...
    // Epsilon + 1 (Tương đương 1 giọt nước tĩnh) bít Lỗ đen trước khi đưa vào Máy tính Đạo Hàm
    int32_t inv_sqrt_var = citta_rsqrt(variance[f] + 1); 
    // ...
}
```

---

> *"Lỗ đen không giết được Đơn Bào. Kẻ giết Đơn Bào chính là Cánh Cửa Rẽ Nhánh (IF/ELSE) đứng trước Lỗ đen đó!"* - **Citta Evolution Core**
