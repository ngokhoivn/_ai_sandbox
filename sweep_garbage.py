import re

dead_formulas = ['citta_formula_ojas_weighted', 'citta_formula_density_crush', 'citta_formula_inertia_ema', 'citta_formula_movement_speed', 'citta_formula_pheromone_decay', 'citta_formula_chained_max_4dir', 'citta_formula_gradient_force', 'citta_formula_scent_thrust', 'citta_formula_ojas_excitement', 'citta_formula_coord_clamp', 'citta_formula_jitter_fallback', 'citta_formula_movement_thrust', 'citta_formula_ensure_min_step', 'citta_formula_cascade_select', 'citta_formula_nadi_blob_scan', 'citta_formula_nadi_blob_finalize', 'citta_formula_nadi_ema', 'citta_formula_nadi_hue', 'citta_formula_srota_error_map', 'citta_formula_srota_ctx_select', 'citta_formula_srota_safe_elems', 'citta_formula_k_genetic_drag', 'citta_formula_srota_abs_diff', 'citta_formula_rose_wing']

with open("citta/formula_registry.hpp", "r") as f:
    content = f.read()

for formula in dead_formulas:
    # Pattern to match the function definition and its body, and preceeding comments
    # This regex assumes standard brace formatting and handles nested braces
    # Actually, simpler: find "citta_formula_name", then find the next '{', then find the matching '}'
    
    # We will find the start of 'static inline ... citta_formula_...'
    # and also remove any preceding comments like "// Được thay thế..."
    
    pattern_str = r'(?:\/\/[^\n]*\n)*\s*static inline [^{]+' + formula + r'\s*\([^)]*\)\s*\{'
    match = re.search(pattern_str, content)
    if not match: continue
    
    start_idx = match.start()
    idx = match.end() - 1
    brace_count = 1
    idx += 1
    while idx < len(content) and brace_count > 0:
        if content[idx] == '{':
            brace_count += 1
        elif content[idx] == '}':
            brace_count -= 1
        idx += 1
    
    # Delete from start_idx to idx
    content = content[:start_idx] + content[idx:]

with open("citta/formula_registry.hpp", "w") as f:
    f.write(content)

