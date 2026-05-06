import sys
import time
import mmap
import os
import struct

TELEMETRY_SHM = "/dev/shm/citta_telemetry.bin"

print("Waiting for SHM...")
while not os.path.exists(TELEMETRY_SHM):
    time.sleep(0.1)

print("SHM found. Monitoring population for 15 seconds...")
try:
    with open(TELEMETRY_SHM, "r+b") as f:
        mm = mmap.mmap(f.fileno(), 32)
        for i in range(30):
            mm.seek(0)
            packet = mm.read(32)
            if len(packet) >= 32 and packet[0] == 0xEE and packet[1] == 0x01: # GATEWAY_EMIT = EE, TELEMETRY_TENSION = 01 (assuming)
                citta_active_cells = (packet[16] << 16) | (packet[17] << 8) | packet[18]
                print(f"Tick {i}: Pop = {citta_active_cells}")
            time.sleep(0.5)
except Exception as e:
    print(f"Error: {e}")
