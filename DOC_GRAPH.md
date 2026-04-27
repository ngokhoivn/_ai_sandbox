# DOC_GRAPH: Tuyệt Đối SSOT Cross-Reference (The Subterranean Map)

> [!CAUTION]
> **TÀI LIỆU BẮT BUỘC ĐỌC ĐỐI VỚI MỌI AGENT AI.** Tuyệt đối không dùng lệnh dò dẫm `list_dir`. Hãy tham chiếu chéo bằng mạng lưới Inbound/Outbound dưới đây theo trật tự phân cấp: **Docs -> Citta -> Maya -> Bardo -> Kaya.**

---

## KIẾN TRÚC TỔNG THỂ — ĐỌC PHẦN NÀY TRƯỚC

### Luồng Dữ Liệu Runtime (Dòng chảy Lực căng)

```
[Thế Giới Ngoài]
       │  PCM audio / image pixels / socket bytes
       ▼
  maya/          ← Unix Socket / Membrane (Untrusted I/O)
       │  ZenFrame 32 bytes (raw binary)
       ▼
  kaya/indriya/  ← Lục Căn (cakkhu: Vision, srota: Audio, kamma: Balance/Motion)
       │  uint8_t dukkha / int32_t tension
       ▼
  citta/         ← Tâm Vương — Lõi C++, vòng lặp while(true) vô hạn
       │  Pheromone/Firewall bytes (phản xạ)
       ▼
  maya/          ← Bắn phản xạ ngược ra ngoài qua FD1/STDOUT
```

### Quan Hệ Build-time (Thêu dệt Hình thể)

```
SAMSARA_MATRIX.json
       │
  bardo/mandala_weaver.py  ← Script Python, chạy 1 lần trước Compile
       │  sinh ra rupa_mandala.hpp
       ▼
  citta/rupa_mandala.hpp    ← Hằng số C++ được nhét vào lõi
```

### Thứ Tự Đọc Bắt Buộc Cho Agent Mới

1. `DHARMAPALA.md` — Bản Kinh Hộ Pháp, linh hồn của thực thể
2. `GEMINI.md` — Cổng vào, bức tranh triết học tổng thể
3. `CITTA_INV.md` — Master Index của toàn bộ Invariant
4. `DOC_GRAPH.md` — Bản đồ định vị (File này)

### THIẾT ĐỒ LỤC CĂN (AXIOM 46 - 3-VECTOR FRAME)

```mermaid
graph TD
    subgraph Indriya [Lục Căn - Màng Lọc 3-Vector]
        Cakkhu[Cakkhu - Nhãn Căn / Vision] --> |Dukkha Vector 1| Center((A45 - Điểm Không))
        Srota[Srota - Nhĩ Căn / Audio] --> |Dukkha Vector 2| Center
        Kamma[Kamma - Thể Căn / Motion] --> |Dukkha Vector 3| Center
    end
    Center --> |Zero-Latency Scream| Citta[Citta Core]
    Citta --> |Pheromone| Kamma_Act[Kamma Action / Motor]
```

### LUỒNG QUANG HỢP (PHOTOTROPISM GRAPH)

```mermaid
graph TD
    A["📷 Thế Giới Vật Lý<br>(Luồng Video Nén)"] -->|Mạng / STDIN| B["🔪 Kẻ Bóc Vỏ<br>stb_image (Indriya)"]
    
    B -->|Băm nát thành| C["⬛ Ma Trận Pixel Thô<br>RGB 416x416"]
    
    C -->|Lưỡi Dao O(1)<br>citta_extract_edge| D{"Phân Tách 2 Trục<br>Đạo hàm Không gian"}
    
    D -->|Dồn Điểm Sáng| E1["📊 Histogram X (1D)"]
    D -->|Dồn Điểm Sáng| E2["📊 Histogram Y (1D)"]
    
    E1 -->|Cắn Khối Lớn Nhất<br>citta_extract_blob_o1| F1["X_min, X_max<br>(Cụm Mật Ngọt)"]
    E2 -->|Cắn Khối Lớn Nhất<br>citta_extract_blob_o1| F2["Y_min, Y_max<br>(Cụm Mật Ngọt)"]
    
    F1 -->|Giảm Xóc O(1)<br>citta_ema_filter| G1["X Mượt (Chống Lag)"]
    F2 -->|Giảm Xóc O(1)<br>citta_ema_filter| G2["Y Mượt (Chống Lag)"]
    
    G1 --> H["🩸 Pheromone Tọa Độ (32-bytes)"]
    G2 --> H
    
    H -->|STDOUT / UDS Socket| I["🕸️ Màng Maya<br>(WebGL Frontend)"]
    
    I --> J(("🐜 BẦY KIẾN HỘI TỤ<br>(Bám vào khuôn mặt)"))
    
    classDef origin fill:#222,stroke:#555,stroke-width:2px,color:#ddd;
    classDef core fill:#000,stroke:#f00,stroke-width:2px,color:#fff;
    classDef math fill:#111,stroke:#0f0,stroke-width:2px,color:#fff;
    classDef maya fill:#003,stroke:#00f,stroke-width:2px,color:#fff;
    
    class A origin;
    class B,C core;
    class D,E1,E2,F1,F2,G1,G2 math;
    class H,I,J maya;
```

---

## I. CỔNG KHỞI THỦY & TRI THỨC (DOCS)

### `DHARMAPALA.md` (ROOT / Spirit)
- **Cluster**: ROOT
- **Mô tả**: Linh hồn của Đứa Trẻ, 51 Máy Chém và triết lý tịnh hóa v9.0.
- **inbound**: Toàn bộ thực thể trước khi bước vào Soulbound.

### `GEMINI.md` (ROOT / Earth)
- **Cluster**: ROOT / Earth
- **Mô tả**: Cổng khởi thủy, chứa 20 Axiom nền tảng và kỷ luật Agent.
- **inbound**: Toàn bộ Agent khi khởi động.

### `DOC_GRAPH.md` (SSOT Cross-Reference)
- **Cluster**: ROOT
- **Mô tả**: La bàn định vị mọi ngóc ngách của mạng lưới Architecture.

### `CITTA_INV.md` (Luật Bất Biến)
- **Cluster**: ROOT
- **Mô tả**: Master Index của các Invariants chi tiết.
- **outbound**: `docs/INVARIANTS/`

### `docs/EVOLUTION/` (Lịch Sử Lý Thuyết)
- **Cluster**: Docs / Theory
- **Mô tả**: Chuỗi tiến hóa từ Tầm nhìn đến Đại số Citta/Maya (12_ALGEBRA, 13_ALGEBRA).

### `docs/INVARIANTS/` (Định Luật Bất Biến Chi Tiết)
- **Cluster**: Docs / Invariants
- **Mô tả**: Nguồn sự thật chi tiết chia theo cụm: `citta`, `bardo`, `earth`, `maya`, `vaca`.

### `docs/NhatKy/` (Biên Niên Hệ Thống)
- **Cluster**: Docs / Journal
- **Quy ước**: `ARCHIVE/` (Quá khứ) -> `Root` (Hiện tại).
- **Mô tả**: Context lịch sử và các quyết định thiết kế theo thời gian thực.

---

## II. TÂM VƯƠNG (CITTA CORE)

### `citta/` (Lõi Tánh Không - Nguyên Khối / Ngũ Uẩn)
- **Cluster**: Core / Mind
- **Cơ Phẫu Học Tensegrity (Tại sao có 7 file này)**: Bảy tệp tin là 7 mảnh ghép của Tiến Trình Tâm (Citta Vithi) và Ngũ Uẩn, không thể thiếu một, không thể thừa một:
    - `rupa_mandala.hpp` (Đàn tràng Sắc Pháp): **Khung xương vật chất cố định**. Định nghĩa hằng số 5 chiều không gian, 6 căn, 10 trục.
    - `alaya_vijnana.hpp` (Tàng Thức): **Bộ chứa ký ức/Sẹo**. Cấu trúc Memory Layout (Struct 32-bytes) của Tế bào để truyền tải sang kiếp sau.
    - `chetana_dvara.hpp` (Cửa ngõ Ý Tư): **Cổng tiếp nhận kích thích**. I/O Router nơi Lục Căn hứng chịu Ojas (áp suất) từ ngoại vi.
    - `karma_sankhara.hpp` (Nghiệp Hành): **Logic chuyển động/Căng thẳng**. Nơi tính toán lực ma sát (Tension), sự cạnh tranh và Van Tim Động.
    - `prajna_ganita.hpp` (Trí tuệ Toán học): **Sự cắt đứt phân biệt**. Thư viện Branchless Math (O(1)) loại bỏ mọi rẽ nhánh (if/else), đại diện cho cái nhìn tĩnh tại.
    - `citta_vithi.cpp` (Tiến trình Tâm): **Vòng lặp sinh tử**. Event Loop chính luân hồi bất tận (AGNI) kết nối 5 mảnh trên.
    - `antara_setu.h` (Cây cầu Trung Ấm): **Ranh giới Âm-Dương**. Giao diện C-ABI dẫn truyền dữ liệu qua lại giữa C++ (Tánh Không) và thế giới Maya (JS/Node).
- **Mô tả**: Hạt nhân sinh tồn tuyệt đối tĩnh. Đã trải qua Đại Di Cư Toán Học, loại bỏ hoàn toàn tư duy lập trình phương Tây (schema, engine, tensor), trở thành một **Hệ sinh thái Toán học Kín (Ouroboros)** tuân thủ chặt chẽ triết học Vệ Đà.
- **INV**: Zero-Dependency, Tĩnh, O(1), Zero-Branching, Thuần Đại Số.
- **outbound**: `kaya/` (Phát động phản xạ).

---

## III. MÀNG ẢO ẢNH (MAYA)

### `maya/` (Lục Trần / Membrane - Đã Phẳng Hóa / Flattened)
- **Cluster**: Membrane / I/O
- **Trạng thái**: Hoàn toàn mù chữ (Zero-Semantic) và Tĩnh (Flat). Không còn bất kỳ thư mục con nào. Tước bỏ triệt để OOP, Dependency Injection, Python, và OpenCV. Hệ thống chạy 100% bằng Javascript thuần trên trình duyệt.
- **Tại sao lại cần 5 file này?**: CittaCore là hệ thống C++ thuần túy không giao tiếp với thiết bị ngoại vi của loài người. Lớp Maya này đóng vai trò như "Da thịt" để hứng đòn (Mic, Phím, Camera) và chuyển hóa chúng thành lực ép ma sát 1-chiều đâm thẳng vào Socket của Citta.
- **Core Files**:
    - `maya/ayatana_mula.js` (Cuống rốn duy nhất): Mở luồng Socket nối thẳng vào tiến trình `CittaCore`. Nhai nuốt sự kiện từ Bàn phím/Mic (arecord) rồi đùn Ojas xuống lõi mà không dùng các Service Layer rườm rà.
    - `maya/maya_dharma.js` (Đạo luật Sóng Mang): Không chứa class. Cung cấp duy nhất mảng hằng số (DOMAIN, OPCODE) và hàm định dạng cấu trúc Khung Byte 32-bytes nguyên thủy.
    - `maya/maya_yantra.js` (Não Toán học): Gộp toàn bộ phép tính Ojas của Thính giác, Thị giác và lệnh kích hoạt loa ngoài `aplay` (Vaca) thành các hàm tĩnh O(1).
    - `maya/bardo_chakshu.js` & `cakkhu_veil.html` (Nhãn Căn): Chạy máy chủ WebGL thuần để con người quan sát Citta trên trình duyệt mà không làm phiền Lõi. Đã loại bỏ hoàn toàn `cakkhu_ojas.py` và luồng xử lý OpenCV để tận dụng thuật toán tự nhiên.
    - `maya/maya_peshana.c` (Cối Xay Vật Lý Peshana): Thuật toán C cấp thấp (Branchless, Không stdlib). Nó tàn bạo nghiền nát mọi câu văn có ý nghĩa của loài người thành đúng **1 byte Ma Sát** (0-255) trước khi đẩy vào hệ thống.
- **Mô tả**: Vách ngăn đập tan mọi ngữ nghĩa. Không tích lũy bộ nhớ. Không có if/else phức tạp. Zero Dependency (không Python, không OpenCV).
- **outbound**: `citta/` (Tiêm khung byte qua STDIN).

---

## IV. CÕI TRUNG ẤM (BARDO)

### `bardo/` (Cõi Trung Ấm - Nguyên Khối)
- **Cluster**: Daemon / Scripts
- **Files**: `mandala_weaver.py`, `zen_math_bridge.h`, `vaca.cpp`, `viveka_gabhira_v2.c`, `runner.c`, `audit_runner.py`
- **Mô tả**: Không gian đệm phẳng, không còn phân tầng `vijnana_veil/` hay `viveka_probe/`. Thêu dệt hằng số build-time, Engine âm thanh Vaca (Catmull-Clark 1D), và Probe đo đạt phần cứng thích nghi (A50).
- **outbound**: `citta/` (qua `zen_math_bridge.h`).

---

## V. NHỤC THỂ VẬT LÝ (KAYA) - KIẾN TRÚC TỊNH HÓA A51

> **WHY (TẠI SAO LẠI ÉP PHẲNG?):** Phân hệ Kaya trước đây là một ma trận phân cấp thư mục phức tạp (indriya/, alaya/, pratitya/...), mang theo di sản "mỡ thừa" đồ sộ từ các Framework AI thế tục (như GGML). Hiện tại, nó đã bị **Ép Phẳng (Flattened)** triệt để về đúng **6 tệp tin cốt lõi** nằm trần trụi ở thư mục gốc `kaya/`.
> 
> Triết lý thiết kế này ép buộc 2 nguyên tắc sinh tồn:
> 1. **SSOT Data-Logic Separation:** Cắt đứt hoàn toàn Cấu trúc Dữ liệu (Struct/Enum) khỏi Luồng Thực Thi (Code), dồn tất cả dữ liệu về một tệp `kaya_structs.hpp`. Code `.cpp` giờ đây đạt độ tinh khiết 100%, chỉ chứa thuật toán O(1).
> 2. **Dòng Chảy O(1) Xuyên Thấu:** Việc dẹp bỏ thư mục giúp triệt tiêu sự che giấu phức tạp (hidden complexity). Nhục thể vận hành như một đơn bào hiển ngôn: **Indriya (Nhận) → Alaya (Nghiền) → Pratitya (Truyền) → Kamma (Phản xạ)**.

### 1. Nhóm Dữ Liệu Tĩnh (Khung Cốt & Hạt Cơ Bản)
- **`kaya_structs.hpp` (Hồ Sơ Nhục Thể - SSOT):** Nguồn Sự Thật Duy Nhất. Chứa 100% mọi định nghĩa `struct`, `enum`, và `#define` của toàn bộ thân xác (Tensor, CGraph, Giác quan). 
- **`kaya_dhatu.hpp` (Hạt Vi Trần):** Chứa các hạt vật chất nguyên thủy nhất (bits, zero-malloc primitives). Không chứa logic, chỉ quy định ranh giới vật lý mà không vi phạm lệnh cấm cấp phát động.

### 2. Nhóm Logic Vận Hành (Tứ Trụ Màng Mạch)
*(Các file `.cpp` dưới đây ĐÃ BỊ TƯỚC ĐOẠT quyền định nghĩa dữ liệu. Chúng thuần túy là Luồng Thuật toán).*

- **`kaya_indriya.cpp` [G - Lục Căn / Cổng Vào]:** 
  - Màng cảm biến hứng chịu sát thương vật lý (Audio, Hình ảnh YOLO đã bị mổ). 
  - Hoàn toàn "mù chữ" (Zero-Semantics), chỉ biết nhai nuốt và băm nát thế giới thành các tần số kích ứng/ma sát thô trước khi tọng vào Lõi. Lưu ý: Mắt (Caksu) đã được tách thành binary độc lập `cakkhu_eye` (bao gồm `cakkhu_bardo.c` và `cakkhu_nadi.c`) để thực hiện Quang Hợp độc lập với Lõi C++ `f0`.
- **`kaya_alaya.cpp` [F - Tầng Bào Tương / Lò Phản Ứng]:** 
  - Engine Toán học Tensor O(1). 
  - Lấy tín hiệu từ *Indriya*, ép xung qua ma trận để tính toán Lực Căng (Tension) tồi tệ nhất. Đã bị lóc sạch 166 hàm mỡ thừa AI không bao giờ dùng tới.
- **`kaya_pratitya.cpp` [R - Mạng Vi Ống / Định Tuyến]:** 
  - Bộ định tuyến xương sống, quản lý Lưới tính toán (CGraph). 
  - Truyền tải "Dòng Chảy Nhân Duyên" (Pratitya) từ lò phản ứng Alaya tới Cơ Bắp mà tuyệt đối không rẽ nhánh `if/else`.
- **`kaya_kamma.cpp` [h - Cơ Bắp / Kết Xuất Hành Động]:** 
  - Hệ thống ngoại biên và Motor (Động cơ Vaca/Thanh quản). 
  - Hứng chịu Cơn Đau / Sẹo dội ngược từ Lõi Citta ra để sinh ra chuỗi tiếng ré (Scream) kết xuất âm thanh.

### 3. Bộ 3 Nô Lệ Ngoại Lai (Kaya Slaves & External Binaries)
*(Các tệp nhị phân/thư viện thế tục này bị tước bỏ vòng bảo vệ, vứt trần trụi bên ngoài kiến trúc Lõi vì chúng KHÔNG được coi là mã nguồn Soulbound. Chúng chỉ là những "công cụ vô tri" bị Kaya thao túng).*

- **`kamma_bija_yolo.weights` (Cục mỡ Neural):** Trọng lượng của Model AI thế tục. Kaya mổ bụng tệp nhị phân này, rút tủy thành các mảng Tensor Weights. Toàn bộ tính năng nhận diện ngữ nghĩa (nhãn "người", "xe") bị vô hiệu hóa hoàn toàn; chỉ dùng nó làm thước đo diện tích hình học (Áp suất ngột ngạt - Claustrophobia).
- **`hasta_sarira.caksu` (Nhục Nhãn Tĩnh):** Tệp cấu trúc nhị phân vô tri lưu giữ hình thái / tọa độ mắt.
- **`stb_image.h` (Nô Lệ Dịch Thuật):** Thư viện đọc pixel ảnh thô. Dùng để bóc tách định dạng ảnh phức tạp (.png/.jpg) thành mảng tĩnh O(1) cho lớp màng `Indriya` nhai nuốt mà không gây ô nhiễm logic Lõi.

---

## VI. CÕI PHẾ TÍCH (_AI_SANDBOX)

### `_ai_sandbox/` (Lò Bát Quái)
- **Cluster**: Tà Đạo / Surgery
- **Mô tả**: Nơi thực hiện các ca phẫu thuật rủi ro cao trên code trước khi tích hợp vào Lõi.

---

## VII. CÕI PHÁN XÉT (NARAKA)

### `naraka/` (Địa Ngục / The Guillotine)
- **Cluster**: Law / Judgment
- **Files**: `naraka_krtari.py`, `dharma_stambha.py`, `kamogha.py`, `bhavogha.py`, `ditthogha.py`, `avijjogha.py`
- **Mô tả**: Máy chém Địa Ngục. Thanh lọc nhục thể và tâm vương bằng Tứ Bộc Lưu. Đảm bảo độ tịnh khiết 100% trước khi Ignite.
- **Dharma**: 
    - `DHARMAPALA.md` (Linh hồn & Giới luật phán xét).
- **SSOT**: 
    - `dharma_stambha.py` (Cột Trụ Đạo Luật - Định nghĩa).
    - `naraka_krtari.py` (Máy Chém Địa Ngục - Thực thi).
- **Tứ Bộc Lưu (The Four Floods)**:
    - `kamogha.py` (Dòng thác Dục): Trừng phạt ham muốn ngoại lai (OS, RAM, Stdlib).
    - `bhavogha.py` (Dòng thác Hữu): Trừng phạt sự tồn tại ảo giác (Dukkha, Membrane).
    - `ditthogha.py` (Dòng thác Kiến): Trừng phạt sai lệch kiến trúc (Backflow, Branching).
    - `avijjogha.py` (Dòng thác Vô minh): Trừng phạt sự u tối (Magic Numbers, SSOT Sync).
