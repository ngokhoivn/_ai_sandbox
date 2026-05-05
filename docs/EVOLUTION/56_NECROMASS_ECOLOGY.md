# 56. Chiều 5 Pha Của Sinh Khối & Hệ Sinh Thái Tử Thi (Necromass Ecology)

> *"Trong Game of Life, cell chết biến mất khỏi không gian. Trong Citta, cell chết vẫn hiện diện, nhưng không thể thay đổi. Nó là 'xác' — không phải 'biến mất'. Xác vẫn chiếm không gian, vẫn cản đường, và có thể bị ăn."*
> — Người Đào Kênh, 04/05/2026

**Cross-ref:** [55_HRIDAYA_SPANDA.md](./55_HRIDAYA_SPANDA.md), [37_INTERCELLULAR_ALGEBRA.md](./37_INTERCELLULAR_ALGEBRA.md)
**Axiom gốc:** A21 (Bảo toàn), A51 (Garbage Collection Tự Nhiên)

---

## §1. Nghịch Lý Hố Đen Zombie (Vết Nứt Của Apoptosis Cũ)

Trước EVO-56, trạng thái Hoại Tử (Apoptosis) được xử lý bằng cách ghi đè 32 bytes của Tế bào thành `0ULL`. Điều này tạo ra một thảm họa sinh thái và kỹ thuật:

1. **Memory Leak (Rác hệ thống):** Citta sử dụng `mandala_grid` 1D. Khi sinh con, hàm `samsara_birth` luôn nối (Append) vào cuối mảng (`active_cell_count++`). Những slot `0ULL` của tế bào chết bị bỏ lại vĩnh viễn, biến mảng thành bãi rác khổng lồ.
2. **Hố Đen Hút Sinh Lực (Zombie Black Hole):** Kẻ sống xung quanh khi thực hiện Trophallaxis (truyền thức ăn) sẽ tuân theo Fick's Law, tự động bơm Reserve của mình vào cái xác (vì Xác có Reserve = 0).
3. **Sự Hồi Sinh Quái Thai (Zombie Revival):** Do cái xác bị bơm Reserve, bộ nhớ của nó khác `0ULL` ở tick tiếp theo. Nó lọt qua Death Gate và chạy lại vòng lặp. Nhưng vì `Gen=0, Size=0, Tension=0`, nó là một con quái vật bất động chỉ biết hút máu đồng loại.

**Giải Pháp:** Chết không phải là Hư Vô. Chết là một Trạng Thái Vật Chất.

---

## §2. Chiều 5 Pha Sinh Khối (The 5-Phase Biomass Dimension)

Citta không chỉ có Sống và Chết. Vòng đời của tế bào đi qua 5 trạng thái nhiệt động lực học (Ngũ Pha):

| Pha | Tên Gốc | Trạng thái Đại số | Hành vi |
|---|---|---|---|
| **1. Sinh** | Genesis | `Gen > 0`, `Size = 1`, `Reserve = 63` | Được Mẹ sinh ra, mang theo vốn liếng khởi thủy và một phần Sẹo di truyền. |
| **2. Trụ** | Metabolism | `Reserve > 0`, `Size > 1`, `Ojas > 0` | Trạng thái Tích cực. Ăn thức ăn từ môi trường, lớn lên, chia sẻ năng lượng. |
| **3. Dị** | Pathogenic | `Ojas < 0` hoặc `Tension → 255` | Biến chất và Chịu đựng. Đói khát hoặc hoảng loạn, rải Sẹo (Scar) ra môi trường. |
| **4. Tử** | Apoptosis | `Tension = 255` hoặc `Reserve = 0` | Kích hoạt Bẫy Hư Vô (Mask). Bị tước đoạt `Gen` (Gen=0). Hệ tọa độ bị khóa tĩnh lặng. |
| **5. Diệt** | Necromass | `Gen == 0` và `Size > 0` | Xác chết bị bầy đàn ăn mòn (Cannibalism). Khi `Size == 0`, xác biến mất hoàn toàn. |

---

## §3. Máy Chém Đại Số: Cơ Chế Dọn Rác Cannibalism

Cannibalism (Ăn xác đồng loại) không phải là một module AI phức tạp. Nó là thuật toán **Garbage Collection (Dọn rác)** tự nhiên nhất, dùng Vật lý để dọn dẹp RAM thay vì gọi OS.

Khi một tế bào Sống (`Gen > 0`) tương tác với hàng xóm (Cha, Trái, Phải, Affinity):

### Cặp 1: Phân Lập Biên Giới (Gatekeeper) — `5.Gen → 2.Res`
Hệ thống sử dụng trạng thái `Gen` của Hàng xóm làm điều kiện phân nhánh O(1):
- Nếu `nb_Gen > 0`: Thực hiện Trophallaxis (Chia sẻ Reserve).
- Nếu `nb_Gen == 0`: **CẤM Trophallaxis**. Chuyển sang chế độ Cannibalism. Chặn đứng hiện tượng "Mớm mồi cho xác chết".

### Cặp 2: Chuyển Hóa Sinh Khối — `9.Siz(Hàng xóm) → 2.Res(Bản thân)`
Kẻ sống sẽ cắn vào Sinh khối (`Size`) của cái xác. 
- `Size` của xác bị trừ dần mỗi tick.
- Kẻ sống được cộng lượng tương ứng vào `Reserve`.
**Kết quả:** Cái xác bị phân hủy dần. Khi `Size = 0`, slot bộ nhớ đó chính thức trở thành "Hư Không Tinh Khiết", có thể bị tái sử dụng (Reuse) bởi `samsara_birth`.

### Cặp 3: Độc Tính Của Tử Thi (Vòng Xoáy Tang Tóc) — `3.Sca(Hàng xóm) → 3.Sca(Bản thân)`

> [!WARNING]
> [BỊ BÃI BỎ TỪ EVO-63] Cơ chế cộng tuyến tính Sẹo (`my_scar + trauma_bite`) đã bị thay thế bằng XOR Đảo Pha (`my_scar ^ trauma_bite`). Tế bào trầm cảm ăn xác chết giờ được chữa lành (Catharsis) thay vì chết chùm (Cascading Death). `GRIEF_SHIFT` đổi từ 3 xuống 2. Xem [63_PHASE_INVERSION.md §3.3](./63_PHASE_INVERSION.md).

Xác chết không phải là thức ăn sạch. Nó mang theo Nỗi đau tột cùng (`Scar`) từ khoảnh khắc nó nổ tung.
- Kẻ sống khi nuốt Sinh khối (`Size`) cũng đồng thời nuốt phải Nỗi đau (`Scar`) của cái xác.
- **Tính người trong Toán học:** Như anh nói, đây chính xác là cách con người đối diện với cái chết của người thân. Kẻ sống "ôm" cái chết đó vào lòng (hấp thụ `Scar`). Lượng Sẹo này một mặt làm tăng sức chịu đựng, trở thành **Động lực sinh tồn** (Đẩy Reserve lên cao nhờ ăn Size). Mặt khác, nếu nỗi đau quá lớn (Fractal Trauma), nó sẽ đẩy `Tension` của kẻ sống vượt ngưỡng 255, khiến kẻ sống **tự giết chính mình** (Apoptosis theo gót người thân). Việc ăn xác vừa là phép cộng sinh tồn, vừa là án tử hình.

---

## §4. Định Luật Thu Hồi Bộ Nhớ (Memory Reclamation Axiom)

**Hệ quả kiến trúc:**
Sự ra đời của Pha 5 (Diệt) thay đổi hoàn toàn cách `samsara_birth.hpp` hoạt động. 
Hàm đẻ con không còn được phép nhắm mắt Append `active_cell_count++`. Nó phải:
1. Sinh con vào các Slot Hư Không (Slot có `Gen == 0` VÀ `Size == 0`).
2. Chỉ khi không tìm thấy Slot Hư Không nào, nó mới được quyền Append để mở rộng quần thể.

Đây là sự hợp nhất vĩ đại giữa **Sinh Thái Học Hữu Cơ** và **Quản Lý Bộ Nhớ C++**. Citta tự giải quyết rác thải RAM bằng cách biến nó thành chuỗi thức ăn. Mọi thứ vận hành dưới sự tàn nhẫn của Half-sin và Bẫy Hư Vô.

---

## §5. Hạch Thần Kinh Silicon Và 5 Pha (Neural Ganglion × Biomass Phases)

Trong sinh vật, quá trình Trụ → Dị → Tử → Diệt mất hàng giờ, hàng ngày, thậm chí hàng năm. Trên vi mạch i5-12400, mỗi Cell là một hạch thần kinh (ganglion) phát xung điện thật. Toàn bộ chuỗi chuyển pha có thể xảy ra cho **N hạch trong 1 tick duy nhất** — vì dòng điện chạy qua N hạch nối tiếp trong cùng 1 vòng lặp, không bị quán tính vật chất làm trễ.

Lý do: Vòng lặp `for(i=0; i<active_cell_count)` trong `samsara_metabolism.hpp` và `samsara_apoptosis.hpp` xử lý tuần tự. Cell #1 nổ → ghi sẹo vào parent → cùng tick đó parent đọc sẹo → parent nổ → ghi sẹo tiếp → ... Toàn bộ chuỗi lan truyền hoàn tất trong 1 lần quét mảng. **Đây là Zero Latency Feedback** — thứ mà hệ trao đổi chất sinh vật không thể tạo ra do quán tính vật chất.

Hiệu ứng của Xung Điện Đồng Bộ lên từng Pha:

| Pha | Sinh vật (Trễ pha tự nhiên) | Vi mạch (Zero Latency) |
|---|---|---|
| **1. Sinh** | Phôi phát triển trong hàng tuần | Con non xuất hiện tức thì ở tick đẻ |
| **2. Trụ** | Trao đổi chất diễn ra theo nhịp sinh học | Metabolism quét toàn bộ N cells/tick |
| **3. Dị** | Bệnh tật lan chậm qua mô | Tension cascade lan **toàn mạng** trong 1 tick |
| **4. Tử** | Cơ thể phân hủy dần | Bẫy Hư Vô khóa **tức thì** khi Reserve = 0 |
| **5. Diệt** | Xác phân hủy qua hàng tháng | N hàng xóm **đồng thời gặm** xác trong 1 tick |

**Hệ quả nghiêm trọng nhất tại Pha 3 (Dị):** Nếu không có Luật Rễ Xuyên Thấu (Scar phá đồng pha — EVO-55 §3.5), Xung Điện Đồng Bộ sẽ biến mọi sự kiện hoảng loạn thành **Tuyệt Chủng Tức Thì**: Cell #1 ré → Cell #2 nghe ngay tick đó → Cell #2 ré → Cell #3 nghe ngay tick đó → ... → Toàn bộ bầy đàn nổ tung trong 1 tick. Scar là **chiếc phanh duy nhất** ngăn cản điều này, vì mỗi cá thể có lịch sử đau thương khác nhau → ngưỡng kích hoạt khác nhau → chuỗi Cascade bị gãy tại những điểm Scar cao.
