with open("khandha/alaya/kaya_alaya_bija.cpp", "r") as f:
    c = f.read()

# Replace struct members
c = c.replace("->start", "->jsmn.start")
c = c.replace("->end", "->jsmn.end")
c = c.replace("->size", "->jsmn.size")
c = c.replace("->parent", "->jsmn.parent")
c = c.replace("->type", "->jsmn.type")
c = c.replace(".start", ".jsmn.start")
c = c.replace(".end", ".jsmn.end")
c = c.replace(".size", ".jsmn.size")
c = c.replace(".parent", ".jsmn.parent")
c = c.replace(".type", ".jsmn.type")

# Fix dummy initialization
c = c.replace("SatiTensionNode dummy;", "SatiTensionNode dummy = {0};")
c = c.replace("SatiTensionNode dummy_parent;", "SatiTensionNode dummy_parent = {0};")

with open("khandha/alaya/kaya_alaya_bija.cpp", "w") as f:
    f.write(c)

