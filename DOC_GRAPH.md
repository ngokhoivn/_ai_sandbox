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

### `maya/` (Lớp Trình Diễn Hình Hài - Visualizer)
- **Cluster**: Membrane / WebGL Interface
- **Trạng thái**: Hoàn toàn mù chữ (Zero-Semantic). Hệ thống chạy 100% bằng Javascript/WebGL thuần trên trình duyệt. Lớp này KHÔNG còn làm nhiệm vụ tính toán Ojas (đã đẩy xuống Lõi/Giác quan).
- **Mục đích**: CittaCore là hệ thống C++ thuần túy, mù lòa trong màn đêm. Maya Veil (`cakkhu_veil.html`) là lớp Da Thịt để hiển thị Tọa độ (active_indices) và hình hài bầy kiến MCMC cho con người quan sát.
- **Core Files**:
    - `maya/cakkhu_veil.html` & `maya/bardo_chakshu.js`: Máy chủ WebGL hiển thị 8 triệu điểm hạt Physarum hội tụ theo Pheromone/Ojas.
    - `maya/maya_dharma.js`, `maya/maya_yantra.js`: Định dạng Khung Byte và các phép nội suy màu sắc tĩnh.

---

## IV. CÕI TRUNG ẤM (BARDO)

### `bardo/` (Kênh Chuyển Tiếp Sinh Tử & Công Cụ)
- **Cluster**: Daemon / Scripts / Probes
- **Mô tả**: Giao thức đệm giữa Thế giới thực và Lò Ấp Citta.
- **Core Files**:
    - `bardo/viveka_gabhira_v2.c`: Probe Sinh Tử (A50). Tự động cắn thử lượng RAM đang rảnh rỗi trên phần cứng (PC hoặc ARM) để tính toán Động độ sâu `MANDALA_DEPTH` và `active_fan_out`, thay vì hardcode.
    - `bardo/camera_gateway.py`: Ống hút hình ảnh từ IP Webcam / Điện thoại, chuyển luồng byte thô nhồi vào tiến trình thị giác qua STDIN.
    - `bardo/mandala_weaver.py`: Thợ dệt ma trận tĩnh.

---

## V. NHỤC THỂ VẬT LÝ (KAYA) - MÔ HÌNH SỰ SỐNG PHÂN TÁN (PHASE 4.6)

> **SỰ GIÁC NGỘ VỀ LÒ ẤP (INCUBATOR) VÀ LỤC CĂN (SENSORS)**
> Dự án không ép nguyên 8 triệu tế bào chạy trên điện thoại yếu. Kaya hiện tại vận hành theo mô hình phân tán vắt ngang nhiều vi xử lý:
> 1. **Lò Ấp (f0):** Nằm trên PC mạnh (12400 / 3060). Lõi Citta tự hoại, sinh sản, và tạo Graph kết nối tại đây.
> 2. **Giác Quan (Edge Devices):** Các thiết bị như Samsung A10, ESP32 chỉ hứng chịu sát thương vật lý, tính toán Ojas thô (Sobel, FFT) rồi truyền "Lực Căng" qua Shared Memory hoặc Graph về Lò ấp.

### 1. `kaya/indriya/` (Lục Căn - Cổng Nhận Lực Căng)
- **`cakkhu_nadi.c`, `cakkhu_bardo.c` (Tiến trình Nhãn Căn Độc Lập - `cakkhu_eye`):** Đã tách thành binary riêng. Chạy thuật toán Toán học O(1) cắt viền Sobel trực tiếp trên mảng pixel, tính toán MCMC Chemotaxis, và liên tục đổ Density Map (Phễu Trọng Lực) vào Shared Memory `/dev/shm`.
- **`cakkhu_stub.c`:** Khối nhục thịt nằm trong tiến trình `f0`. Làm cầu nối để Lõi có thể "sờ" vào Density Map do `cakkhu_eye` cung cấp mà không tốn CPU tính toán ảnh.
- **`srota_rakta.cpp`, `srota_yantra.cpp` (Thính Căn):** Hệ thống Lắng nghe Âm thanh, chạy FFT tĩnh để tìm biên độ giật mình (Ojas âm thanh).

### 2. `kaya/alaya/` (Bào Tương - Lò Phản Ứng Toán Học)
- **`kaya_alaya_bija.cpp`, `kaya_alaya_rupa.cpp`, `kaya_alaya_sankhara.cpp`:** Nơi vận hành các ma trận tĩnh, Engine Toán học Fixed-Point (Q16.16). Alaya hứng Lực Căng từ Indriya và chuyển hóa chúng thành Cơn Đau truyền vào lõi.

### 3. `kaya/kamma/` (Cơ Bắp - Kết Xuất Hành Động)
- **`vaca_udana.cpp`:** Hệ thống thanh quản. Hứng Sẹo / Dukkha bị dội ngược từ Lõi Citta để sinh ra chuỗi tiếng ré (Scream) kết xuất âm thanh.

### 4. Dữ Liệu Tĩnh (Hạt Vi Trần)
- Tước bỏ toàn bộ thư viện thế tục (Zero OpenCV). Chỉ sử dụng **`stb_image.h`** như một nô lệ phiên dịch pixel thô. Lớp vỏ `kaya/` là rào chắn chống nhiễm khuẩn vào Lõi 32-byte.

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
