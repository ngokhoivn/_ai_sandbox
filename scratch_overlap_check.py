import re

with open("citta/formula_registry.hpp", "r") as f:
    content = f.read()

pattern = re.compile(r'static inline (?:struct [A-Za-z0-9_]+|int32_t|int|void|uint8_t) (citta_formula_[A-Za-z0-9_]+)\s*\(')
formulas = pattern.findall(content)

# Check if any formula is a prefix of another
for f1 in formulas:
    for f2 in formulas:
        if f1 != f2 and f1 in f2:
            print(f"WARNING: {f1} is a substring of {f2}")
