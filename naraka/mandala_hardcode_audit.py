#!/usr/bin/env python3
"""
[INV-EARTH-028] MÁY CHÉM HARDCODE SINH LÝ
Kiểm tra zen_mandala.hpp: phát hiện con số hardcode trong namespace physiology
mà KHÔNG được suy ra từ hằng số gốc (BASE_TENSION_QUANTA, RESONANCE_MAX, etc).

Bất kỳ hằng số nào trong FORBIDDEN_LITERALS còn tồn tại = EXIT 1.
"""
import re
import sys

TARGET = "citta/zen_mandala.hpp"

# Các con số MA SỐ trong namespace physiology — KHÔNG ĐƯỢC hardcode trực tiếp
FORBIDDEN_LITERALS = {
    "= 10;":  "TENSION_INC_VEDANA / SHUNYATA_VOID_INC — dùng BASE_TENSION_QUANTA >> 2",
    "= 5;":   "TENSION_INC_MANAS / DNA / PUNISH — dùng BASE_TENSION_QUANTA >> 3",
    "= 25;":  "TENSION_INC_KAYA — dùng BASE_TENSION_QUANTA >> 1",
    "= 50;":  "AXIS_THRESHOLD_HI — dùng công thức từ hằng số gốc",
    "= -50;": "AXIS_THRESHOLD_LO — dùng -AXIS_THRESHOLD_HI",
    "= 100;": "RESONANCE_PEAK_THRESHOLD — dùng RESONANCE_MAX * 3 / 4",
    "= -100;":"VITAL_SAP_MIN — dùng TRAUMA_MIN * 3 / 4",
    "= 120;": "TENSION_VOW_120 — dùng RESONANCE_MAX - TRAUMA_DELTA",
    "= 576;": "TENSION_THRESHOLD_576 — dùng công thức từ TENSION_MAX * DRAWER_COUNT",
    "= 30;":  "DRAWER_THRESHOLD_30 — dùng RESONANCE_MAX / INVARIANT_PILLARS",
    "= 200;": "SHUNYATA_VOID_200 — dùng TENSION_MAX - BASE_TENSION_QUANTA",
    "= 64;":  "TRAUMA_DELTA — dùng RESONANCE_MAX >> 1",
}

# Con số ĐƯỢC PHÉP hardcode (Bất Biến Vũ Trụ + Wire Format)
ALLOWED_LITERALS = {"127", "-127", "255", "254", "32", "31", "10", "6", "4", "25", "2"}
# Note: "10" và "6" ở đây là AXIS_COUNT=10, DRAWER_COUNT=6 (topology), KHÔNG phải physiology

def main():
    try:
        with open(TARGET, "r") as f:
            lines = f.readlines()
    except FileNotFoundError:
        print(f"❌ Không tìm thấy {TARGET}")
        sys.exit(1)

    in_physiology = False
    violations = []

    for i, line in enumerate(lines, 1):
        stripped = line.strip()
        if "namespace physiology" in stripped:
            in_physiology = True
            continue
        if in_physiology and stripped == "}":
            in_physiology = False
            continue
        
        if not in_physiology:
            continue
        
        # Tìm pattern: inline constexpr int XXX = <NUMBER>;
        match = re.search(r'=\s*(-?\d+)\s*;', stripped)
        if not match:
            continue
        
        literal = match.group(0).replace(" ", "").replace("\t", "")
        # Normalize: "=-50;" → "= -50;"
        literal_norm = f"= {match.group(1)};"
        
        for forbidden, reason in FORBIDDEN_LITERALS.items():
            if forbidden.replace(" ", "") == literal:
                violations.append({
                    "line": i,
                    "code": stripped,
                    "reason": reason
                })

    # Kiểm tra BASE_TENSION_QUANTA đã tồn tại chưa
    has_base = any("BASE_TENSION_QUANTA" in line for line in lines)

    print("=" * 70)
    print("🔪 MÁY CHÉM HARDCODE SINH LÝ (zen_mandala.hpp::physiology)")
    print("=" * 70)

    if not has_base:
        print("\n⚠️  THIẾU BASE_TENSION_QUANTA — Hằng số gốc chưa được khai báo!")

    if violations:
        print(f"\n❌ PHÁT HIỆN {len(violations)} TỘI TRẠNG HARDCODE:\n")
        for v in violations:
            print(f"  🩸 Dòng {v['line']}: {v['code']}")
            print(f"     → Giải pháp: {v['reason']}\n")
        print("=" * 70)
        print(f"📊 TỘI TRẠNG: {len(violations)}/16 hardcode sinh lý còn sống")
        print("❌ PHÁN QUYẾT: TỬ HÌNH! Diệt hardcode trước khi tiếp tục.")
        print("=" * 70)
        sys.exit(1)
    else:
        print(f"\n✅ Sạch sẽ! 0/16 hardcode sinh lý còn sống.")
        if has_base:
            print("✅ BASE_TENSION_QUANTA đã tồn tại.")
        print("=" * 70)
        print("🕯️ ÁNH SÁNG SUNYATA. Không còn ma số trong physiology.")
        print("=" * 70)
        sys.exit(0)

if __name__ == "__main__":
    main()
