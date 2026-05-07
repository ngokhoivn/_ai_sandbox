import os
import re

file_path = "/home/ngokhoi/Documents/Soulbound/citta/formula_registry.hpp"
root_dir = "/home/ngokhoi/Documents/Soulbound"

with open(file_path, "r") as f:
    content = f.read()

# Find all static inline functions
functions = re.findall(r"static inline [^{]+\s+([a-zA-Z0-9_]+)\(", content)

# Find all #define constants
defines = re.findall(r"#define\s+([a-zA-Z0-9_]+)\s+", content)

def is_used(symbol):
    # Exclude formula_registry.hpp, .git, build, __pycache__, and docs
    cmd = f'grep -r "{symbol}" "{root_dir}" --exclude="formula_registry.hpp" --exclude-dir=".git" --exclude-dir="build" --exclude-dir="__pycache__" --exclude-dir="docs"'
    result = os.popen(cmd).read().strip()
    return bool(result)

unused_functions = [f for f in functions if not is_used(f)]
unused_defines = [d for d in defines if d != "CITTA_FORMULA_REGISTRY_HPP" and not is_used(d)]

print("UNUSED FUNCTIONS:")
for f in unused_functions:
    print(f)

print("\nUNUSED DEFINES:")
for d in unused_defines:
    print(d)
