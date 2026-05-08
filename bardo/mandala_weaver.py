#!/usr/bin/env python3
# mandala_weaver.py — Dệt Ma Trận từ SSOT
# INV: A43, INV-EARTH-028
# Input:  samsara_matrix.json (root)
# Output: bardo/ssot_constants.h + citta/rupa_mandala.hpp

import os
import json

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)  # Soulbound/
MATRIX_PATH = os.path.join(ROOT_DIR, "samsara_matrix.json")
SSOT_H_OUT = os.path.join(ROOT_DIR, "bardo", "ssot_constants.h")
HPP_OUT = os.path.join(ROOT_DIR, "citta", "rupa_mandala.hpp")

# ============================================================================
# COMMENTS — Đi kèm hằng số (Gốc C probe, convention, etc.)
# ============================================================================
# Section → prefix map cho ssot_constants.h (#define cần prefix tránh clash)
SSOT_PREFIX = {
    "DOMAIN": "DOMAIN_",
    "OPCODE": "OPCODE_",
    "SYNC": "SYNC_",
}

SSOT_COMMENTS = {
    "INSTINCT_COUNT":         "Convention Gốc C: 3 trục bản năng (0,5,6)",
    "CROWDING_PENALTY_ALPHA": "Gốc C (probe): hệ số đàn áp mật độ kiến",
    "GRAVITY_SHIFT":          "Convention: >> 4 = ÷16",
    "DEATH_APOPTOSIS_MAX":    "254 = TENSION_MAX - 1",
}

# Hằng số bổ sung — KHÔNG có trong samsara_matrix.json nhưng cần cho Bardo
SSOT_EXTRAS = """
// ===== MATH (vật lý bất biến — Gốc A) =====
#define KARMA_Q16_ONE              65536
#define KARMA_Q16_HALF             32768
#define KARMA_PI                   205887
#define KARMA_TWO_PI               411775

// ===== BARDO THRESHOLD (derived from PHYSIOLOGY) =====
#define VACA_TENSION_THRESHOLD     95   // RESONANCE_MAX * 3 / 4
#define AMOEBA_RENDER_THRESHOLD       128  // RESONANCE_MAX + 1
#define CLOUD_RATE_LIMIT           (SOLAR_EVAP_BASE * CAKKHU_W)


// ===== SROTRA FFT (Whisper=400 samples, FFT buffer=512 padded) =====
#define SROTA_N_FFT                400
#define SROTA_SAMPLE_RATE          16000
#define SROTA_HOP_LENGTH           160

// ===== MOTOR & VACA =====
#define MAX_MOTORS                 4
#define PROTOCOL_SPEED             80
#define VACA_CTRL_MAX              16
#define VACA_PCM_MAX               128

// ===== RUNNER =====
#define DEPTH_MAX                  7
#define N_SAMPLE                   10000
#define BUDGET_NS_TOTAL            33000000ULL

// ===== PHEROMONE PROTOCOL =====
#define PACKET_OFFSET_DRAWER       (PACKET_OFFSET_AXIS + AXIS_COUNT)
#define DOMAIN_PHEROMONE           160
#define OPCODE_PHEROMONE_HEARTBEAT 161
"""


def is_int_literal(val):
    """Value là integer literal (không phải string formula)."""
    return isinstance(val, int)


def emit_ssot_h(matrix):
    """Sinh ssot_constants.h — thuần #define, chỉ integer literals.
    String formulas bỏ qua (chỉ emit vào rupa_mandala.hpp bằng C++ constexpr).
    """
    lines = [
        "// ssot_constants.h — Nguồn Sự Thật Duy Nhất cho toàn bộ hệ thống",
        "// AUTO-GENERATED bởi mandala_weaver.py từ samsara_matrix.json",
        "// CẤM sửa tay. CẤM typedef. CẤM struct. Chỉ #define.",
        "#pragma once",
        "",
        "#ifndef SSOT_CONSTANTS_H",
        "#define SSOT_CONSTANTS_H",
        "",
    ]
    for section, items in matrix.items():
        prefix = SSOT_PREFIX.get(section, "")
        lines.append(f"// ===== {section} (samsara_matrix.json:{section}) =====")
        for key, val in items.items():
            if is_int_literal(val):
                suffix = "ULL" if val > 2**31 else ""
                comment = SSOT_COMMENTS.get(key, "")
                comment_str = f"  // {comment}" if comment else ""
                name = f"{prefix}{key}"
                pad = max(30 - len(name), 1)
                lines.append(f"#define {name}{' ' * pad}{val}{suffix}{comment_str}")
        lines.append("")
    # Bổ sung hằng số thủ công (MATH, FFT, MOTOR, etc.)
    lines.append(SSOT_EXTRAS)
    lines.append("#endif // SSOT_CONSTANTS_H")
    lines.append("")
    return "\n".join(lines)


def emit_rupa_hpp(matrix):
    """Sinh rupa_mandala.hpp — C++ namespace constexpr.
    String formulas → C++ expressions (JSON '.' → C++ '::').
    Integer literals → inline constexpr int.
    """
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
                # String formula → C++ expression
                cpp_expr = val.replace(".", "::")
                lines.append(f"    inline constexpr auto {key} = {cpp_expr};")
            elif isinstance(val, int) and val > 2**31:
                lines.append(
                    f"    inline constexpr unsigned long long {key} = {val}ULL;"
                )
            else:
                lines.append(f"    inline constexpr int {key} = {val};")
        lines.append("}")
    lines.append("} // namespace matrix")
    lines.append("")
    lines.append("namespace config {")
    lines.append(
        "    // [A17-V2] Topology nay do Page Arena probe runtime. "
        "Không còn trần compile-time."
    )
    lines.append("} // namespace config")
    lines.append("} // namespace zen")
    lines.append("")
    lines.append("#endif // SOULBOUND_ZEN_MANDALA_HPP")
    lines.append("")
    return "\n".join(lines)


def main():
    if not os.path.exists(MATRIX_PATH):
        print(f"❌ KHÔNG TÌM THẤY {MATRIX_PATH}")
        return 1

    with open(MATRIX_PATH, "r", encoding="utf-8") as f:
        matrix = json.load(f)

    # Nhánh 1: ssot_constants.h (thuần #define — Bardo + Kaya ngoại biên)
    ssot_content = emit_ssot_h(matrix)
    with open(SSOT_H_OUT, "w", encoding="utf-8") as f:
        f.write(ssot_content)
    print(f"✅ {SSOT_H_OUT}")

    # Nhánh 2: rupa_mandala.hpp (C++ constexpr — Citta Core)
    hpp_content = emit_rupa_hpp(matrix)
    with open(HPP_OUT, "w", encoding="utf-8") as f:
        f.write(hpp_content)
    print(f"✅ {HPP_OUT}")

    print("🌈 Mandala Weaver hoàn tất. SSOT đã lan tỏa.")
    return 0


if __name__ == "__main__":
    exit(main())
