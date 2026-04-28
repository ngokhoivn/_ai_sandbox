# SANDBOX: mandala_weaver.py + ALPHA/DIRS Audit

> **Ngày:** 28/04/2026 16:20 | **INV:** A43, INV-EARTH-028, INV-OMEGA-052

## 1. Bản Đồ Hiện Trạng

### 1.1. mandala_weaver.py — Hiện tại

```
samsara_matrix.json
        │
   mandala_weaver.py (đang trỏ SAI đường dẫn)
        │
        ├──→ citta/rupa_mandala.hpp  (C++ namespace — Citta Core)
        └──→ membrane/data/citta_config.json  (JS — Đã chết, Maya JS bị khai tử)
```

**Vấn đề:**
- Đường dẫn SSOT sai: đang đọc `docs/ARCHITECTURE/SAMSARA_MATRIX.json` nhưng file thật ở root `samsara_matrix.json`
- Chỉ sinh `rupa_mandala.hpp` (C++ namespace) — KHÔNG sinh `ssot_constants.h` (thuần #define)
- Nhánh JS (`citta_config.json`) đã chết (Maya JS bị khai tử)
- KHÔNG sinh bảng tra (`SIN_TABLE`, `MEL_BINS`)
- Giá trị string trong SSOT (`"RESONANCE_MAX * 3 / 4"`) chưa được eval

### 1.2. ALPHA/DIRS — Magic Numbers Trong Code Vật Lý

| Hằng số | File | Dòng | Giá trị | Ý nghĩa |
|---|---|---|---|---|
| `CROWDING_PENALTY_ALPHA` | `kaya/indriya/cakkhu_stub.c:25` | 25 | `2` | Hệ số đàn áp mật độ kiến |
| `SWARM_SCAVENGE_DIRS` | `citta/alaya_vijnana.hpp:216` | 216 | `4` | Số hướng bầy kiến scavenge |

**Trạng thái peer review (Sonnet):** Cả 2 đều bị xác nhận là magic number.

## 2. KẾ HOẠCH: mandala_weaver.py

### 2.1. CẤM làm:
- ❌ Sinh `citta_config.json` (Maya JS đã chết)
- ❌ Sinh `SIN_TABLE` / `MEL_BINS` (Nhóm D — cần thuật toán riêng, KHÔNG trộn vào weaver)
- ❌ Sửa `rupa_mandala.hpp` (Citta Core đang dùng, không chạm khi chưa chạy test)
- ❌ Thay đổi format `samsara_matrix.json` (SSOT gốc — chỉ đọc)
- ❌ Eval string formulas tại compile-time (NGUY HIỂM — chỉ cho phép trong rupa_mandala.hpp bằng C++ constexpr)

### 2.2. PHẢI làm:
- ✅ Sửa đường dẫn SSOT: `docs/ARCHITECTURE/SAMSARA_MATRIX.json` → `samsara_matrix.json` (root)
- ✅ Sinh `bardo/ssot_constants.h` (thuần #define, integer literals only)
- ✅ Giữ nguyên sinh `citta/rupa_mandala.hpp` (C++ namespace constexpr)
- ✅ Xử lý string formulas: chỉ emit integer literals vào `ssot_constants.h`, emit C++ expressions vào `rupa_mandala.hpp`
- ✅ Thêm section `BARDO` + `SYNC` vào output

### 2.3. Luồng mới:

```
samsara_matrix.json (root)
        │
   mandala_weaver.py
        │
        ├──→ bardo/ssot_constants.h     (thuần #define — integer only)
        │    Cho: bardo_shm.h, kaya_constants.hpp
        │
        └──→ citta/rupa_mandala.hpp     (C++ constexpr — cho phép expressions)
             Cho: alaya_vijnana.hpp, citta_vithi.cpp
```

### 2.4. RAW DIFF — mandala_weaver.py [MODIFY]

```python
#!/usr/bin/env python3
# mandala_weaver.py — Dệt Ma Trận từ SSOT
# INV: A43, INV-EARTH-028
# Input:  samsara_matrix.json (root)
# Output: bardo/ssot_constants.h + citta/rupa_mandala.hpp

import os
import json
import math

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)  # Soulbound/
MATRIX_PATH = os.path.join(ROOT_DIR, "samsara_matrix.json")
SSOT_H_OUT = os.path.join(ROOT_DIR, "bardo", "ssot_constants.h")
HPP_OUT = os.path.join(ROOT_DIR, "citta", "rupa_mandala.hpp")

def is_integer(val):
    """Kiểm tra value là integer literal (không phải string formula)."""
    return isinstance(val, int) or isinstance(val, float)

def emit_ssot_h(matrix):
    """Sinh ssot_constants.h — thuần #define, chỉ integer literals."""
    lines = [
        "// ssot_constants.h — Nguồn Sự Thật Duy Nhất",
        "// AUTO-GENERATED bởi mandala_weaver.py từ samsara_matrix.json",
        "// CẤM sửa tay. CẤM typedef. CẤM struct. Chỉ #define.",
        "#pragma once",
        "",
        "#ifndef SSOT_CONSTANTS_H",
        "#define SSOT_CONSTANTS_H",
        "",
    ]
    for section, items in matrix.items():
        lines.append(f"// ===== {section} =====")
        for key, val in items.items():
            if is_integer(val):
                suffix = "ULL" if isinstance(val, int) and val > 2**31 else ""
                lines.append(f"#define {key:<30s} {val}{suffix}")
            # String formulas: bỏ qua — không emit vào ssot_constants.h
        lines.append("")
    lines.append("#endif // SSOT_CONSTANTS_H")
    lines.append("")
    return "\n".join(lines)

def emit_rupa_hpp(matrix):
    """Sinh rupa_mandala.hpp — C++ constexpr, cho phép expressions."""
    lines = [
        "// KHÔNG CHỈNH SỬA TAY! File Tự Động Sinh Từ samsara_matrix.json",
        "#ifndef SOULBOUND_ZEN_MANDALA_HPP",
        "#define SOULBOUND_ZEN_MANDALA_HPP",
        "",
        "namespace zen {",
        "namespace matrix {",
    ]
    for section, items in matrix.items():
        lines.append(f"namespace {section.lower()} {{")
        for key, val in items.items():
            if isinstance(val, str):
                # String formula → emit C++ expression (chuyển JSON ref sang C++ ref)
                cpp_expr = val.replace(".", "::")
                lines.append(f"    inline constexpr int {key} = {cpp_expr};")
            elif isinstance(val, int) and val > 2**31:
                lines.append(f"    inline constexpr unsigned long long {key} = {val}ULL;")
            else:
                lines.append(f"    inline constexpr int {key} = {val};")
        lines.append("}")
    lines.append("} // namespace matrix")
    lines.append("")
    lines.append("namespace config {")
    lines.append("    // [A17-V2] Topology nay do Page Arena probe runtime.")
    lines.append("} // namespace config")
    lines.append("} // namespace zen")
    lines.append("")
    lines.append("#endif // SOULBOUND_ZEN_MANDALA_HPP")
    lines.append("")
    return "\n".join(lines)

def main():
    if not os.path.exists(MATRIX_PATH):
        print(f"❌ KHÔNG TÌM THẤY {MATRIX_PATH}")
        return

    with open(MATRIX_PATH, 'r', encoding='utf-8') as f:
        matrix = json.load(f)

    # Nhánh 1: ssot_constants.h (thuần #define)
    ssot_content = emit_ssot_h(matrix)
    with open(SSOT_H_OUT, 'w', encoding='utf-8') as f:
        f.write(ssot_content)
    print(f"✅ {SSOT_H_OUT}")

    # Nhánh 2: rupa_mandala.hpp (C++ constexpr)
    hpp_content = emit_rupa_hpp(matrix)
    with open(HPP_OUT, 'w', encoding='utf-8') as f:
        f.write(hpp_content)
    print(f"✅ {HPP_OUT}")

    print("🌈 Mandala Weaver hoàn tất. SSOT đã lan tỏa.")

if __name__ == "__main__":
    main()
```

## 3. KẾ HOẠCH: ALPHA/DIRS Audit

### 3.1. `SWARM_SCAVENGE_DIRS = 4`

**Vị trí:** `citta/alaya_vijnana.hpp:216`
```cpp
inline constexpr int SWARM_SCAVENGE_DIRS =
    4; // Bầy kiến 4 hướng: cha + left + right + affinity_wormhole
```

**Phân tích:**
- 4 hướng = **thiết kế có chủ đích** (cha, trái, phải, wormhole)
- **KHÔNG dẫn xuất** từ `{8, 7, 6}` hay bất kỳ hằng số SSOT nào
- Peer review (Sonnet) xác nhận: đây là magic number

**Giải pháp:**
- ✅ **Đưa vào SSOT** dưới section mới `SWARM` hoặc `TOPOLOGY`:
  ```json
  "SWARM_SCAVENGE_DIRS": 4
  ```
- ✅ Comment giải trình: "4 = INVARIANT_PILLARS (4 trụ cột topology = 4 hướng scavenge)"
- ⚠️ **CÂU HỎI MỞ:** `INVARIANT_PILLARS = 4` và `SWARM_SCAVENGE_DIRS = 4` có cùng gốc không?
  - Nếu CÓ → `SWARM_SCAVENGE_DIRS = INVARIANT_PILLARS` (dẫn xuất)
  - Nếu KHÔNG → 2 hằng số độc lập, cùng giá trị tình cờ
  - **Cần Người Đào Kênh phán quyết.**

### 3.2. `CROWDING_PENALTY_ALPHA = 2`

**Vị trí:** `kaya/indriya/cakkhu_stub.c:25`
```c
#define CROWDING_PENALTY_ALPHA 2
```

**Phân tích:**
- Dùng tính: `eff_ojas = raw_ojas - (density * ALPHA)` (dòng 120)
- ALPHA = 2 → mỗi đơn vị mật độ kiến giảm 2 đơn vị Ojas
- **KHÔNG dẫn xuất** từ SSOT
- Peer review (Sonnet) xác nhận: đây là magic number, "hằng số loài = tên khác cho magic number"

**Giải pháp:**
- ✅ **Đưa vào SSOT** dưới `BARDO`:
  ```json
  "CROWDING_PENALTY_ALPHA": 2
  ```
- ✅ Comment giải trình: "Hệ số đàn áp mật độ kiến. Probe per-species, hiện tại = 2."
- ⚠️ **Gốc C (probe):** Giá trị 2 cần được calibrate bằng thực nghiệm chạy f0 với kiến thật. Hiện tại đăng ký vào SSOT để ít nhất chỉ sửa 1 chỗ.

### 3.3. CẤM làm:
- ❌ Xóa `CROWDING_PENALTY_ALPHA` khỏi code trước khi đưa vào SSOT
- ❌ Đổi giá trị ALPHA/DIRS mà không có evidence (calibration data)
- ❌ Tuyên bố ALPHA hay DIRS "dẫn xuất từ toán học" khi chúng là probe values

### 3.4. PHẢI làm:
- ✅ Đăng ký cả 2 vào `samsara_matrix.json` (SSOT)
- ✅ Sửa code: thay `#define CROWDING_PENALTY_ALPHA 2` → include ssot
- ✅ Sửa code: thay `SWARM_SCAVENGE_DIRS = 4` → đọc từ ssot/rupa_mandala
- ✅ Comment rõ: "Gốc C (probe) — chưa có calibration data"

## 4. Verification Plan
1. Chạy `mandala_weaver.py` → kiểm tra `ssot_constants.h` + `rupa_mandala.hpp` sinh đúng
2. Compile test toàn bộ: bardo/*.c, bardo/runner.c, bardo/vaca.cpp
3. Compile Citta Core: `./AGNI.sh` (nếu AGNI tồn tại)
4. Naraka audit: 0 violations
