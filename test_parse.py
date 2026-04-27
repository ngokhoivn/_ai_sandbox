import re
text = "[PHOTO] X = 0, Y = 0 | CYC=123 | F=[" + ",".join([str(i) for i in range(256)]) + "]\n"
f_match = re.search(r'F=\[(.*?)\]', text)
if f_match:
    print("MATCHED!")
    friction_field = [int(x) for x in f_match.group(1).split(',')]
    print("LEN:", len(friction_field))
    print("FIRST 5:", friction_field[:5])
else:
    print("NO MATCH")
