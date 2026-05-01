#!/usr/bin/env python3
"""
🔥 SSOT CALCULATOR — Giải phương trình samsara_matrix.json
Đọc JSON, phân giải mọi biểu thức tham chiếu chéo, in ra bảng số thực.
Dùng làm công cụ kiểm toán trước khi sửa code.

Usage:
  python3 naraka/ssot_calculator.py                    # In toàn bộ
  python3 naraka/ssot_calculator.py PHYSIOLOGY         # In 1 section
  python3 naraka/ssot_calculator.py BIRTH              # Grep keyword
  python3 naraka/ssot_calculator.py --audit             # Kiểm toán sinh sản
"""
import json, sys, os, re

MATRIX_PATH = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "samsara_matrix.json")

def load_matrix():
    with open(MATRIX_PATH) as f:
        return json.load(f)

def resolve_all(matrix):
    """Resolve all cross-references into concrete integers."""
    # Build flat namespace: topology::KEY → value, physiology::KEY → value, etc.
    ns = {}
    section_map = {
        "TOPOLOGY": "topology",
        "PHYSIOLOGY": "physiology",
        "BARDO": "bardo",
        "SYSTEM": "system",
        "DEBUG": "debug",
        "DOMAIN": "domain",
        "OPCODE": "opcode",
        "SYNC": "sync",
    }
    
    # Pass 1: collect all raw values
    raw = {}
    for section, prefix in section_map.items():
        if section not in matrix:
            continue
        for key, val in matrix[section].items():
            fqn = f"{prefix}::{key}"
            raw[fqn] = val
            raw[key] = val  # also store without prefix
    
    # Pass 2: resolve iteratively (max 10 rounds)
    resolved = {}
    for round_i in range(10):
        progress = False
        for fqn, val in raw.items():
            if fqn in resolved:
                continue
            if isinstance(val, (int, float)):
                resolved[fqn] = int(val)
                progress = True
                continue
            if isinstance(val, str):
                expr = val
                # Replace all namespace::KEY references with resolved values
                def replacer(m):
                    ref = m.group(0)
                    if ref in resolved:
                        return str(resolved[ref])
                    # Try without prefix
                    short = ref.split("::")[-1] if "::" in ref else ref
                    if short in resolved:
                        return str(resolved[short])
                    return ref
                
                expr = re.sub(r'[a-z_]+::[A-Z_]+', replacer, expr)
                # Also replace bare UPPERCASE refs
                expr = re.sub(r'\b([A-Z][A-Z_0-9]+)\b', replacer, expr)
                
                # Try to evaluate
                try:
                    # Handle hex strings like "0xFF"
                    if expr.strip().startswith("0x") or expr.strip().startswith("0X"):
                        result = int(expr.strip(), 16)
                    else:
                        result = int(eval(expr))
                    resolved[fqn] = result
                    progress = True
                except:
                    pass  # unresolvable this round
        
        if not progress:
            break
    
    # Collect unresolved
    unresolved = {}
    for fqn, val in raw.items():
        if fqn not in resolved:
            unresolved[fqn] = val
    
    return resolved, unresolved

def print_section(matrix, resolved, section_name, filter_key=None):
    section_map = {
        "TOPOLOGY": "topology",
        "PHYSIOLOGY": "physiology",
        "BARDO": "bardo",
        "SYSTEM": "system",
        "DEBUG": "debug",
        "DOMAIN": "domain",
        "OPCODE": "opcode",
        "SYNC": "sync",
    }
    
    if section_name not in matrix:
        return
    
    prefix = section_map.get(section_name, section_name.lower())
    print(f"\n{'═'*70}")
    print(f"  {section_name}")
    print(f"{'═'*70}")
    
    items = matrix[section_name].items()
    max_key_len = max(len(k) for k, _ in items) if items else 0
    
    for key, raw_val in items:
        fqn = f"{prefix}::{key}"
        if filter_key and filter_key.upper() not in key.upper():
            continue
        
        val = resolved.get(fqn, "???")
        raw_str = str(raw_val)
        
        if isinstance(raw_val, (int, float)) and int(raw_val) == val:
            # Literal value, no expression
            print(f"  {key:<{max_key_len}} = {val}")
        else:
            # Expression was resolved
            print(f"  {key:<{max_key_len}} = {val:<8}  ← {raw_str}")

def audit_birth(resolved):
    """Kiểm toán chuỗi sinh sản bằng số thực."""
    print(f"\n{'🔴'*35}")
    print(f"  KIỂM TOÁN SINH SẢN (Birth Pipeline Audit)")
    print(f"{'🔴'*35}\n")
    
    # Gather key values
    def g(key):
        for fqn, v in resolved.items():
            if fqn.endswith(f"::{key}") or fqn == key:
                return v
        return None
    
    void_filled = g("VOID_FILLED") or 255
    half_reserve = g("HALF_RESERVE") or 128
    zeno = g("ZENO_SCAR_FLOOR") or 63
    birth_density_max = g("BIRTH_DENSITY_MAX")
    gestation_ticks = g("GESTATION_TICKS")
    t6_penalty = g("T6_PENALTY")
    boot_grace = g("BOOT_GRACE_TICKS")
    feed_rate = g("METABOLISM_FEED_RATE")
    starve_rate = g("METABOLISM_STARVE_RATE")
    excretion_shift = g("EXCRETION_SHIFT")
    excretion_cost_shift = g("EXCRETION_COST_SHIFT")
    piston = g("PISTON_FACTOR")
    shunyata_inc = g("SHUNYATA_VOID_INC")
    cakkhu_w = g("CAKKHU_W") or 416
    cell_size = g("CELL_ALIGNMENT_SIZE") or 32
    
    print(f"  ┌─ SINH TỒN ─────────────────────────────────────")
    print(f"  │ VOID_FILLED (No tối đa)        = {void_filled}")
    print(f"  │ HALF_RESERVE (Ngưỡng courtship) = {half_reserve}")
    print(f"  │ ZENO_SCAR_FLOOR                 = {zeno}")
    print(f"  │ METABOLISM_FEED_RATE (+/tick)    = {feed_rate}")
    print(f"  │ METABOLISM_STARVE_RATE (-/tick)  = {starve_rate}")
    print(f"  │")
    
    # Excretion drain calculation
    if excretion_shift and excretion_cost_shift:
        # When reserve=255: excretion = 255>>3 = 31, cost = 31>>2 = 7
        max_excretion = void_filled >> excretion_shift
        max_cost = max_excretion >> excretion_cost_shift
        print(f"  │ EXCRETION_SHIFT                 = {excretion_shift}")
        print(f"  │ → Max excretion (reserve=255)   = {void_filled}>>{excretion_shift} = {max_excretion}")
        print(f"  │ → Max cost (drain/tick)          = {max_excretion}>>{excretion_cost_shift} = {max_cost}")
        net_gain = feed_rate - max_cost if feed_rate else 0
        print(f"  │ → Net gain when eating (feed-cost) = {feed_rate} - {max_cost} = {net_gain}")
        if net_gain <= 0:
            print(f"  │ ⛔ CẢNH BÁO: Cell ăn chậm hơn ỉa! Không bao giờ no!")
    
    print(f"  │")
    print(f"  ├─ SINH SẢN ──────────────────────────────────────")
    print(f"  │ BIRTH_DENSITY_MAX (Cổng mật độ)  = {birth_density_max}")
    print(f"  │ GESTATION_TICKS (Cooldown đẻ)    = {gestation_ticks}")
    print(f"  │ SHUNYATA_VOID_INC (Tension/tick) = {shunyata_inc}")
    
    if gestation_ticks:
        print(f"  │ → Cooldown đẻ = {gestation_ticks} ticks ≈ {gestation_ticks/30:.1f}s")
    
    print(f"  │")
    print(f"  ├─ T6 CANNIBALISM ────────────────────────────────")
    print(f"  │ T6_PENALTY                       = {t6_penalty}")
    print(f"  │ PISTON_FACTOR                    = {piston}")
    if t6_penalty and piston:
        crush = t6_penalty // piston
        print(f"  │ → crush_pressure khi density>{zeno} = {t6_penalty}/{piston} = {crush}")
        print(f"  │ → Tension cần để chết            = 255")
        if crush >= 255:
            print(f"  │ ⛔ CHẾT NGAY 1 TICK sau khi hết grace!")
    
    print(f"  │")
    print(f"  ├─ BOOT ──────────────────────────────────────────")
    print(f"  │ BOOT_GRACE_TICKS                 = {boot_grace}")
    if boot_grace:
        print(f"  │ → Grace period = {boot_grace} ticks ≈ {boot_grace/30:.1f}s")
    print(f"  │ Initial reserve (current code)   = {zeno}")
    print(f"  │ → Ticks để drain về 0             = {zeno}//{starve_rate} = {zeno//starve_rate if starve_rate else '?'} ticks")
    if starve_rate and boot_grace:
        drain_ticks = zeno // starve_rate
        if drain_ticks < boot_grace:
            print(f"  │ ✅ Grace > drain → có thời gian spread")
        else:
            print(f"  │ ⛔ Drain xong trước khi grace hết!")
    
    print(f"  │")
    
    # Spawn density check
    pop_size = cell_size * 3 + 4  # = 100
    map_step = 4  # sizeof(int)
    map_w = cell_size * 2
    grid_cols = map_w // map_step
    grid_rows = (pop_size + grid_cols - 1) // grid_cols
    print(f"  ├─ SPAWN GEOMETRY ─────────────────────────────────")
    print(f"  │ Pop size                         = {pop_size}")
    print(f"  │ Grid (map_w={map_w}, step={map_step})  = {grid_cols} cols")
    print(f"  │ → {pop_size} cells in {grid_cols}×{grid_rows} grid")
    print(f"  │ → Avg density per cell ≈ {pop_size // max(grid_cols * grid_rows,1)}")
    print(f"  │ → vs BIRTH_DENSITY_MAX           = {birth_density_max}")
    if pop_size > (grid_cols * grid_rows):
        print(f"  │ ⛔ Nhiều cell hơn số ô grid! Density chồng chất!")
    
    # Timeline simulation
    print(f"  │")
    print(f"  └─ TIMELINE MÔ PHỎNG ─────────────────────────────")
    reserve = zeno  # initial
    for tick in range(20):
        in_grace = tick < (boot_grace or 0)
        # Assume ojas < 0 (T6 active when not in grace)
        if in_grace:
            ojas_sign = 1  # grace protects, assume some ojas from map
            reserve = min(reserve + feed_rate, void_filled)
        else:
            reserve = max(reserve - starve_rate, 0)
        
        marker = ""
        if reserve >= void_filled:
            marker = " ← OVERFED! Có thể đẻ"
        elif reserve >= half_reserve:
            marker = " ← Phát courtship"
        elif reserve == 0:
            marker = " ← CHẾT ĐÓI"
        print(f"    Tick {tick:3d}: reserve={reserve:3d}{' [GRACE]' if in_grace else ''}{marker}")
        if reserve == 0 and not in_grace:
            print(f"    ... (chết đói từ đây)")
            break


if __name__ == "__main__":
    matrix = load_matrix()
    resolved, unresolved = resolve_all(matrix)
    
    args = sys.argv[1:]
    
    if "--audit" in args:
        audit_birth(resolved)
        sys.exit(0)
    
    filter_key = None
    filter_section = None
    
    for arg in args:
        if arg.startswith("--"):
            continue
        # Check if it's a section name
        if arg.upper() in matrix:
            filter_section = arg.upper()
        else:
            filter_key = arg
    
    sections = [filter_section] if filter_section else list(matrix.keys())
    
    for section in sections:
        print_section(matrix, resolved, section, filter_key)
    
    if unresolved:
        print(f"\n⚠️  {len(unresolved)} giá trị chưa giải được:")
        for fqn, val in unresolved.items():
            if "::" in fqn:  # Only show prefixed ones
                print(f"  {fqn} = {val}")
