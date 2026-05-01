import subprocess
import time
import struct

p = subprocess.Popen(["./build/f0"], stdout=subprocess.PIPE)
time.sleep(0.1) # Wait for it to boot and run a few ticks
p.terminate()

with open("/dev/shm/citta_alaya.bin", "rb") as f:
    data = f.read()

count = 0
for i in range(len(data)//8):
    chunk = data[i*8:(i+1)*8]
    cx, cy, mass, is_queen, pad = struct.unpack('<HHhBB', chunk)
    if mass > 0 or is_queen > 0:
        print(f"Cell {i}: mass={mass} queen={is_queen}")
        count += 1
print(f"Count: {count}")
