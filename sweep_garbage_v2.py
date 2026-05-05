import re

dead_formulas = [
    'citta_formula_ojas_weighted', 
    'citta_formula_inertia_ema', 
    'citta_formula_movement_speed', 
    'citta_formula_pheromone_decay', 
    'citta_formula_chained_max_4dir', 
    'citta_formula_jitter_fallback', 
    'citta_formula_nadi_hue', 
    'citta_formula_rose_wing'
]

with open("citta/formula_registry.hpp", "r") as f:
    content = f.read()

for formula in dead_formulas:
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
    
    content = content[:start_idx] + content[idx:]

with open("citta/formula_registry.hpp", "w") as f:
    f.write(content)

