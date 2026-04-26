import os
import glob

# Search in kaya, bardo, citta
dirs = ["kaya", "bardo", "citta"]
for d in dirs:
    for root, dirs, files in os.walk(d):
        for f in files:
            if f.endswith((".h", ".hpp", ".c", ".cpp")):
                filepath = os.path.join(root, f)
                with open(filepath, "r") as file:
                    content = file.read()
                
                original = content
                # Replace includes
                content = content.replace('"kaya/karma_structs.hpp"', '"kaya/kaya_structs.hpp"')
                content = content.replace('<kaya/karma_structs.hpp>', '"kaya/kaya_structs.hpp"')
                content = content.replace('"../srota_structs.hpp"', '"../../kaya_structs.hpp"')
                content = content.replace('"../cakkhu_structs.hpp"', '"../../kaya_structs.hpp"')
                content = content.replace('"srota_structs.hpp"', '"../../kaya_structs.hpp"')
                content = content.replace('"cakkhu_structs.hpp"', '"../../kaya_structs.hpp"')
                
                if original != content:
                    with open(filepath, "w") as file:
                        file.write(content)
                    print(f"Updated {filepath}")

