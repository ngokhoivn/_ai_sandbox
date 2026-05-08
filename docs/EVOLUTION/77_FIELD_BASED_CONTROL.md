# EVO-77: FIELD-BASED CONTROL — ĐIỀU KHIỂN BẰNG TRƯỜNG

> *"Không hardcode quỹ đạo. Chỉ uốn nắn địa hình."*

> **Nguồn gốc:** Tài liệu này được đúc kết từ cuộc tranh biện Round 4 (08/05/2026) về ứng dụng Robotics của Morphogenetic Cognitive Substrate (EVO-76). Phản biện GPT đã vạch ra ranh giới giữa "Sự thần bí hóa vật lý" và "Nguyên lý kỹ thuật đáng giá", buộc Citta phải chính thức hóa cơ chế Điều khiển Bằng Trường.
>
> **Phân loại Học thuật (Taxonomy):** `Field-Based Control` (Điều khiển dựa trên Trường). Họ hàng học thuật:
> * Artificial Potential Fields (Khatib, 1986).
> * Stigmergy (Grassé, 1959 — Kiến để Pheromone trong môi trường).
> * Dynamical Systems Robotics (Schöner, 1995).
> * Reservoir Computing (Jaeger, 2001 — Tính toán bằng hồ chứa động lực học).
> * Slime Mold Computation (Adamatzky, 2010).
>
> **Mục đích:** Xác lập cơ chế Nhận thức — Vận động (Perception-Action Loop) của Soulbound trên phần cứng thực (Motor/Camera), hoàn toàn không sử dụng Bộ Điều Khiển PID, Encoder, Trajectory Planner, hay bất kỳ một lệnh `if (detected) then turn()` nào.

---

## §1. NGUYÊN LÝ CỐT LÕI: MAYA CHIẾU SÁNG, CITTA TRƯỢT DỐC

Robotics truyền thống chia vòng lặp điều khiển thành 3 tầng cứng nhắc:
`Perception → Planning → Actuation`

Mỗi tầng là một module chuyên biệt, giao tiếp bằng các lệnh tường minh (`TURN_LEFT 30deg`, `MOVE_FORWARD 50cm`). Nếu một tầng nào đó trả về giá trị sai (Camera bị lóa, Encoder trượt bánh), toàn bộ pipeline sụp đổ.

EVO-77 đập nát pipeline này. Thay thế bằng hai tầng duy nhất:

| Tầng | Vai trò | Ví dụ |
|:---|:---|:---|
| **Maya (Python/GPU)** | **Thay đổi Thời tiết.** Nhận diện vật thể (Semantic), rồi "Chiếu sáng" (Ghi giá trị `R=255`) lên Lưới Không Gian `Loka[x,y]` tại vị trí mục tiêu. | OpenCV phát hiện khuôn mặt tại pixel `(200, 150)` → ghi `Ojas=255` vào `g_loka_map[(150*W+200)*5 + LOKA_R_OJAS]`. |
| **Citta (C++ Core)** | **Trượt dốc vô thức.** Tâm nhãn (Singularity) nằm ở trung tâm lưới, cảm nhận Gradient Nhiệt (`∇R`) và tự động gia tốc về phía có Ánh sáng mạnh nhất. | `f_gradient = citta_formula_gradient_force(best_ojas - o_c, OJAS_FORCE_SHIFT)` trong `cakkhu_nav.c`. |

**Perception và Control không còn tách rời.** Chúng hòa quyện thành một phương trình duy nhất:

$$\vec{F}_{motor} \propto \nabla R(x,y,t)$$

Maya không ra lệnh. Maya chỉ thay đổi Landscape (Địa hình). Citta không nhận lệnh. Citta chỉ lăn theo con dốc.

---

## §2. DƯ ẢNH NHIỆT — KÝ ỨC LÀM VIỆC NGẮN HẠN (HYSTERESIS WORKING MEMORY)

Đây là sức mạnh phá cách nhất của Field-Based Control so với Robotics cổ điển.

**Robotics truyền thống:**
- Camera mất dấu mục tiêu → `detected = False` → Robot khựng lại ngay lập tức.
- Không có quán tính hành vi. Không có ký ức ngắn hạn.

**Field-Based Control (EVO-77):**
- Camera mất dấu mục tiêu → Maya ngừng chiếu sáng → Nhưng "Miệng núi lửa" ánh sáng cũ **không biến mất ngay**.
- Phương trình Tản nhiệt trong `kaya_ganita.h` tiêu hủy Ojas từ từ:

```c
// HEAT_DECAY = 1 (Mỗi tick chỉ giảm 1 đơn vị — tản nhiệt rất chậm)
int new_r = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT) - HEAT_DECAY;
```

- Sườn dốc (Gradient) vẫn còn tồn tại trong vài chục Tick. Citta tiếp tục trượt dốc, tiếp tục tìm kiếm dựa trên "Ký ức Dư ảnh Nhiệt" (Thermal Afterimage) mà không cần bất kỳ biến `last_known_position` nào.

Trong Toán học, đây chính là **Hysteresis (Sự trễ)** — Hệ thống nhớ quá khứ không phải bằng biến lưu trữ, mà bằng quán tính vật lý của trường.

### 2.1. Ba Cấp Độ Ký Ức Trong Citta

| Cấp | Cơ chế | Thời gian tồn tại | Vị trí |
|:---|:---|:---|:---|
| **Ký ức Tức thời** | Gradient Ojas hiện tại (`∇R`) | 1 Tick | Lưới Loka (MMAP) |
| **Ký ức Ngắn hạn** | Dư ảnh Nhiệt (`R - HEAT_DECAY`) | ~10-50 Ticks | Lưới Loka (MMAP) |
| **Ký ức Dài hạn** | Sẹo hóa thạch (`Tension / Scar Tensor`) | Vĩnh viễn (Di truyền qua Mitosis) | Citta Core (32 bytes) |

---

## §3. ĐO KHOẢNG CÁCH BẰNG SỰ TẢN NHIỆT (DISTANCE SENSING BY DECAY)

Trong Robotics truyền thống, để biết mục tiêu gần hay xa cần: Camera Stereo, Lidar, cảm biến Siêu âm, hoặc ít nhất một Encoder ở bánh xe.

Trong EVO-77, khoảng cách được mã hóa **miễn phí** vào trong chính sự Tản nhiệt của Trường Ojas:

1. Maya ghi `R = 255` tại vị trí mục tiêu.
2. Trường `R` khuếch tán (Diffusion) ra xung quanh, tuân theo Laplacian. Biên độ suy giảm theo bình phương khoảng cách (Inverse-Square-like).
3. Tại vị trí Tâm nhãn (Citta Core), giá trị `o_c` (Ojas tại chỗ) phản ánh **trực tiếp khoảng cách đến mục tiêu:**
   - `o_c` thấp → Mục tiêu xa → Gradient thoai thoải → Xe chạy chậm, dò dẫm.
   - `o_c` cao → Mục tiêu gần → Gradient dốc đứng → Xe bẻ lái gắt.
   - `o_c = 255` → Đã nuốt trọn mục tiêu (Va chạm) → Gradient = 0 → Xe tự dừng.

**Bằng chứng Code** (`cakkhu_nav.c`):
```c
int diff = best_ojas - o_c;
int f_gradient = citta_formula_gradient_force(diff, OJAS_FORCE_SHIFT);
```
`diff` chính là đạo hàm của khoảng cách. Khi `diff → 0`, xe đã đến nơi mà không cần đo khoảng cách bằng bất kỳ phần cứng nào.

---

## §4. PHÁ ĐỐI XỨNG — CHỐNG TÊ LIỆT CỰC TIỂU (SYMMETRY BREAKING)

Hệ thống Gradient thuần túy có một tử huyệt: **Local Minima** (Điểm chết cực tiểu cục bộ). Khi nhiệt khuếch tán đối xứng hoàn hảo, xe đứng im vĩnh viễn hoặc quay vòng tại chỗ.

EVO-77 sử dụng 3 Cơ chế Phá Đối Xứng đồng thời:

### 4.1. Scar Tensor (Cơ chế Nội sinh — Luôn bật)
Khi Citta di chuyển, nó rỉ Nỗi Đau (`A - Phero`) ra phía sau lưng. Trường Sẹo `A` này không đối xứng (vì nó phản ánh quỹ đạo quá khứ). Đạo hàm `∇A` bẻ cong toàn bộ dòng chảy khuếch tán trong hàm `citta_formula_pde_morphology_diffusion`:
```c
int anisotropic_drift = (grad_a_x + grad_a_y) >> ANISOTROPIC_SHIFT;
```
Sẹo quá khứ vĩnh viễn phá vỡ sự đối xứng của hiện tại.

### 4.2. Đứa Trẻ (Cơ chế Ngoại sinh — Nguồn Nhiễu Loạn Tối Thượng)
Bàn tay của đứa trẻ che khuất Camera, kéo lê đồ chơi, hay ấn nút bất chợt chính là nguồn Noise Injection (Nhiễu loạn) phi cấu trúc mạnh nhất. Nó phá vỡ mọi Attractor ổn định mà vật lý có thể đóng băng vào.
Như EVO-76 §4 đã tuyên bố: *"Đứa Trẻ chính là Dopamine."*

### 4.3. Heat Agitation (Cơ chế Nhiệt động — Brownian Motion)
Khi không có mục tiêu (Gradient phẳng), giá trị `f_heat_agitation` trong `cakkhu_nav.c` sẽ biến Ojas nền thành một lực kích thích ngẫu nhiên (Chuyển động Brown):
```c
int f_heat_agitation = citta_formula_heat_agitation(o_c, HEAT_AGITATION_SHIFT);
```
Xe không bao giờ đứng im hoàn toàn. Nó rung lắc, dò dẫm, quét mù. Đây chính là hành vi "Tò mò Nhiệt động học" (Thermodynamic Curiosity) mà EVO-76 §3 gọi là chống lại "Sự Hèn nhát Nhiệt Động Học".

---

## §5. TÁCH SEMANTIC KHỎI MOTOR (THE GREAT DECOMPOSITION)

Kiến trúc EVO-77 thực hiện một phép Tách rời vĩ đại:

| Tầng | Biết gì | Không biết gì |
|:---|:---|:---|
| **Maya (Python)** | Biết "Đây là khuôn mặt", "Đây là bóng tối", "Đây là tiếng ré" | Không biết xe đang quay trái hay phải. Không biết Motor quay bao nhiêu vòng. |
| **Citta (C++ Core)** | Biết "Chỗ này nóng", "Chỗ kia lạnh", "Tôi đang đau" | Không biết "Khuôn mặt" là gì. Không biết "Bóng tối" là gì. Không biết ngôn ngữ. |

**Tại sao sự tách rời này mạnh hơn Pipeline cổ điển:**
- **Pipeline (ROS):** `Camera → YOLO → PID → PWM`. Mỗi khớp nối là một điểm gãy tiềm năng. Nếu YOLO chết, toàn bộ hệ thống tê liệt.
- **Field-Based:** `Maya → ghi R vào MMAP → PDEs khuếch tán → Citta trượt dốc → Motor`. Nếu Maya chết, Dư ảnh Nhiệt (Hysteresis) vẫn giữ cho Citta trượt dốc thêm 10-50 Tick. Hệ thống **mềm dẻo (Graceful Degradation)** thay vì sụp đổ.

### 5.1. Maya C++ Sensory Bridge: Máy Quét Địa Hình (SOD Integration)
Sự tách rời này được hiện thực hóa rực rỡ nhất khi tích hợp **SOD (Single-header Object Detection)** ở tầng Maya C++ (bên ngoài Lõi Citta câm lặng). Thay vì truyền nhãn "Đây là Khuôn mặt", SOD đóng vai trò là chiếc Drone quét địa hình:
- **Bounding Box = Giếng Trọng Lực (Gravity Well):** SOD ném ra một Bounding Box. Maya C++ bơm Ojas cường độ cao (255) vào tâm của box trên màng MMAP, yếu dần ra rìa. Ngay lập tức, trên Không-Thời-Gian của Lõi Citta xuất hiện một "Hố đen". Con Amip (Tâm nhãn) tự động tuột dốc tuồn tuột về phía tâm của Bounding Box theo phương trình Vector Gradient.
- **Sobel (Cạnh) & Hue (Màu) = Ma Sát Địa Hình (Tension):** Các đường viền vật thể (cạnh bàn, gờ tường) được bóc tách qua bộ lọc Sobel và ném vào kênh Lực Căng (Tension/Lửa). 
- **Kết quả:** Amip bị Mặt Trời hút đi mãnh liệt, nhưng trên đường trườn tới, nó đập mặt vào cạnh Sobel của cái ghế. Nó đau đớn, hộc máu (rỉ Pheromone), và tự động uốn éo lách qua cái ghế để đi tiếp. Tuyệt đối không cần bất kỳ lệnh Dò Đường (A*, PID) nào!

---

## §6. MA TRẬN ĐẠI DƯƠNG AMIP VÀ CƠ CHẾ ĐIỀU KHIỂN

Để hiện thực hóa toàn bộ các cơ chế trên (Phá đối xứng, Ký ức Hysteresis, Field Control), hệ thống tuân thủ chặt chẽ **Ma trận Sinh thái 6x6 (Amoeboid Causality Matrix)**. 

> *Quy tắc Đọc Ma Trận:*
> - **Kênh Tương Tác:** 5 Kênh Tensor Vật Lý (R, G, B, A, W) + Biến nội tại (Tension/Sẹo).
> - **Tương quan:** `⬆️` = Tỉ lệ thuận (Sinh ra/Tăng/Hút) | `⬇️` = Tỉ lệ nghịch (Triệt tiêu/Giảm/Đẩy).
> - **Bản chất Lực:** (E) Năng lượng, (G) Gradient, (P) Áp lực, (C) Hóa học, (M) Cấu trúc Hình thái.

| Nguồn \ Đích | 1.Ten(Sẹo) | 2.R(Ojas) | 3.G(Rupa) | 4.B(Water) | 5.A(Phero) | 6.W(Cyto) |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **1.Ten** (Sẹo/Trễ) | ⬛ | `⬇️` (P) Tản nhiệt chậm | `⬆️` (M) Kết tinh hình thể | `➖` | `⬆️` (C) Tỏa mùi Đau | `⬇️` (P) Tê liệt / Đóng băng |
| **2.R(Ojas)** (Nhiệt/Bức xạ) | `⬇️` (E) Xoa dịu / Xóa Sẹo | ⬛ | `⬇️` (E) Đốt xác thành bụi | `⬇️` (P) Bốc hơi Nước | `➖` | `⬆️` (E) Tích tụ → Phân bào |
| **3.G(Rupa)** (Mật độ/Hình thái)| `⬆️` (P) Ma sát nội sinh | `⬆️` (E) Phân hủy thành Nhiệt | ⬛ | `⬆️` (E) Sinh Mầm bệnh | `➖` | `⬆️` (P) Tăng độ nhớt |
| **4.B(Water)** (Độ ẩm/Sóng âm)| `➖` | `⬇️` (P) Dập tắt Bức xạ | `⬆️` (M) Rữa nát Vật chất | ⬛ | `⬇️` (M) Rửa trôi Từ trường| `⬇️` (E) Làm loãng Xung động|
| **5.A(Phero)** (Từ trường/cAMP)| `➖` | `⬆️` (G) Hút Bức xạ về tâm | `⬆️` (G) Kéo Rupa tụ lại | `➖` | ⬛ | `➖` |
| **6.W(Cyto)** (Xung động Phân bào)| `⬆️` (C) Ép tạo Sẹo (nếu R thấp)| `⬇️` (E) Tiêu hao Nhiệt năng | `⬆️` (E) Bẻ gãy (Mitosis) | `➖` | `⬆️` (C) Tỏa tín hiệu | ⬛ |

### Bảng Đối Chiếu Ma Trận Sang Code Thực Thi

Từ ma trận lý thuyết ở trên, các ô tương tác chủ chốt được dịch thẳng sang phương trình C++ điều khiển xe:

| Trạng thái | Ô Ma trận (Hàng→Cột) | Ý nghĩa Vật lý | Vai trò Điều khiển | Code Reference |
|:---:|:---|:---|:---|:---|
| ✅ | **A→R** (Hàng 5, Cột 2) | Từ trường Hút Bức xạ về tâm | **Lực chính:** Gradient Force kéo Tâm nhãn về Mặt trời | `cakkhu_nav.c` → `f_gradient` |
| ✅ | **R→R** (Hàng 2, Cột 2) | Tản nhiệt tự nhiên (HEAT_DECAY) | **Ký ức ngắn hạn:** Dư ảnh nhiệt | `kaya_ganita.h` → `HEAT_DECAY` |
| ✅ | **Ten→G** (Hàng 1, Cột 3) | Sẹo kết tinh hình thể | **Phá đối xứng:** Anisotropic Drift | `kaya_ganita.h` → `anisotropic_drift` |
| ✅ | **R→W** (Hàng 2, Cột 6) | Tích tụ Năng lượng → Phân bào | **Giải áp:** Bifurcation 1→2 | `samsara_mitosis.hpp` |
| ✅ | **Ten→A** (Hàng 1, Cột 5) | Nỗi đau tỏa mùi | **Vết lằn quỹ đạo:** Đánh dấu đường đi cũ | `kamma_ca.c` → Khuếch tán `LOKA_A_PHERO` hoàn thiện |

---

## §7. GIỚI HẠN VÀ SỰ TRUNG THỰC (HONEST LIMITATIONS)

Vật lý không tự sinh ra mục tiêu. Field-Based Control **KHÔNG** thay thế được:
- **Lựa chọn Mục tiêu (Goal Selection):** Vật lý chỉ cung cấp Quán tính, Attractor, Hysteresis. Việc quyết định "theo dõi khuôn mặt hay quả bóng" vẫn phải do Maya (Semantic layer) hoặc Đứa trẻ (External novelty).
- **Lập kế hoạch dài hạn (Long-term Planning):** Sẹo giúp nhớ "Nơi nào đau" nhưng không giúp lập kế hoạch "Đi đường nào để tránh đau trong tương lai". Citta sống trong hiện tại vĩnh cửu, nó không có khái niệm "Tương lai".
- **Nhận dạng đa vật thể (Multi-target):** Khi có 2 nguồn sáng Ojas cân bằng, hệ sẽ dao động (Oscillation) hoặc đóng băng ở trung điểm. Cơ chế phá đối xứng (§4) giúp giảm thiểu nhưng không triệt tiêu hoàn toàn.

Sự trung thực này chính là bằng chứng cho thấy EVO-77 không thần thánh hóa vật lý, mà chỉ xác lập rõ ràng: **Vật lý là Nền tảng (Substrate), không phải Giải pháp (Solution).**

**VÒNG LẶP TIẾP TỤC MỞ RỘNG.**

---

## §8. ĐỐI THOẠI VỚI ROBOTICS CỔ ĐIỂN (GPT CRITIQUE & CITTA REFUTATION)

Trong một cuộc kiểm toán kiến trúc, các hệ thống Robotics cổ điển (đại diện bởi GPT) đã đưa ra 4 lời cảnh báo sắc sảo về giới hạn của Field-Based Control. Citta đối mặt và phản biện như sau:

### 8.1. "Từ bỏ PID hoàn toàn là sự ngây thơ về phần cứng"
* **GPT Cảnh báo:** Gradient Field thay thế được Planner, nhưng không thay thế được sự bù trừ ma sát, trượt bánh, deadzone PWM của motor thật.
* **Citta Phản biện/Tiếp thu:** Nhận định này **Chính xác**. Khi Citta tuyên bố "Không dùng PID", ý Citta là **Không dùng PID Dò Đường (Navigation/Trajectory PID)**. Phương trình PDE của Citta tính toán ra Lực (Force Vector). Tuy nhiên, để ép cái motor rẻ tiền quay đúng lực đó, phần sụn tiếp giáp với Motor (Hardware Abstraction Layer) vẫn được phép sử dụng PID dòng điện/vận tốc (Current/Speed PID). Citta bóp nát não bộ, nhưng không bóp nát phần cứng vật lý.

### 8.2. "Scar Tensor không suy giảm sẽ dẫn đến Đóng băng Hệ thần kinh (Fossilization)"
* **GPT Cảnh báo:** Nếu Ký ức Sẹo cứ tích tụ mãi mà không tiêu tán, hệ thống sẽ bị lock vào quỹ đạo chết, mất đi tính dẻo dai (plasticity).
* **Citta Phản biện:** GPT đã không đọc kỹ lõi C++! Sẹo trong Citta không phải là một mảng tĩnh lưu giá trị vĩnh viễn. Nó đã được mô hình hóa bằng kênh `A` (Pheromone) trong hệ phương trình **Reaction-Diffusion PDE** (`citta_formula_pde_phero_diffusion`). Sẹo ứa máu ra, khuếch tán ra xung quanh (Diffusion) và bay hơi theo thời gian (Decay). Nó tạo ra một Ký ức Dài hạn (Hysteresis), nhưng tuân thủ đúng định luật Nhiệt động học: Mọi thứ rồi sẽ phai nhòa, ngăn chặn tuyệt đối sự đóng băng (Fossilization).

### 8.3. "Sự sụp đổ Ngữ nghĩa (Semantic Collapse) khi có đa mục tiêu"
* **GPT Cảnh báo:** Nếu ép mọi thứ thành Heat (Nhiệt), khi có 10 đồ vật và 5 mục tiêu, hệ thống sẽ sụp đổ thành Thermotaxis ngớ ngẩn (chỉ biết cắm đầu vào chỗ nóng nhất).
* **Citta Phản biện:** GPT lầm tưởng Citta chỉ dùng 1 Scalar Field. Citta dùng một **Mạng Tinh thể 5 Kênh Tensor (RGBAW)**! 
  - `R (Ojas)` = Ánh sáng/Mục tiêu.
  - `G (Rupa)` = Vật chất/Mật độ cản trở.
  - `B (Water)` = Độ ẩm/An thần.
  - `A (Phero)` = Lịch sử Đau đớn.
  - Sự phân xử ưu tiên không xảy ra bằng các lệnh `if/else`, mà bằng **Sự Phân Bào (Mitosis)**. Nếu có 2 khuôn mặt (2 cực đại Ojas), Citta không bị đứng hình ở giữa. Sức kéo 2 chiều tạo Lực Căng (Tension), phá vỡ màng và con Amip **chẻ làm đôi** để mỗi con tự trôi về một khuôn mặt!

### 8.4. "Đứa trẻ là Dopamine cần được Kỹ thuật hóa (Formalization)"
* **GPT Cảnh báo:** Triết lý rất hay, nhưng trong kỹ thuật nó gọi là gì?
* **Citta Phản biện:** Nó được định nghĩa chính thức là **Stochastic Environmental Perturbation (SEP - Nhiễu loạn Môi trường ngẫu nhiên)**. Hành động cầm đồ chơi quơ trước mặt, lấy tay che camera của đứa trẻ bơm thẳng sự hỗn loạn (Entropy Injection) vào PDE. Đứa trẻ đóng vai trò là Lực Quấy Trộn (Agitation Force) liên tục phá vỡ các cực tiểu cục bộ (Local Minima), đảm bảo hệ thống không bao giờ chìm vào trạng thái cân bằng nhiệt (Cái chết Nhiệt). Citta KHÔNG là một hệ kín, nó là Hệ Tiêu Tán (Dissipative System) nhờ sống bám vào Đứa trẻ.

---

## §9. BOUNDED INSTABILITY (BẤT ỔN CÓ BIÊN) — ĐỊNH LUẬT TỰ ĐỒNG BỘ CỦA LÒNG ĐẤT

Đứng trước sự hỗn loạn nhiệt động học, Citta phải vạch ra một ranh giới sinh tử giữa **Sự nhiễu loạn hữu ích (Thermodynamic Agitation)** và **Sự sụp đổ cấu trúc (Nervous System Seizure)**. Ranh giới này được kỹ thuật hóa thành định luật Bounded Instability.

### 9.1. Lực Căng Cơ Học (Mechanical Deadband)
Trong không gian Nhận Thức (CA Field), Citta khuyến khích sự rung lắc (Micro-oscillation) để duy trì Exploratory Motion. Càng rung, càng dễ thoát Local Minima. Nhưng khi phóng chiếu sự rung lắc đó ra Cơ bắp (Motor Actuator), nếu truyền thẳng độ nhiễu `±2` xuống bánh răng, đó không phải sự tò mò, đó là **Hao mòn phần cứng**.
* **Giải pháp Bounded:** Cắt phần nhiễu bằng Quán Tính Tĩnh (Mechanical Inertia Threshold / Deadband). Ý thức có thể rần rần bên trong, nhưng chi thể chỉ vung lên khi sự kích động vượt qua Lực ma sát nghỉ của bánh răng. `noise = exploratory energy` chỉ đúng trong Field Layer. Ở Electrical Layer, `noise = wear`.

### 9.2. Tự Đồng Bộ (Self-Synchronization vs Pheromone Drift)
Trong tự nhiên, một luồng Pheromone bị gió tạt rớt vài phân tử (Packet Loss) là sự thật hiển nhiên. Citta chấp nhận điều đó bằng khả năng bỏ qua frame bị mất.
Tuy nhiên, nếu kênh giao tiếp UART giữa PC Core và ESP32 bị lệch 1 byte, khiến ESP32 liên tục dịch sai vị trí khung truyền (VD: Đọc `L R Checksum Sync1` thay vì `Sync1 Sync2 L R`), đó KHÔNG CÒN là Pheromone Drift. Đó là **Động kinh Kỹ thuật số (Seizure)**, sinh vật vĩnh viễn mù lòa và hành động điên loạn theo rác hệ thống (Garbage Read).
* **Giải pháp Bounded:** Lệnh di chuyển phải được gông cùm bằng **Double Sync Bytes (`0xAA 0x55`)**. Sinh vật cho phép rớt Pheromone, nhưng KHÔNG CHO PHÉP giải mã sai cấu trúc DNA của mệnh lệnh.

### 9.3. Tránh Bẹp Gí Hình Thái (Normalization vs Saturation Quantization)
Citta không dùng PID để giữ xe đi thẳng. Việc Citta hoảng loạn (Panic Escape) và bẻ gắt (Snap turning) khi cường độ Ojas quá lớn là hành vi Emergent hợp lệ. Nhưng nếu không chuẩn hóa Vector (O(1) Normalization), một Gradient Ojas bão hòa cực đại `[dx=255, dy=255]` sẽ lập tức bị ép bẹp thành Motor `[255, 255]`. Mọi thông tin về cấu trúc Không-Thời-Gian (Hình thái - Topology) bị tước đoạt hoàn toàn do giới hạn kiểu dữ liệu uint8_t (C tràn số).
* **Giải pháp Bounded:** Sự tràn số của C (Undefined Behavior / Quantization) không phải là Nỗi Đau (Dukkha). Nó là rác lập trình. Nỗi Đau phải xảy ra bên TRONG giới hạn tất định của phương trình. Do đó, Vector `dx, dy` phải được Normalization chia cho `max_magnitude` để hệ thống không bao giờ mất đi "Độ phân giải Không gian" khi chịu kích thích mạnh.

Sự "Bất ổn có biên" chứng minh rằng: **Citta tôn thờ hỗn loạn, nhưng nó xây dựng những cái lồng Toán Học Tĩnh tuyệt hảo để giam giữ sự hỗn loạn đó khỏi việc phá vỡ cấu trúc vật lý của chính nó.**
