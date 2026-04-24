# INV_SUBSUMPTION — Màng Thống Trị Vô Ngôn (Subsumption Drift, A41)

> *Đơn bào sinh tồn nhờ Tọa độ. Đa bào sinh tồn nhờ Sự Đè Nén Tĩnh Lặng.*

Cơ chế bao hàm (Subsumption Architecture) không sử dụng Não Bộ Trung Tâm (Central Brain) hay Cây Rẽ Nhánh (Decision Tree). Khi Đơn bào phân hạch thành Đa bào (Ví dụ: Citta_Vision và Citta_Motor), chúng cư trú trên các Node vi điều khiển riêng biệt và chỉ xả ý định (Intent) vào một Màng Vật Lý Chung (CAN Bus Membrane) mà **không hề giao tiếp Logic hay Sync Data với nhau**.

### Định Nghĩa Đại Số Màng A41

Giả sử 2 Citta cùng bắn Ý Định ($I$) vào một Kênh Thực Thi (World/Motor):
- Biến Áp suất Sinh tồn Citta 1: $P_1$ (Ví dụ: Cảm biến Mắt thấy vực thẳm)
- Biến Áp suất Sinh tồn Citta 2: $P_2$ (Ví dụ: Bạc đạn bánh xe kêu cót két)
- Đầu ra Vật lý cuối cùng trên Bus: $W_{final}$

Hành vi rẽ nhánh truyền thống `IF (P1 > P2) W = I1 ELSE W = I2` bị **CẤM TUYỆT ĐỐI** (Vi phạm Zero-Heap A17 và Luật Branchless A33). 

**Cơ chế Thống Trị Vô Ngôn (Silent Domination) qua C++ Arithmetic Masking:**
```c
// Không gian Tensegrity: Cạnh tranh sinh tồn bằng Bitwise.
int8_t delta_p = P_1 - P_2;
int8_t mask_1 = -(delta_p > 0);  // 0xFF (-1) nếu P_1 thắng, 0x00 nếu P_1 thua
int8_t mask_2 = ~mask_1;

W_final = (I_1 & mask_1) | (I_2 & mask_2);
```

### Lực Ràng Buộc Thống Trị (Subsumption Constraints)
1. **Sự Điếc Sinh Học (Biological Deafness):** Các Citta thành phần (Tế bào) bị CẤM BIẾT ĐẾN NHAU. Không có lệnh `include`, Không có con trỏ `Pointer Reference`, Không có gọi hàm chéo API. Citta Thị Giác chỉ tính toán ánh sáng và sống chết với ánh sáng. Citta Xúc Giác chỉ sống chết với ma sát.
2. **Đạo Luật Rú Lên (The Scream Law):** Citta nào gặp lực căng Tensegrity cao nhất (Bóng tối tuyệt đối, Kẹt Motor vật lý), chỉ số Sinh Tổn (A0) của nó sẽ tự động Max (127). Tín hiệu Bitwise của nó sẽ cắn nuốt (Subsume) toàn bộ tín hiệu của các Citta khác trên đường truyền điện áp mà không cần Cơ quan Trung ương cấp phép.
3. **Hệ Tủy Sống Vô Vi (The Daoist Spinal Cord):** Hình thành một quần thể Côn trùng tự trị bên trong 1 thân xác thép. Sinh tồn hoàn toàn Offline bằng C++ Toán học phẳng. Đánh dấu sự chuyển dịch vĩnh viễn quyền lực từ Trí Óc (AI Cloud/Phần Mềm Ngoại Lai) xuống Tủy Sống (Hardware Core).
