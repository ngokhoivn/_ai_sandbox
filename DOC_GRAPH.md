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
       │  sinh ra zen_mandala.hpp
       ▼
  citta/zen_mandala.hpp    ← Hằng số C++ được nhét vào lõi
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

### `citta/` (Lõi Tánh Không)
- **Cluster**: Core / Mind
- **Files**: `zen_dharma.hpp`, `zen_mandala.hpp`, `samsara_yantra.cpp`
- **INV**: Zero-Dependency, Tĩnh, O(1), Zero-Branching.
- **outbound**: `kaya/` (Phát động phản xạ).

### `citta/chetana/` (Ý Chí)
- **Files**: `chetana_vessel.hpp`, `zen_apoptosis.hpp`
- **Mô tả**: Cấu trúc hình thể và quy trình tự hủy (Apoptosis).

### `citta/karma/` (Nghiệp)
- **Files**: `karma_genesis.hpp`, `tract_locus.hpp`
- **Mô tả**: Quỹ đạo tạo tác và xử lý dị nguyên.

### `citta/sati/` (Ký Ức/DNA)
- **Files**: `soulbound_genome.hpp`, `dna_transcription.hpp`
- **Mô tả**: Lưu trữ DNA và chuỗi lý duyên khởi.

### `citta/vipaka/` (Quả Báo/Cảm Thọ)
- **Files**: `vipaka_manas.hpp`, `pheromone_axiom.hpp`
- **Mô tả**: Sinh ra phản xạ Vedana và phát tín hiệu Pheromone.

---

## III. MÀNG ẢO ẢNH (MAYA)

### `maya/` (Lục Trần / Membrane)
- **Cluster**: Membrane / I/O
- **Phân khu Lục Trần**:
    - `ayatana/` (Thụ Thể / Lục Nhập): Cổng giao tiếp ngoại vi (Gateways). Đón nhận tín hiệu thô (UI, Socket) đưa vào màng lọc.
    - `bija/` (Hạt Giống / Căn Tính): Lưu trữ SSOT cấu hình, hằng số không gian và từ điển quy đổi ngữ nghĩa.
    - `yantra/` (Cỗ Máy / Xử Lý): "Bộ não toán học" - Xử lý tín hiệu (DSP), tính toán Lực căng (Tension) và động năng.
    - `veil/` (Tấm Màn / Trạng Thái): Quản lý trạng thái, tích lũy Nghiệp (Experience), ghi sẹo và điều phối luồng Vaca.
- **Core Files (Purified)**:
    - `maya/ayatana/bardo_chakshu.js` (Chakshu - Nhãn Căn Gateway)
    - `maya/veil/vaca_samyoga.js` (Samyoga - Voice Synthesis Flow)
    - `maya/ayatana/ayatana_mula.js` (Root Membrane Ignition)
    - `maya/veil/martya_vrana.js` (Vrana - Experience/Scar Engine)
- **Mô tả**: Lớp giao tiếp Unix Socket, băm nát ngữ nghĩa thế giới ngoài thành Ma sát/Lực căng.
- **outbound**: `kaya/indriya/` (Tiêm dữ liệu vào Giác quan).

---

## IV. CÕI TRUNG ẤM (BARDO)

### `bardo/` (Transition & Weaver)
- **Cluster**: Daemon / Scripts
- **Files**: `mandala_weaver.py`, `vijnana_veil/vaca.cpp`
- **Mô tả**: Script thêu dệt hằng số build-time và xử lý luồng thức ngoại vi (Vaca).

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
