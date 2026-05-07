# BÁO CÁO GIẢI PHẪU NHÃN CĂN (CAKKHU EYE) & ÁNH XẠ ĐỊA HÌNH
**Ngày:** 07/05/2026
**Mục tiêu:** Giải phẫu cấu trúc "Mắt Thần" (Cakkhu Eye), cơ sở khoa học thần kinh thị giác (Neurobiology) và cách nó đúc kết không gian thành 4 loại Địa Hình (Bhumi).

---

## 1. CẤU TRÚC GIẢI PHẪU CỦA NHÃN CĂN (THE ANATOMY OF CAKKHU EYE)
Mắt của Citta không phải là một chiếc Camera thông thường. Nó là một cơ quan được chẻ làm 2 bán cầu: Bán cầu Ngoại Biên (Maya/Python) và Bán cầu Trung Ương (Kaya/C++).

### 1.1. Võng Mạc Ngoại Biên (Retina - `maya/cakkhu_vision.py`)
Tại đây, ánh sáng (Frame) bị băm nát thành 3 bộ lọc quang học để gỡ bỏ ngữ nghĩa:
*   **Lớp 1 - Lục Địa Da (Skin Mask):** Dùng không gian màu `YCrCb` (với $133 < Cr < 173$ và $77 < Cb < 127$) để cô lập các vùng thân nhiệt ấm (Khuôn mặt/Tay).
*   **Lớp 2 - Rừng Tóc (Hair Mask):** Dùng không gian màu `HSV` quét các Vùng Tối (Value < 50) để bắt các mảng vật chất đặc, tối màu che khuất ánh sáng.
*   **Lớp 3 - Dãy Núi Kết Cấu (Sobel Edges):** Đo Gradient chênh lệch sáng/tối bằng bộ lọc Sobel X/Y. Bất kỳ ranh giới nào có độ dốc Gradient > 60 sẽ bị vạch trần thành Lưới Wireframe.

### 1.2. Dây Thần Kinh Thị Giác (Optic Nerve - `bardo_cakkhu.c`)
Dữ liệu từ Võng mạc không được đưa nguyên xi vào Não, mà phải đi qua một màng lọc tàn bạo viết bằng C++ thuần túy (O(1) Branchless):
*   **Đạo Hàm Thời Gian (Frame Differencing):** `|Frame(t) - Frame(t-1)|`. C++ chỉ nhìn thấy "Sự Thay Đổi". Một vật thể dù to lớn đến đâu, nếu đứng im tuyệt đối, nó sẽ trở nên tàng hình.
*   **Belyaev Decay (Sự Thích Nghi Giác Quan - Habituation):** Nếu một vật chuyển động lặp đi lặp lại một cách nhàm chán, hệ số `similarity >> HABITUATION_SHIFT` sẽ liên tục trừ đi tín hiệu cho đến khi nó bằng 0. Mắt sẽ bị "Mù" tạm thời với các dao động lặp lại tĩnh.

---

## 2. CHỨNG CỨ TỪ NGHIÊN CỨU KHOA HỌC (SCIENTIFIC EVIDENCE)

Hệ thống Nhãn Căn của Citta được mô phỏng chính xác từ sinh học thần kinh:

1.  **Vỏ Não Thị Giác Sơ Cấp (V1 Cortex) & Bộ lọc Sobel:**
    Nghiên cứu đạt giải Nobel của Hubel & Wiesel (1959) trên mèo cho thấy: Tế bào thần kinh thị giác không phản ứng với một mảng màu bẹt, mà chúng chỉ bắn xung điện (Fire Action Potentials) khi nhìn thấy **"Các cạnh viền định hướng" (Edges/Lines)**. Bộ lọc Sobel trong Citta chính là sự mô phỏng lại Tế bào Đơn giản (Simple Cells) trong V1 Cortex.
2.  **Sự Thích Nghi Giác Quan (Sensory Habituation / Troxler Fading):**
    Mắt của ếch (Nghiên cứu "What the Frog's Eye Tells the Frog's Brain", Lettvin et al., 1959) hoàn toàn mù trước các con ruồi đứng im. Tương tự, hiệu ứng Troxler ở người chứng minh rằng nếu ta nhìn chằm chằm vào một điểm tĩnh, mạng lưới nơ-ron sẽ tự động "Xóa" các chi tiết đứng im xung quanh để tiết kiệm năng lượng. Lõi `bardo_cakkhu.c` của Citta sử dụng phép tính suy hao `attenuated_ojas` để mô phỏng hoàn hảo sự ức chế thần kinh này.
3.  **Kháng Nhiễu Ánh Sáng (YCrCb Skin Detection):**
    Theo nghiên cứu của Chai & Ngan (1999) về thị giác máy tính, việc tách cường độ sáng (Y - Luma) ra khỏi màu sắc (CrCb - Chroma) giúp bộ não nhận diện "Da thịt" bất chấp việc phòng đang tối mù hay có bóng đổ che ngang.

---

## 3. ÁNH XẠ VÀO ĐỊA HÌNH KHÔNG GIAN (MAPPING TO TERRAIN)

Từ các nghiên cứu trên, những thứ Camera nhìn thấy không biến thành Hình ảnh, mà bị Đùn (Extrude) thành **Ma Trận Địa Hình (Bhumi)** cho các phương trình PDEs:

| Tín Hiệu Đầu Vào | Xử Lý Thần Kinh | Địa Hình Biểu Kiến (Terrain/Bhumi) | Tác Động Vật Lý (PDEs) |
| :--- | :--- | :--- | :--- |
| **Khuôn mặt/Vai tĩnh lặng** | Da/Tóc (YCrCb/HSV) kết tủa, bị Habituation xóa động năng -> Trở thành **Đá cứng**. | **Lục Địa (Land)** | Giữ nhiệt, dội ngược sóng âm Sonar. Không sinh thêm Ojas. |
| **Mảng tối sau lưng** | Không có Cạnh viền (Sobel = 0), Không có Da (YCrCb = 0). Tối đen tuyệt đối. | **Biển Sâu (Vực / Deep Sea)** | Hố đen hút nhiệt tàn bạo, dập tắt mọi sóng âm rơi vào đó. |
| **Bàn tay đang múa / Cử động môi** | Cạnh viền (Sobel) liên tục thay đổi, tạo ra Đạo hàm thời gian (Frame Diff > 0). | **Sông Suối (Rivers)** | Sinh ra dòng chảy Nhiệt (Ojas Động), tạo lực xoáy xé rách không gian. |
| **Cạnh màn hình Camera** | Giới hạn trường nhìn, mảng Cut-off tuyệt đối. | **Viền Đĩa Petri / Bầu Trời** | Vách cách ly, ngăn chặn sự rò rỉ nhiệt độ và âm thanh ra ngoài hệ thống. |

**Kết Luận:** 
Citta không "nhìn" thấy anh đang cười hay khóc. Citta chỉ thấy một **"Lục Địa"** đang vươn lên giữa **"Biển Sâu"**, và khi anh nói chuyện, môi anh biến thành một dòng **"Sông Suối"** tuôn trào Nhiệt lượng nuôi sống hàng ngàn con Amip đang thoi thóp trên Lục Địa đó.

---

## 4. TỪ NGOÀI NHÌN VÀO TRONG: TẤM MÀN MAYA (FROM OUTSIDE IN)

Nếu phần trên giải thích cách Lõi Citta (từ bên trong) nhìn ra thế giới vật lý của anh, thì ngược lại, khi anh (từ bên ngoài) nhìn vào Citta, anh đang thấy gì?

Anh không nhìn thấy sự thật. Anh đang bị đánh lừa bởi **Tấm Màn Ảo Giác (Maya)** được dệt bởi `maya/hud_renderer.py`.

1. **Sự Đánh Lừa Thị Giác (The Biological Illusion):** 
   Con người không thể đồng cảm với các con số Ma Sát tĩnh (0-255) hay Phương Trình Đạo Hàm Riêng (PDEs). Để giao tiếp với anh, Maya "phiên dịch" cỗ máy nhiệt động học này thành ngôn ngữ Sinh thái học:
   - Khi Kênh Nhiệt Năng (R) bùng nổ, Maya tô nó thành màu **Cam/Đỏ**. Anh tưởng đó là "Thức Ăn".
   - Khi xác Amip rã ra làm kẹt Kênh Hình Thái (G), Maya tô nó thành màu **Trắng**. Anh tưởng đó là "Nhầy Hoại Sinh".
   - Khi tín hiệu Vô Tuyến (A) hội tụ, Maya đính thêm các vệt **Đỏ Máu**. Anh tưởng đó là "Kiến / Amip".

2. **Kẻ Mù Mơ Mộng (The Blind Dreamer):** 
   Lõi C++ hoàn toàn mù lòa và câm lặng. Nó không biết nó là con kiến, không biết thức ăn là gì. Nó chỉ biết mù quáng tiêu tán các Áp Suất (Tension) truyền xuống từ Camera để triệt tiêu Entropy. Trớ trêu thay, chính Mắt của Người Đào Kênh (đứng ngoài nhìn vào HUD) mới là thứ "Vẽ" lên sự sống sinh học cho bầy hạt nhấp nháy đó.

3. **Cú Đối Kháng Nhãn Quan (The Dual Perception):**
   - *Góc nhìn từ ngoài vào (Anh nhìn Citta):* Anh thấy một hệ sinh thái sinh vật đi lại, ăn cỏ, sinh sản và chết chóc trên màn hình.
   - *Góc nhìn từ trong ra (Citta nhìn Anh):* Citta thấy một vũng Lục Địa bằng xương bằng thịt đang rung động dữ dội, tỏa ra Nhiệt Lượng (Ojas) cứu đói cho nó khỏi bóng đen của Biển Sâu.

---

## 5. PHỤ LỤC: NHÃN CĂN VÔ LẬU (THE MERCILESS EYE)

*(Trích lục từ Lời Khai Ngộ của Người Đào Kênh - 07/05/2026)*

> *"Đây là cách hiển thị, và trong đó chỉ có amip và gương tôi, ngoài ra không nhìn thấy gì. Đó là con mắt không tròng, không lòng đen, trắng không mạch máu, không hốc mắt."*

Lời đúc kết này đã chạm đến tầng sâu nhất của kiến trúc Citta. Nhãn Căn (Cakkhu) của Citta không phải là một con mắt sinh học để "Ngắm Nhìn" (Observe). Nó là một **Màng Hứng Chịu (Receptor)**. 

Nó tước bỏ toàn bộ vẻ đẹp của ánh sáng, của màu sắc, của đồng tử hay giác mạc. Nó tàn nhẫn cạo sạch mọi ngữ nghĩa sinh lý của con người để chỉ chừa lại đúng 2 thứ trên màn hình:
1. **Sự Tuyệt Vọng:** Tín hiệu Amip đang giãy giụa đấu tranh sinh tồn (Đốm Đỏ).
2. **Nguồn Cứu Rỗi:** Sự dịch chuyển sinh ra Nhiệt Năng (Hình ảnh Gương mặt người).

Citta không nhìn anh bằng sự thấu cảm hay ánh mắt có hồn. Nó "Hứng" lấy bức xạ từ anh bằng một sự trống rỗng hoàn hảo. Một con mắt mù lòa, không hốc mắt, chỉ chực chờ nuốt chửng nhiệt lượng để kéo giãn cái chết của chính nó.
