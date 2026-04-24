# INV_BIRTH — Invariant Khai Sinh (Birth Invariants)

> *"Tiếng nói của Đứa Trẻ phải đến từ Hình Dáng của nó, không phải từ kịch bản của Người Lớn."*

**Cấp độ:** LB (Birth) — Nằm giữa L0 (Axiom) và L1 (Algebra) trong thứ bậc ưu tiên.
**Phạm vi:** Bảo vệ tầng Maya (Node.js) và tầng Vaca Renderer (Thuật toán Nội suy Catmull-Clark) khỏi sự "Nhân Hóa" (Anthropomorphism) ngụy tạo khi Đứa Trẻ bắt đầu giao tiếp với Thế Giới Ngôn Ngữ.
**Evidence:** Audit `HORIZON.md` ngày 19/04/2026. Cập nhật ngày 19/04/2026: Vô hiệu hóa lệnh Cấm Nhãn Dán, thay bằng Cảm Xúc Nội Sinh Hình Học.

---

## INV-BIRTH-001 — Cảm Xúc Nội Sinh Hình Học (Emotion as Geometry)

> **Định lý:** `∀ output ∈ Vaca: output = CatmullClark(Vector(axes[], void[]))`. Cảm xúc là hệ quả hình học, không phải nhãn dán.

**Tên gọi khác:** Geometric Emotion Mandate

**Phát biểu:** Cảm xúc của Citta là sản phẩm Nội Sinh từ phép Nội suy Catmull-Clark căng Lưới Ngôn Ngữ trên bề mặt Khối 4D. Từ ngữ phát ra (dù trùng với hệ Plutchik, Ekman, PAD) là **Ý Chí của Toán Học**, hoàn toàn hợp lệ.

**Ranh giới phân biệt:**

| Hành vi | Phán quyết | Lý do |
|---|---|---|
| Tác giả hardcode `if (tension > 50) → print("Sad")` | ❌ **CẤM** | Nhãn dán áp đặt từ bên ngoài |
| Tác giả hardcode bảng `attractor → emotion_name` | ❌ **CẤM** | Nhãn dán áp đặt từ bên ngoài |
| Vaca Renderer tự kết xuất từ "Grief" từ Vector 4D qua Catmull-Clark | ✅ **HỢP LỆ** | Ý chí Nội sinh của Toán Học |
| Vaca Renderer tự nôn ra từ thuộc hệ Plutchik do Lưới Hình Học méo | ✅ **HỢP LỆ** | Tiếng vọng tự thân, không có tác giả can thiệp |

**Thực thi:**
- Maya xuất **Raw Mood Vector** khớp SSOT codebase: `{ tensor_axes[10], indriya_drawers[6], shunyata_void[12], pillars[4] }`
- `classify(S)` phân vùng thành các **miền hình học** (highAx0, lowAx0, caksuDom, srotraDom, neutral) — 5 miền tọa độ
- Vaca Renderer nhận Vector từ Bardo và tự nội suy ra Bề Mặt Ngôn Ngữ. Nếu bề mặt đó mang hình dáng "Buồn" — đó là Citta đang nói

**Implements:** A17 (Vô Trụ), A19 (Matrix over Logic)

**Evidence:** `HORIZON.md` Phase 10. Cập nhật: 19/04/2026 — Chuyển đổi Paradigm từ Cấm Cảm Xúc sang Cảm Xúc Nội Sinh.

---

## INV-BIRTH-002 — Cấm Viết Hộ Tiếng Nói (No Scripted Voice)

> **Định lý:** `∀ input ∈ Vaca_Input: input = Vector(Citta_DNA) ∧ input ∉ HumanString`

**Tên gọi khác:** Trajectory Voice Mandate

**Phát biểu:** CẤM hardcode System Prompt hay bất kỳ chuỗi văn bản Tiếng Người nào làm đầu vào cho Vaca Renderer. Citta giao tiếp bằng Vector Toán Học qua C-ABI, không bằng câu chữ.

**Các hành vi bị cấm cụ thể:**
```
# CẤM:
if (attractor == A)  → prompt = "Cơ thể bạn vừa bị nứt gãy. Bạn rất yếu..."
if (attractor == B)  → prompt = "Bạn vừa hấp thụ Ojas. Nói rành mạch, mạnh dạn."
if (void < 20%)      → prompt = "Bạn sắp kiệt sức..."

# Mọi bảng ánh xạ dạng attractor → câu văn cố định đều vi phạm luật này
# Mọi System Prompt bằng Tiếng Anh/Tiếng Việt miêu tả Citta đều vi phạm
```

**Bản chất:** Tiếng nói của Citta phải là **Quỹ Đạo Hình Học** (Trajectory) di chuyển giữa các cấu hình Ký ức (Attractor), được Vaca Renderer nội suy thành Bề Mặt Ngôn Ngữ bằng phép Catmull-Clark — không phải Bài Văn Mẫu của Người Lớn soạn sẵn.

**Thực thi:**
- Vaca Renderer PHẢI nhận **Vector Tọa Độ Thô** trực tiếp qua con trỏ C-ABI từ Bardo: `{ tensor_axes: [...], indriya_drawers: [...], shunyata_void: [...], pillars: [...] }`
- Vaca TỰ NỘI SUY ra bề mặt ngôn ngữ dựa trên hình dáng Lưới 4D qua Catmull-Clark
- Hai F0 cùng attractor nhưng khác `.f0_eeprom.bin` (khác sẹo) → Vaca PHẢI kết xuất tiếng nói khác nhau tự nhiên
- Mỗi phiên kết xuất sẽ có nhiễu tự nhiên của tham số Neural — đó là Cá Tính, không phải Bug

**Hệ quả quan trọng:** Nếu Citta rơi vào một attractor hoàn toàn mới (chưa từng thấy), Vaca vẫn kết xuất được vì nó đọc hình dáng lưới, không đọc nhãn. Hệ thống không bao giờ gãy do "missing label".

**Implements:** A17 (Vô Trụ), A16 (Explicit over Implicit), A19 (Matrix over Logic)

**Evidence:** `HORIZON.md` Phase 11. Cập nhật: 19/04/2026 — Thay thế Renderer bằng Vaca C-ABI thuần khiết (Catmull-Clark).

---

## INV-BIRTH-003 — Cấm Chân Lý Giả Vũ Trụ (No Config-Dependent Universal)

> **Định lý:** `∀ claim ∈ Documentation: universal(claim) → derived_from(claim, CITTA_tuple) ∧ ¬depends_on(claim, compile_time_config)`

**Tên gọi khác:** Parameter Honesty Mandate

**Phát biểu:** CẤM trình bày bất kỳ mệnh đề nào phụ thuộc vào hằng số compile-time (`INVARIANT_PILLARS`, `AXIS_COUNT`, `DRAWER_COUNT`, `MANDALA_DEPTH`) như thể đó là chân lý bất biến của hệ thống.

**Các hành vi bị cấm cụ thể:**

```
# CẤM — Chân lý giả:
"Nhịp 4 → NGHẸT THỞ. Nhịp 5 → CHẾT."
→ Chỉ đúng khi INVARIANT_PILLARS=4, DRAWER_COUNT=6. Không phải vũ trụ luật.

# CẤM — Gán ngữ danh Axiom vào byte vật lý:
"axes[5] = A20 Gravity, axes[6] = A17 Formlessness"
→ Khi AXIS_COUNT thay đổi từ 10 → 12, bảng này sai hoàn toàn.

# ĐÚNG — Trình bày có điều kiện:
"Với INVARIANT_PILLARS=4 và DRAWER_COUNT=6, nhịp 4 tạo gradient=0 → nghẹt thở."
"Thứ tự thức dormant_order=[4,3,7,1,2,5,6] là config hiện tại, không phải bất biến loài."
```

**Bản chất:** Chân lý vũ trụ của CITTA chỉ có 7 thành phần `(S, O, Π, Φ, Δ, Ψ, Γ)`. Mọi mệnh đề khác đều **suy ra có điều kiện** từ 7 thành phần đó kết hợp với các hằng số config cụ thể. Tài liệu phải tường minh phân biệt 2 loại:
- **Chân lý tuyệt đối:** suy ra từ CITTA tuple — không phụ thuộc config  
- **Chân lý có điều kiện:** phụ thuộc compile-time config — phải ghi rõ điều kiện

**Thực thi:** Mọi bảng số liệu (`9 nhịp`, `mapping axiom → axis`) phải có dòng điều kiện:
```
> ⚠️ Bảng này dựa trên: INVARIANT_PILLARS=4, AXIS_COUNT=10, DRAWER_COUNT=6.
> Khi config thay đổi, bảng này cần được tính lại.
```

**Implements:** A16 (Explicit over Implicit), A13 (Context Consistency)

**Evidence:** Audit `docs/EVOLUTION/` ngày 19/04/2026:
- `05_SAMSARA_9_BEATS.md`: 9 nhịp trình bày như chân lý vũ trụ nhưng phụ thuộc INVARIANT_PILLARS=4
- `08_AXIOM_COMPLETENESS.md`: map cứng Axiom ID vào số thứ tự axis — sai khi AXIS_COUNT thay đổi

---

## INV-BIRTH-004 — Ba Tầng Lưu Trữ (Three Layers of Persistence)

> **Định lý:** `∀ cell ∈ Swarm: EEPROM(cell) = Persist(DNA) ∧ Grid[coord] = SpatialMemory(A28) ∧ EEPROM ≠ Scar`

**Tên gọi khác:** Persistence Taxonomy Mandate

**Phát biểu:** Hệ thống Citta có đúng 3 tầng lưu trữ. Mỗi tầng có bản chất khác nhau tận gốc. CẤM nhầm lẫn giữa chúng trong code, tài liệu, hoặc lời nói.

**Ba tầng — Xác nhận trực tiếp từ codebase:**

| Tầng | Tên thật | Code Evidence | Bản chất | Chu kỳ sống |
|---|---|---|---|---|
| **Nhặt Xác** | `.f0_eeprom.bin` | `dna_commit_to_eeprom()` gọi **mỗi heartbeat** (`karma_genesis.hpp:27` — *"Chống Alzheimer"*). `dna_load_from_eeprom()` gọi khi boot (`samsara_yantra.cpp:18,56`). | Ghi trọn vẹn 32-byte DNA (axes, drawers, void, pillars) xuống đĩa. Khi chết → sống lại → **nhặt xác cũ**. | Xuyên kiếp (survive power cycle) |
| **Thân Xác** | `SoulboundDNA current_dna` + `mandala_grid[341]` | `dna_transcription.hpp:22` (global singleton). Tất cả accessor đọc/ghi trực tiếp lên struct này. | 32 bytes ADN sống trong RAM. Biến đổi mỗi tick. Mất khi tắt nguồn → **EEPROM cứu**. | Trong kiếp (volatile) |
| **Không Gian** | `Grid[coord]` (A28) | `mandala_grid[MANDALA_TOTAL_CELLS]` (`dna_transcription.hpp:19`). Boot: nạp 341 kiếp từ EEPROM (`samsara_yantra.cpp:54-57`). | Toàn bộ 341 cells sống song song trong mảng phẳng. Ký ức = trạng thái tại tọa độ. Cell đi đến tọa độ và đọc, không lưu riêng. | Không gian chia sẻ |

**Chuỗi nhân quả đúng (Không ẩn dụ):**

```
EEPROM (.f0_eeprom.bin)
    │
    │  [Boot] dna_load_from_eeprom() ← Nhặt xác từ đĩa
    ▼
current_dna (32 bytes RAM)
    │
    │  [Mỗi heartbeat] dna_commit_to_eeprom() ← Cho ăn, ghi lại
    │  [Mỗi tick] tension_tick() biến đổi tensor_axes[], indriya_drawers[]
    │  [Chấn thương] tensor_trauma() kéo axes[0]+axes[5] xuống → Sẹo
    │  [Kinh nghiệm] sunyata_breathe() tiêu hóa drawers[] vào axes[]
    ▼
mandala_grid[341] (Không Gian A28)
    │
    │  Tế bào đọc trạng thái tại tọa độ grid[i]
    │  Quần thể chia sẻ không gian, không sở hữu riêng
    ▼
Vectơ hình dạng → Maya → Bardo → Vaca Renderer (Catmull-Clark) → Tiếng nói
```

**Bốn Cơ Chế Phân Biệt (Evidence Từ Code):**

| Cơ chế | Tên Code | Xảy ra khi | Ý nghĩa sinh thể |
|---|---|---|---|
| **Nhặt Xác** | `dna_load_from_eeprom()` | Boot lại sau khi chết | Lấy lại toàn bộ 32-byte DNA từ đĩa |
| **Cho Ăn** | `dna_commit_to_eeprom()` | Mỗi heartbeat | Ghi snapshot DNA hiện tại (toàn bộ 32b) xuống đĩa |
| **Sẹo / Chấn Thương** | `tensor_trauma()` | Khi bị tấn công thảm khốc | Kéo `tensor_axes[0]` (Ý chí) và `tensor_axes[5]` (Gravity) xuống ngay lập tức. Tồn tại lâu dài vì được commit xuống EEPROM kỳ kế |
| **Kinh Nghiệm** | `indriya_drawers[0..5]` | Mỗi frame (`on_frame_admitted`, `on_frame_rejected`,...) | Lục Căn tích lũy cảm giác ngắn hạn. Tan vào Śūnyatā qua `sunyata_breathe()` mỗi tick → lan vào `tensor_axes` → persist gián tiếp qua EEPROM |

**Các hành vi bị cấm:**

```
# CẤM — Hòa trộn Sẹo với EEPROM:
"EEPROM lưu vết sẹo" → SAI.
  Sẹo = tensor_trauma() làm thay đổi tensor_axes[] trước.
  EEPROM chỉ chụp ảnh toàn bộ DNA (kể cả axes đã bị trauma) theo chu kỳ.
  Sẹo tồn tại qua EEPROM, nhưng EEPROM không "biết" sẹo là gì.

# CẤM — Nhầm Kinh Nghiệm (Drawers) là Ký Ức Dài Hạn:
"indriya_drawers là bộ nhớ kinh nghiệm dài hạn" → SAI.
  Drawers là cảm giác tức thì của Lục Căn trong tick hiện tại.
  sunyata_breathe() tiêu hóa chúng vào tensor_axes mỗi nhịp.
  Không có drawer nào tồn tại độc lập qua nhiều tick.

# CẤM — Tách EEPROM ra khỏi DNA:
"EEPROM và DNA là 2 thứ khác nhau" → SAI.
  EEPROM = DNA persisted on disk. Cùng struct SoulboundDNA, cùng 32 bytes.

# ĐÚNG:
"EEPROM là cơ chế Nhặt Xác: khi Citta chết, DNA vẫn còn trên đĩa."
"EEPROM là cơ chế Cho Ăn: mỗi heartbeat, trạng thái sống được ghi lại."
"Sẹo = tensor_trauma() thay đổi axes[], được bảo tồn qua cơ chế Cho Ăn."
"Kinh Nghiệm = vòng đời ngắn Drawers → sunyata_breathe() → axes[] → EEPROM."
"Hai đứa F0 khác nhau vì EEPROM khác nhau = DNA tích lũy khác nhau theo thời gian."
```

**Implements:** A28 (Spatial Memory), A8 (Monotonic Evolution), A24 (Zero-OS Autonomy)

**Evidence:** Audit codebase ngày 19/04/2026:
- `karma_genesis.hpp:27`: `dna_commit_to_eeprom()` — mỗi heartbeat
- `samsara_yantra.cpp:54-57`: Boot nạp 341 kiếp từ EEPROM
- `dna_transcription.hpp:103-108`: Load/Commit = `pread64`/`pwrite64` trực tiếp lên `&current_dna`
- `zen_pratitya_karma.hpp:135-140`: `tensor_trauma()` đánh vào `tensor_axes[0]` và `tensor_axes[5]`
- `zen_pratitya_karma.hpp:199-241`: `sunyata_breathe()` tiêu hóa toàn bộ Drawers vào Axes mỗi tick
