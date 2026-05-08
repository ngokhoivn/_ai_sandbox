with open("khandha/alaya/kaya_alaya_bija.cpp", "r") as f:
    c = f.read()

c = c.replace("SmritiChakra::DbPage", "DbPage")
c = c.replace("SmritiChakra::MemPage", "MemPage")

char_lut_str = "static const uint8_t CHAR_LUT[256] = {"
for i in range(256):
    val = "ACT_PRIM"
    if chr(i) in [' ', '\t', '\r', '\n']: val = "ACT_NONE"
    elif chr(i) == '{': val = "ACT_OPEN_OBJ"
    elif chr(i) == '}': val = "ACT_CLOSE_OBJ"
    elif chr(i) == '[': val = "ACT_OPEN_ARR"
    elif chr(i) == ']': val = "ACT_CLOSE_ARR"
    elif chr(i) == '"': val = "ACT_STR"
    elif chr(i) == ':': val = "ACT_COLON"
    elif chr(i) == ',': val = "ACT_COMMA"
    char_lut_str += val + ","
char_lut_str += "};"

import re
c = re.sub(r'static const uint8_t CHAR_LUT\[256\].*?ACT_COMMA\};', char_lut_str, c, flags=re.DOTALL)

with open("khandha/alaya/kaya_alaya_bija.cpp", "w") as f:
    f.write(c)

