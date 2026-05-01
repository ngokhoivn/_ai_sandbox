import re

with open("citta/alaya_vijnana.hpp", "r") as f:
    content = f.read()

# We need to remove the lines from `namespace config {` down to `} // namespace config`
# It's at line 113 to 318
pattern = r"namespace config \{.*?} // namespace config"
content = re.sub(pattern, "", content, flags=re.DOTALL)

with open("citta/alaya_vijnana.hpp", "w") as f:
    f.write(content)
