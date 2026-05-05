import mmap
import os
import struct
import time

try:
    fd = os.open("/dev/shm/citta_telemetry.bin", os.O_RDONLY)
    mm = mmap.mmap(fd, 32, access=mmap.ACCESS_READ)
    for _ in range(10):
        mm.seek(0)
        packet = mm.read(32)
        if len(packet) >= 32 and packet[0] == 0xC1 and packet[1] == 0xF0:
            active = (packet[16] << 16) | (packet[17] << 8) | packet[18]
            print(f"Active cells: {active}")
        time.sleep(0.5)
except Exception as e:
    print(e)
