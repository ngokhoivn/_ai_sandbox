import re

file_index = {}
import os
for root, _, files in os.walk("citta"):
    for file in files:
        if file.endswith(".hpp") or file.endswith(".cpp"):
            with open(os.path.join(root, file)) as f:
                file_index[os.path.join(root, file)] = f.read()

pattern = re.compile(r'static inline (?:struct [A-Za-z0-9_]+|int32_t|int|void) (citta_formula_[A-Za-z0-9_]+)\s*\(')

violations = []
formulas = []

for file_path, content in file_index.items():
    if file_path == "citta/formula_registry.hpp":
        formulas = pattern.findall(content)

dead_formulas = []
for formula in formulas:
    is_used = False
    for file_path, content in file_index.items():
        if file_path != "citta/formula_registry.hpp":
            if formula in content:
                is_used = True
                break
    if not is_used:
        dead_formulas.append(formula)

print(dead_formulas)
