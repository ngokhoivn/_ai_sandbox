import re

with open("citta/formula_registry.hpp", "r") as f:
    content = f.read()

# Delete anything from "// [EVO-63] Đồng Hồ Ngoại Di Truyền" to the end of the file
idx = content.find("// [EVO-63] Đồng Hồ Ngoại Di Truyền")
if idx != -1:
    content = content[:idx]

with open("citta/formula_registry.hpp", "w") as f:
    f.write(content)

