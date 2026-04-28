#!/usr/bin/env python3
"""
audit_runner.py — Máy Chém cho viveka_gabhira_v1 Probe
=======================================================
Mục đích: Đọc output của runner.c, xác nhận tính hợp lệ vật lý.
Exit Code 0 = GREEN  → dữ liệu tin được, có thể tiến hành A17 v2 + Vipaka merge.
Exit Code 1 = RED    → tìm nguyên nhân trước khi chạm vào bất kỳ SSOT nào.

Dùng:
  # Chạy trực tiếp từ ADB:
  adb shell /data/local/tmp/runner | python3 audit_runner.py

  # Hoặc từ file log đã lưu:
  python3 audit_runner.py --file probe_output.txt

  # Desktop test:
  ./_ai_sandbox/a50_adaptive_topology/runner_x86 | python3 audit_runner.py
"""

import sys
import os

# ─── Invariants (NHÓM ĐỎ — phải khớp với runner.c) ─────────────────────
DRAWER_COUNT       = 6
DEPTH_MAX          = 7
BUDGET_NS_TOTAL    = 33_000_000   # 33ms
MIN_VIABLE_DEPTH   = 1            # thực thể phải sống được ít nhất 1 tầng
MAX_VIABLE_DEPTH   = DEPTH_MAX
MAX_LAT_NS         = BUDGET_NS_TOTAL  # latency 1 tầng không được vượt tổng budget
MIN_FREE_RAM_MB    = 32           # < 32MB RAM = hardware không hợp lệ để test

# ─── Parse ──────────────────────────────────────────────────────────────
def parse_probe(lines):
    """Trích xuất KEY=VALUE từ output của runner.c."""
    data = {}
    for line in lines:
        line = line.strip()
        if '=' in line:
            key, _, val = line.partition('=')
            v = val.strip()
            if v.lstrip('-').isdigit():
                data[key.strip()] = int(v)
            else:
                data[key.strip()] = v
    return data

# ─── Máy Chém: 7 Cửa Kiểm Toán ─────────────────────────────────────────
def audit(data):
    errors   = []
    warnings = []

    # Cửa 1: Probe hoàn tất
    if data.get('PROBE_END') != 'OK':
        errors.append("GATE-1 FAIL: PROBE_END != OK — runner.c bị abort giữa chừng.")

    # Cửa 2: RAM đủ để test
    free_ram = data.get('FREE_RAM_MB', 0)
    if free_ram < MIN_FREE_RAM_MB:
        errors.append(f"GATE-2 FAIL: FREE_RAM_MB={free_ram} < {MIN_FREE_RAM_MB} — hardware quá yếu.")
    else:
        print(f"  GATE-2 OK: FREE_RAM_MB={free_ram}")

    # Cửa 3: Có ít nhất 1 tầng viable
    viable_depth = data.get('VIABLE_DEPTH', 0)
    if viable_depth < MIN_VIABLE_DEPTH:
        errors.append(f"GATE-3 FAIL: VIABLE_DEPTH={viable_depth} — thực thể không sống được tầng nào.")
    elif viable_depth > MAX_VIABLE_DEPTH:
        errors.append(f"GATE-3 FAIL: VIABLE_DEPTH={viable_depth} > DEPTH_MAX={DEPTH_MAX} — số vô lý.")
    else:
        print(f"  GATE-3 OK: VIABLE_DEPTH={viable_depth}")

    # Cửa 4: active_cells > 0
    active_cells = data.get('ACTIVE_CELLS', 0)
    if active_cells == 0:
        errors.append("GATE-4 FAIL: ACTIVE_CELLS=0 — không có cell nào sống.")
    else:
        print(f"  GATE-4 OK: ACTIVE_CELLS={active_cells}")

    # Cửa 5: EPOCH_THRESHOLD > 0 (A47 safeguard đã chạy đúng)
    epoch_threshold = data.get('EPOCH_THRESHOLD', 0)
    if epoch_threshold == 0:
        errors.append("GATE-5 FAIL: EPOCH_THRESHOLD=0 — A47 void padding không hoạt động.")
    else:
        # Kiểm tra công thức: threshold phải = active_cells * (FAN_OUT-DRAWER_COUNT)/FAN_OUT
        expected = active_cells * (10 - DRAWER_COUNT) // 10
        if abs(epoch_threshold - expected) > 1:  # tolerance ±1 do integer div
            warnings.append(
                f"GATE-5 WARN: EPOCH_THRESHOLD={epoch_threshold} != expected={expected}. "
                f"Kiểm tra lại safe_fan_out trong runner.c."
            )
        else:
            print(f"  GATE-5 OK: EPOCH_THRESHOLD={epoch_threshold} (expected~{expected})")

    # Cửa 6: Latency từng tầng hợp lý (không bằng 0, không > budget tổng)
    budget_per_tier = data.get('BUDGET_PER_TIER_NS', BUDGET_NS_TOTAL // DEPTH_MAX)
    for d in range(DEPTH_MAX):
        lat_key = f"  LAT_NS"
        # Tìm latency của tầng d trong data (key format từ runner.c)
        tier_lat_key = None
        for k in data:
            if f'TIER_{d}' in k or f'TIER {d}' in k:
                tier_lat_key = k
        # Skip nếu không tìm thấy (tầng không viable, không được probe đủ)
        lat = data.get(f'TIER_{d}  LAT_NS', None)
        if lat is None:
            continue
        if lat == 0:
            warnings.append(f"GATE-6 WARN: TIER_{d} LAT_NS=0 — clock resolution quá thô, N_SAMPLE cần tăng.")
        elif lat > MAX_LAT_NS:
            errors.append(f"GATE-6 FAIL: TIER_{d} LAT_NS={lat} > MAX={MAX_LAT_NS} — hardware này không dùng được.")

    # Cửa 7: Budget per tier đã được probe đúng
    if budget_per_tier != BUDGET_NS_TOTAL // DEPTH_MAX:
        warnings.append(
            f"GATE-7 WARN: BUDGET_PER_TIER_NS={budget_per_tier} != "
            f"expected={BUDGET_NS_TOTAL // DEPTH_MAX}. "
            f"Kiểm tra DEPTH_MAX trong runner.c."
        )
    else:
        print(f"  GATE-7 OK: BUDGET_PER_TIER_NS={budget_per_tier}")

    return errors, warnings

# ─── Main ────────────────────────────────────────────────────────────────
def main():
    # Đọc input
    if '--file' in sys.argv:
        idx = sys.argv.index('--file')
        with open(sys.argv[idx + 1]) as f:
            lines = f.readlines()
    else:
        lines = sys.stdin.readlines()

    print("=" * 60)
    print("VIVEKA_GABHIRA AUDIT — Máy Chém Bằng Chứng Vật Lý")
    print("=" * 60)

    data = parse_probe(lines)

    # In raw data để debug
    print("\n[RAW OUTPUT từ runner.c]")
    for line in lines:
        print(" ", line.rstrip())

    print("\n[AUDIT GATES]")
    errors, warnings = audit(data)

    # Kết quả
    print("\n" + "=" * 60)
    if warnings:
        print("⚠️  WARNINGS:")
        for w in warnings:
            print(f"  {w}")

    if errors:
        print("\n🩸 NARAKA AUDIT: ĐỎ — EXIT CODE 1")
        print("Các lỗi sau ngăn không cho sửa SSOT:")
        for e in errors:
            print(f"  ❌ {e}")
        print("\nKHÔNG được phép chạm vào A17 v2, Vipaka, hay bất kỳ SSOT nào.")
        sys.exit(1)
    else:
        print("\n✅ NARAKA AUDIT: XANH — EXIT CODE 0")
        print(f"  VIABLE_DEPTH   = {data.get('VIABLE_DEPTH', '?')}")
        print(f"  ACTIVE_CELLS   = {data.get('ACTIVE_CELLS', '?')}")
        print(f"  EPOCH_THRESHOLD= {data.get('EPOCH_THRESHOLD', '?')}")
        print(f"  FREE_RAM_MB    = {data.get('FREE_RAM_MB', '?')}")
        print("\nĐủ bằng chứng vật lý để:")
        print("  → Merge A17 v2 (SANDBOX_A17.md)")
        print("  → Merge Vipaka reconstruction (SANDBOX_VIPAKA.md)")
        print("  → Xóa MANDALA_DEPTH + MANDALA_FAN_OUT khỏi samsara_matrix.json")
        sys.exit(0)

if __name__ == '__main__':
    main()
