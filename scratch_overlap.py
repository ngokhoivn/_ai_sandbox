import re
from collections import defaultdict

with open("citta/formula_registry.hpp", "r") as f:
    content = f.read()

# Find all formulas and their arguments
pattern = re.compile(r'static inline (?:struct [A-Za-z0-9_]+|int32_t|int|void) (citta_formula_[A-Za-z0-9_]+)\s*\((.*?)\)', re.DOTALL)

formulas = pattern.findall(content)

# Define categories
categories = {
    "TENSION": ["tension", "manas", "panic", "stress", "agony"],
    "OJAS": ["ojas", "feed", "hunger", "starve"],
    "RESERVE": ["reserve", "res", "epigenetic"],
    "SCAR": ["scar", "damage", "trauma", "cripple", "burn", "mutilation"],
    "SCENT": ["scent", "phero", "trail", "courtship", "emission", "leak"],
    "SIZE": ["size", "radius", "growth", "atrophy"],
    "VELOCITY": ["velocity", "speed", "kinetic", "force", "drag", "flight"]
}

overlap_matrix = defaultdict(list)

for func_name, args in formulas:
    args_lower = args.lower()
    for cat, keywords in categories.items():
        if any(kw in args_lower or kw in func_name.lower() for kw in keywords):
            overlap_matrix[cat].append(func_name)

print("=== BÁO CÁO GHI ĐÈ CÔNG THỨC (OVERLAP MATRIX) ===")
for cat, funcs in overlap_matrix.items():
    print(f"\n[{cat}] ({len(funcs)} công thức tác động):")
    for func in funcs:
        print(f"  - {func}")
