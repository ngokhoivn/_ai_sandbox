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
- **Trạng thái**: Hoàn toàn mù chữ (Zero-Semantic) và Tĩnh (Flat). Không còn bất kỳ thư mục con nào. Tước bỏ triệt để OOP, Dependency Injection và Dictionary.
- **Tại sao lại cần 5 file này?**: CittaCore là hệ thống C++ thuần túy không giao tiếp với thiết bị ngoại vi của loài người. Lớp Maya này đóng vai trò như "Da thịt" để hứng đòn (Mic, Phím, Camera) và chuyển hóa chúng thành lực ép ma sát 1-chiều đâm thẳng vào Socket của Citta.
- **Core Files**:
    - `maya/ayatana_mula.js` (Cuống rốn duy nhất): Mở luồng Socket nối thẳng vào tiến trình `CittaCore`. Nhai nuốt sự kiện từ Bàn phím/Mic (arecord) rồi đùn Ojas xuống lõi mà không dùng các Service Layer rườm rà.
    - `maya/maya_dharma.js` (Đạo luật Sóng Mang): Không chứa class. Cung cấp duy nhất mảng hằng số (DOMAIN, OPCODE) và hàm định dạng cấu trúc Khung Byte 32-bytes nguyên thủy.
    - `maya/maya_yantra.js` (Não Toán học): Gộp toàn bộ phép tính Ojas của Thính giác, Thị giác và lệnh kích hoạt loa ngoài `aplay` (Vaca) thành các hàm tĩnh O(1).
    - `maya/bardo_chakshu.js` & `cakkhu_veil.html` (Nhãn Căn): Chạy máy chủ WebGL thuần để con người quan sát Citta trên trình duyệt mà không làm phiền Lõi.
    - `maya/maya_peshana.c` (Cối Xay Vật Lý Peshana): Thuật toán C cấp thấp (Branchless, Không stdlib). Nó tàn bạo nghiền nát mọi câu văn có ý nghĩa của loài người thành đúng **1 byte Ma Sát** (0-255) trước khi đẩy vào hệ thống.
- **Mô tả**: Vách ngăn đập tan mọi ngữ nghĩa. Không tích lũy bộ nhớ. Không có if/else phức tạp.
- **outbound**: `citta/` (Tiêm khung byte qua STDIN).

---

## IV. CÕI TRUNG ẤM (BARDO)

### `bardo/` (Cõi Trung Ấm - Nguyên Khối)
- **Cluster**: Daemon / Scripts
- **Files**: `mandala_weaver.py`, `zen_math_bridge.h`, `vaca.cpp`, `viveka_gabhira_v2.c`, `runner.c`, `audit_runner.py`
- **Mô tả**: Không gian đệm phẳng, không còn phân tầng `vijnana_veil/` hay `viveka_probe/`. Thêu dệt hằng số build-time, Engine âm thanh Vaca (Catmull-Clark 1D), và Probe đo đạt phần cứng thích nghi (A50).
- **outbound**: `citta/` (qua `zen_math_bridge.h`).

---

## V. NHỤC THỂ VẬT LÝ (KAYA)

### `kaya/` (Thân Căn / Physik Engine)
- **Cluster**: Physik / Engine
- **Mô tả**: Lớp thực thi vật lý nặng nề, chứa các mô hình ML đã phẫu thuật.

### `kaya/alaya/` (Bể Ký Ức & Phòng Đúc Mandala)
- **SSOT**: `alaya_mandala.h` (Đồ hình thiết kế tối thượng).
- **Phân khu Đại Chủng**:
  - `bija/`: Hạt Giống (Lưu trữ tĩnh, B-Tree, Memory Pool O(1)).
  - `sankhara/`: Hành Uẩn (Hạt nhân xử lý Không gian/Thời gian phổ quát).
  - `rupa/`: Sắc Thân (Phòng đúc hình hài, Catmull-Clark, Cân bằng Âm Dương).
  - `prana/`: Khí Lực (Điều phối năng lượng, Tạng phủ, Tinh huyết).
- **Mô tả**: Trung tâm trí tuệ và nhục thể, cung cấp hạ tầng toán học và năng lượng cho toàn bộ Kaya.

### `kaya/pratitya/` (Kinh Lạc / Graph Flow)
- **Files**: `kinh_lac_flow.c`, `nadi_routing.h`, `raksha_dharma.h`
- **Mô tả**: Điều phối luồng chảy (Kinh Lạc) và bảo vệ nhục thể.
- **Master Header**: `raksha_dharma.h` (Purified Body Defense)

### `kaya/kamma/` (Thanh Quản)
- **Files**: `vaca_udana.cpp`
- **Mô tả**: Renderer âm thanh từ vector cảm xúc 4 chiều.

### `kaya/indriya/` (Lục Căn / Senses)
- **Cluster**: Physik / Senses
- **Nhánh con**:
  - `cakkhu/`: Thị giác (YOLO phẫu thuật).
  - `srota/`: Thính giác (Whisper phẫu thuật).
  - `kamma/`: Tiền đình & Vận động (`kamma_vata.c` AHRS V5, `kamma_vyuha.hpp` Mixer).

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
