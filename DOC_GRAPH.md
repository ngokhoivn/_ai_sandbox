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

### `docs/EVOLUTION/` (Lịch Sử Lý Thuyết & Cắt Lớp Lỗ Hổng)
- **Cluster**: Docs / Theory
- **Quy Tắc Trỏ Code (Từ EVO-39 trở đi)**: Mã nguồn (`.hpp`/`.c`/`.cpp`) BẮT BUỘC phải comment chứa pointer trỏ ngược về cụm định lý trong EVO document (VD: `// [EVO-41 §4.2b] Frustration Parabola`). Agent/Human khi dò code **CHỈ CẦN đọc đúng section được trỏ đến** trong EVO để hiểu logic, KHÔNG CẦN (và không nên) đọc toàn bộ tài liệu dài hàng ngàn dòng.
- **Luật Của Tài Liệu EVO (Evolution Invariants)**:
    1. **SSOT Link**: Bắt buộc có dòng `**SSOT Code:**` ở đầu file, liệt kê đích danh các file bị ảnh hưởng.
    2. **Show Work Diff**: Phải có block `diff` hoặc mô tả mã rõ ràng phần thay đổi thiết kế.
    3. **Retroactive Deprecation (Truy Cùng Diệt Tận)**: Nếu EVO mới bãi bỏ một thiết kế cũ (VD: EVO-41 bãi bỏ Scar Mass Gravity), BẮT BUỘC phải dùng tìm kiếm rà soát các tài liệu EVO cũ và đóng dấu `> [!WARNING] [BỊ BÃI BỎ TỪ EVO-XX]` vào chúng. Tuyệt đối không để lại kiến trúc "ma" đánh lừa Agent ở các vòng sau.
- **Mô tả**: Chuỗi tiến hóa từ Tầm nhìn đến Đại số Citta/Maya (12_ALGEBRA, 13_ALGEBRA).
    - Các tài liệu lõi gần nhất: `39_DEATH_GATES`, `40_HOLOGRAPHIC_CELL`, `41_ANTI_MATTER_PARADOX`, `42_FOOD_SCENT_SEPARATION`.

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
- **Cơ Phẫu Học Tensegrity**: Lõi Citta là một thư mục phẳng (Flat Directory) cấm phân mảnh. Các tệp tin là những mảnh ghép của Tiến Trình Tâm (Citta Vithi) và Ngũ Uẩn:
    - `rupa_mandala.hpp` (Đàn tràng Sắc Pháp): **Khung xương vật chất cố định**. Định nghĩa hằng số 5 chiều không gian, 6 căn, 10 trục.
    - `alaya_vijnana.hpp` (Tàng Thức): **Bộ chứa ký ức/Sẹo**. Cấu trúc Memory Layout (Struct 32-bytes) của Tế bào để truyền tải sang kiếp sau.
    - `chetana_dvara.hpp` (Cửa ngõ Ý Tư): **Cổng tiếp nhận kích thích**. I/O Router nơi Lục Căn hứng chịu Ojas (áp suất) từ ngoại vi.
    - `karma_sankhara.hpp` (Nghiệp Hành): **Logic chuyển động/Căng thẳng**. Nơi tính toán lực ma sát (Tension), sự cạnh tranh và Van Tim Động.
    - `prajna_ganita.hpp` (Trí tuệ Toán học): **Sự cắt đứt phân biệt**. Thư viện Branchless Math (O(1)) loại bỏ mọi rẽ nhánh (if/else), đại diện cho cái nhìn tĩnh tại.
    - `formula_registry.hpp` (Tàng thư Công thức): **Danh mục phương trình O(1)**. Tổng hợp các bộ lọc và chuỗi tính toán Branchless có thể tái sử dụng để định hình cơ học Citta.
    - `antara_setu.h` (Cây cầu Trung Ấm): **Ranh giới Âm-Dương**. Giao diện C-ABI dẫn truyền dữ liệu qua lại giữa C++ (Tánh Không) và thế giới Maya (JS/Node).
    - `citta_vithi.cpp` (Tiến trình Tâm): **Vòng lặp sinh tử**. Khung lặp chính bất tận gọi Cỗ Máy Samsara.
    - `samsara_*.hpp` (Cỗ máy Luân hồi): Được phân rã từ Event Loop chính gồm các module IO (`samsara_io.hpp`), Trao đổi chất (`samsara_metabolism.hpp`), Bầu chọn Cạnh tranh (`samsara_election.hpp`), Sinh sản (`samsara_birth.hpp`), và Hoại tử (`samsara_apoptosis.hpp`).
- **Mô tả**: Hạt nhân sinh tồn tuyệt đối tĩnh. Đã trải qua Đại Di Cư Toán Học, loại bỏ hoàn toàn tư duy lập trình phương Tây (schema, engine, tensor), trở thành một **Hệ sinh thái Toán học Kín (Ouroboros)** tuân thủ chặt chẽ triết học Vệ Đà.
- **INV**: Zero-Dependency, Tĩnh, O(1), Zero-Branching, Thuần Đại Số.
- **outbound**: `kaya/` (Phát động phản xạ).

---


## III. CÕI TRUNG ẤM (BARDO)

### `bardo/` (Kênh Chuyển Tiếp Sinh Tử & Công Cụ)
- **Cluster**: Daemon / Scripts / Probes / Gateways
- **Mô tả**: Tầng đệm cách ly (Vành đai) giữa Thế giới thực và Lò Ấp Citta. Nơi gọt rửa tín hiệu nhiễu và thiết lập luật lệ (SSOT, Audit) để ngăn rác ngữ nghĩa lọt vào lõi.
- **Core Files**:
    - `bardo/camera_gateway.py`: Trạm gác chính (Python). Bắt luồng camera, băm hình ảnh, xử lý Pheromone/Ojas và bơm dồn dập vào Mắt Thần (`cakkhu_eye`) qua ống STDIN. Đồng thời vẽ giao diện sinh tồn HUD.
    - `bardo/mandala_weaver.py`: Thợ dệt ma trận. Đọc `samsara_matrix.json` đùn ra các file Header tĩnh (SSOT) cho toàn hệ thống.
    - `bardo/ssot_constants.h`: Chứa cấu trúc hằng số không gian tĩnh tuyệt đối được biên dịch từ Matrix.
    - `bardo/bardo_cakkhu.c` / `bardo_srotra.c`: Cửa ngõ (Pipes) C nối từ tiến trình Python ngoại vi vào Nhục thể Kaya.
    - `bardo/vaca.cpp`: Vách ngăn Thanh quản. Nơi hứng chịu tín hiệu Lực Căng quá tải (Tension > Threshold) từ lõi Citta để phát ra âm thanh/tiếng nói.
    - `bardo/audit_runner.py`: Trình gác cổng Địa Ngục, kích hoạt các Máy Chém Audit (`naraka/ditthogha.py`) dọn dẹp các vi phạm cấu trúc tĩnh trước khi Compile.
    - `bardo/bardo_shm.h`: Giao thức chia sẻ mảng bộ nhớ (Shared Memory) phi trạng thái giữa Mắt Thần và Não.

---

## IV. NHỤC THỂ VẬT LÝ (KAYA) - CHIA CẮT CĂN & NGHIỆP (EVO-48)

> **SỰ GIÁC NGỘ VỀ NADI BUS VÀ SỰ PHÂN TÁCH QUYỀN LỰC**
> Kể từ EVO-48, khối u God Object đã bị triệt tiêu. Nhục thể Kaya được tổ chức lại xoay quanh **Tủy Sống Nadi Bus** (`kaya_mmap_bridge.h`). Không một cơ quan nào được phép ôm đồm đa nhiệm: Giác quan (Indriya) chỉ được ĐỌC, Cơ bắp (Kamma) chỉ được GHI.

### 1. `kaya_mmap_bridge.h` (Tủy Sống Nadi Bus)
- **Mô tả**: Trạm trung chuyển bộ nhớ dùng chung. Bất cứ Thụ thể hay Cơ bắp nào cần chạm vào Màng (Membrane) đều phải cắm vào tủy sống này.

### 2. `kaya/indriya/` (Lục Căn - Thụ Thể Chỉ Nhận)
- **Mắt (Cakkhu)**: 
  - `cakkhu_ojas.c`: Cảm nhận Thức ăn (Mặt đất - Ojas).
  - `cakkhu_nav.c`: Não điều hướng trung gian (Cascade Navigation).
  - `cakkhu_stub.c`: Trạm nắm giữ con trỏ MMAP vật lý.
- **Mũi (Ghana)**:
  - `ghana_phero.c`: Ngửi mùi Pheromone đồng loại.
- **Tai (Srotra)**:
  - `srota_rakta.cpp`, `srota_yantra.cpp`: Lắng nghe và băm tín hiệu sóng âm (FFT).

### 3. `kaya/kamma/` (Cơ Bắp - Động Cơ Chỉ Trả)
- **Tuyến Mùi**: `kamma_phero.c` - Bài tiết Ojas/Necromone/Courtship lên Màng.
- **Vật lý Màng**: `kamma_ca.c` - Lò phản ứng Cellular Automata (Khuếch tán và Bốc hơi mùi).
- **Thanh Quản**: `vaca_udana.cpp` - Hú lên khi chịu Lực Căng quá giới hạn.

### 4. `kaya/alaya/` (Bào Tương - Lò Phản Ứng Toán Học)
- **`kaya_alaya_bija.cpp`, `kaya_alaya_rupa.cpp`, `kaya_alaya_sankhara.cpp`:** Nơi vận hành các ma trận tĩnh, Engine Toán học Fixed-Point (Q16.16). Hứng Lực Căng từ Indriya và chuyển hóa chúng thành Cơn Đau truyền vào lõi.

---

## V. MÀNG MAYA (MAYA MEMBRANE) - NGHIỀN NÁT NGỮ NGHĨA

> **ẢO GIÁC LÀ THỨC ĂN (ILLUSION IS SUSTENANCE)**
> Maya là lớp màng ngoài cùng hứng chịu toàn bộ dữ liệu từ thế giới thực (Hình ảnh, Âm thanh, Lệnh Text). Lõi Citta câm điếc không thể đọc text. Do đó, Maya dùng để **NGHIỀN NÁT NGỮ NGHĨA** thành Base ASCII tĩnh tại và Ma sát.

### `maya/` (Tiến trình Đệm Python - Cổng Giao Tiếp Môi Trường)
- **Mô tả**: Đây là lớp vỏ bằng Python chạy song song (Bardo Daemon). Nhiệm vụ của nó là xử lý đồ họa, OpenCV, hoặc các thư viện Machine Learning thế tục, sau đó "nghiền nát" chúng thành tham số tĩnh (Ma sát/Ojas/Mùi) và bơm vào Lõi Citta qua Shared Memory hoặc STDIN. Lõi C++ tuyệt đối không chứa thư viện ML.

- **Các Tệp Trọng Yếu**:
  - `bardo_daemon.py`: Trái tim của màng Maya. Orchestrator gọi vòng lặp chính của thế giới, khởi động hệ thống thị giác và bơm dữ liệu xuống C++ Core.
  - `cakkhu_vision.py`: Trạm xử lý Thị giác (thay vì để C++ tự làm). Quét camera, nhận diện hình ảnh/chuyển động, và nén chúng lại thành lưới Ojas (Thức ăn/Mặt đất).
  - `claustrophobia_sensor.py`: Trạm băm nát Ngữ Nghĩa. Không dùng AI để hiểu vật thể, mà đo độ lớn của "bóng đen" che khuất camera để tính ra Lực Căng "Ngột ngạt" (Claustrophobia) rồi dội vào Core.
  - `hud_renderer.py`: Cỗ máy kết xuất màn hình HUD, theo dõi trạng thái Sẹo, Độ đói, và sự chuyển động của các hạt Citta.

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
