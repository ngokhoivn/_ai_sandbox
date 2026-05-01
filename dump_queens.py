import os
import struct

with open("/dev/shm/queen_spawn.bin", "rb") as f:
    data = f.read()

n_queens = data[0]
print(f"n_queens: {n_queens}")
