import subprocess
import struct
import time

p = subprocess.Popen(["./build/f0"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
print("Started f0")
for _ in range(3):
    data = p.stdout.read(32)
    if len(data) == 32:
        acc = (data[16] << 16) | (data[17] << 8) | data[18]
        act_seg = data[21]
        print(f"acc={acc} raw={data[16:19].hex()} act_seg={act_seg}")
p.terminate()
