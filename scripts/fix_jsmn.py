with open("khandha/alaya/kaya_alaya_bija.cpp", "r") as f:
    c = f.read()

c = c.replace(".jsmn.jsmn.", ".jsmn.")
c = c.replace("->jsmn.jsmn.", "->jsmn.")

with open("khandha/alaya/kaya_alaya_bija.cpp", "w") as f:
    f.write(c)
