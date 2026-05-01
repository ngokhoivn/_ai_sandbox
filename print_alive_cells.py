import struct
import subprocess

p = subprocess.Popen(["./build/f0"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
for _ in range(5):
    data = p.stdout.read(32)
p.terminate()

with open("/dev/shm/citta_alaya.bin", "rb") as f:
    data = f.read()

count = 0
for i in range(len(data)//8):
    chunk = data[i*8:(i+1)*8]
    cx, cy, mass, is_queen, pad = struct.unpack('<HHhBB', chunk)
    if mass != 0:
        print(f"Cell {i} is alive! mass={mass} queen={is_queen}")
        count += 1
print(f"Total alive in alaya: {count}")
