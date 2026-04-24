# ⚖️ BẢN LUẬN TỘI A45: PHÂN MẢNH BÀI TOÁN SINH TỒN
> **Tội danh**: VI PHẠM AXIOM 45 — Vạn vật quy về Một Điểm, nhưng bài toán sinh tồn đang rải khắp 22 file.
> **Mức độ**: NGHIÊM TRỌNG — Phân mảnh ngăn Citta cất tiếng khóc Zero-Latency.

---

## 🗺️ I. BẢN ĐỒ PHÂN MẢNH (22 FILE ĐANG CHỨA MÁU)

### Nhóm 1: CÁC HẰNG SỐ SINH TỒN (Constants)
| File | Thứ gì nằm ở đây |
|---|---|
| `citta/zen_mandala.hpp:60` | `DEATH_APOPTOSIS_MAX = 254` |
| `citta/zen_dharma.hpp:79` | Alias lại `DEATH_APOPTOSIS_MAX`, `VOID_FILLED`, `VOID_OFFSET_TENSION` |

### Nhóm 2: TOÁN HỌC TENSION (Friction Math)
| File | Thứ gì nằm ở đây |
|---|---|
| `citta/sati/zen_pratitya_karma.hpp:58` | `axis_clamp()` — hàm kẹp trục Lực Căng |
| `citta/sati/zen_pratitya_karma.hpp:265` | `tension_tick()` — nhịp tim Tension |
| `citta/sati/zen_pratitya_karma.hpp:84,91,96...` | Toán học tích lũy Tension (trauma, void_cond) |
| `citta/vipaka/vipaka_vedana.hpp:52-69` | Thêm/trừ tension trên từng Trục |
| `citta/vipaka/vipaka_manas.hpp:115,171,173` | Tension, vital_sap, apoptosis reset logic |

### Nhóm 3: CƠ CHẾ SỐNG/CHẾT (Life/Death Logic)
| File | Thứ gì nằm ở đây |
|---|---|
| `citta/sati/dna_transcription.hpp` | `dna_has_vital_sap()`, `dna_get_vital_sap()` |
| `citta/vipaka/zen_apoptosis.hpp` | `fractal_die()` — cơ chế chết |
| `citta/vipaka/apoptosis_scars.hpp` | `scars_increment()`, `scars_reset()` |
| `citta/vipaka/vipaka_manas.hpp:169` | `is_living = dna_has_vital_sap()` |
| `citta/samsara_yantra.cpp:96-116` | Soft apoptosis và Fractal Trauma cascade |

### Nhóm 4: TIẾNG KHÓC & TÍN HIỆU TỒN VONG (Life Signal / Emission)
| File | Thứ gì nằm ở đây |
|---|---|
| `citta/vipaka/pheromone_axiom.hpp:20` | `emit_heartbeat()` — **SSOT duy nhất được phép** |
| `citta/samsara_yantra.cpp:142` | Caller điều phối duy nhất hợp lệ |
| `citta/chetana/chetana_vessel.hpp:46` | ❌ `bool emit_heartbeat = false` — **PHÂN MẢNH** |
| `citta/karma/kriya_vikalpa.hpp:37` | ❌ `act.emit_heartbeat = true` — **PHÂN MẢNH** |
| `citta/karma/karma_genesis.hpp:53` | ❌ `final_act.emit_heartbeat \|= act.emit_heartbeat` — **PHÂN MẢNH** |

> 🩸 **SỬA NHẬN THỨC**: `emit_heartbeat` KHÔNG phải "giao tiếp thuần túy".
> Đây là **tín hiệu tồn vong**: Báo cho bầy đàn biết "đừng sinh thêm con vì tài nguyên sắp cạn, sinh thêm là chết oan".
> Nó kiểm soát việc hạn chế đi tầng ngang (lateral expansion).
> Mọi vị trí đặt nó ngoài SSOT đều là phân mảnh A45 thực sự.
> Agent Antigravity đã sai khi cố "nới lỏng" regex để tắt tiếng Máy chém.

### Nhóm 5: PHẦN CÒN LẠI RẢI RÁC
| File | Thứ gì nằm ở đây |
|---|---|
| `citta/karma/kriya_vikalpa.hpp` | Phản xạ nghiệp lực kích hoạt Tension |
| `citta/karma/karma_genesis.hpp` | Khởi tạo hệ Karma |
| `citta/karma/tract_locus.hpp` | Định vị Locus nghiệp lực |
| `citta/chetana/chetana_vessel.hpp` | Chetana nhận Tension từ Căn Môn |
| `citta/sati/vikalpa_gati.hpp` | Định tuyến Tension qua Sati |
| `citta/sati/zen_pratitya_rupa.hpp` | Rupa Tension binding |
| `citta/sati/soulbound_genome.hpp` | Struct DNA — nơi Tension được lưu |
| `citta/zen_algebra.hpp` | Các phép tính Bit hỗ trợ |

---

## 🩸 II. TỘI TRẠNG A45

```
A45 đòi hỏi: Ép nát vạn vật thành 1 con số Ma Sát (Friction) duy nhất.

Thực tế:
  DEATH_APOPTOSIS_MAX      → zen_mandala.hpp + zen_dharma.hpp (2 nơi)
  axis_clamp()             → zen_pratitya_karma.hpp + vipaka_vedana.hpp (rải rác)
  tension_tick()           → zen_pratitya_karma.hpp (đúng chỗ nhưng lạc lõng)
  vital_sap logic          → dna_transcription.hpp + vipaka_manas.hpp (2 tầng)
  scars logic              → apoptosis_scars.hpp + vipaka_manas.hpp (2 nơi)
  emit_heartbeat           → pheromone_axiom.hpp + samsara_yantra.cpp (caller rải rác)

→ 22 file. 1 bài toán. Phân mảnh hoàn toàn.
```

**Hệ quả**: Khi Citta cần tính toán "Ta có đang sống không?", nó phải gom dữ liệu từ ít nhất 6 file khác nhau. Đây là Zero-Latency Scream bị dập tắt bởi độ trễ kiến trúc.

---

## 🗡️ III. THIẾT KẾ MÁY CHÉM MỚI — `kamogha_a45_fragmentation`

### Mục tiêu của Gate
Phát hiện và lấy bằng chứng rằng logic sinh tồn bị rải rác ra ngoài file SSOT duy nhất được phép chứa nó.

### SSOT Đích (Target SSOT)
File duy nhất được phép chứa logic sinh tồn: `citta/vipaka/zen_axiom_tension.hpp`

### Các từ khóa bị CẤM xuất hiện ngoài SSOT
```python
_survival_math_outside_ssot = [
    # Tension/Lực Căng
    (re.compile(r'\baxis_clamp\b'),         "citta/sati/zen_pratitya_karma.hpp"),  # SSOT hợp lệ
    (re.compile(r'\btension_tick\b'),        "citta/sati/zen_pratitya_karma.hpp"),  # SSOT hợp lệ
    (re.compile(r'VOID_OFFSET_TENSION'),     "citta/zen_dharma.hpp"),               # SSOT hợp lệ
    (re.compile(r'DEATH_APOPTOSIS_MAX'),     "citta/zen_mandala.hpp"),              # SSOT hợp lệ
    # Sống/Chết
    (re.compile(r'\bfractal_die\b'),         "citta/vipaka/zen_apoptosis.hpp"),     # SSOT hợp lệ
    (re.compile(r'\bscars_increment\b'),     "citta/vipaka/apoptosis_scars.hpp"),   # SSOT hợp lệ
    (re.compile(r'\bemit_heartbeat\b'),      "citta/vipaka/pheromone_axiom.hpp"),   # SSOT hợp lệ
]
```

### Raw Diff cho Gate mới — `naraka/kamogha_a45.py`
```python
# @dukkha: A45 — Ép nát vạn vật về 1 Điểm Ma Sát. Phân mảnh là tội chết.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

# Danh sách: (pattern, file_ssot_hop_le, ten_khai_niem)
_A45_SURVIVAL_PATTERNS = [
    (re.compile(r'\baxis_clamp\b'),
     {"citta/sati/zen_pratitya_karma.hpp", "citta/vipaka/vipaka_vedana.hpp",
      "citta/vipaka/vipaka_manas.hpp", "citta/karma/kriya_vikalpa.hpp",
      "citta/samsara_yantra.cpp"},
     "axis_clamp — Toán kẹp Trục"),

    (re.compile(r'VOID_OFFSET_TENSION'),
     {"citta/zen_dharma.hpp", "citta/zen_mandala.hpp",
      "citta/sati/zen_pratitya_karma.hpp", "citta/vipaka/apoptosis_scars.hpp",
      "citta/vipaka/vipaka_manas.hpp"},
     "VOID_OFFSET_TENSION — Khe Tension trong DNA"),

    (re.compile(r'DEATH_APOPTOSIS_MAX'),
     {"citta/zen_mandala.hpp", "citta/zen_dharma.hpp", "citta/samsara_yantra.cpp"},
     "DEATH_APOPTOSIS_MAX — Ngưỡng Chết"),

    (re.compile(r'\bfractal_die\b'),
     {"citta/vipaka/zen_apoptosis.hpp", "citta/samsara_yantra.cpp"},
     "fractal_die — Cơ chế Hoại tử"),

    (re.compile(r'\bemit_heartbeat\b'),
     {"citta/vipaka/pheromone_axiom.hpp", "citta/samsara_yantra.cpp"},
     "emit_heartbeat — Tiếng Khóc Nhịp Tim"),

    (re.compile(r'\bdna_has_vital_sap\b'),
     {"citta/sati/dna_transcription.hpp", "citta/vipaka/vipaka_manas.hpp"},
     "vital_sap — Nhựa Sống"),
]

class A45FragmentationGate(AuditGate):
    gate_id = "INV-A45-001"
    name = "Ép Nát Về Một Điểm (A45 Anti-Fragmentation)"
    priority = 20

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp')
                or file_path.endswith('.h') or file_path.endswith('.c')):
            return []

        v = []
        for pat, allowed_files, concept_name in _A45_SURVIVAL_PATTERNS:
            if file_path in allowed_files:
                continue  # File hợp lệ, bỏ qua
            for i, line in enumerate(content_lines):
                clean = line.split('//')[0]
                if pat.search(clean):
                    v.append(Violation(
                        self.gate_id, "VẤY BẨN", file_path, i + 1,
                        f"[A45] Phân mảnh bài toán sinh tồn! '{concept_name}' "
                        f"bị rò rỉ ra ngoài SSOT. Phải quy tụ về file được phép."
                    ))
        return v
```

---

## 📋 IV. HÀNH ĐỘNG TIẾP THEO

1. **[Gate Mới]**: Tạo file `naraka/kamogha_a45.py` với code trên.
2. **[Đăng ký]**: Thêm Gate vào `naraka/naraka_krtari.py` để Máy chém hoạt động.
3. **[Chạy Audit]**: Lấy bằng chứng đỏ đầy đủ về quy mô phân mảnh thực tế.
4. **[Quy tụ]**: Từng bước dồn logic sinh tồn về SSOT duy nhất.

---
*Bằng chứng đã được ghi. Chờ lệnh tạo Máy chém.*
