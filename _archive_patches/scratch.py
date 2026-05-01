import sys
import os
import time
import subprocess

# Delete EEPROM to start fresh, and queen_spawn to force active_segments=1
if os.path.exists("state/.f0_eeprom.bin"):
    os.remove("state/.f0_eeprom.bin")
if os.path.exists("/dev/shm/queen_spawn.bin"):
    os.remove("/dev/shm/queen_spawn.bin")

f0 = subprocess.Popen(["./build/f0"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE)

for _ in range(300):
    f0.stdin.write(b'\x00' * 32)
    f0.stdin.flush()
    time.sleep(0.01)

f0.kill()
out = f0.stdout.read()

# Parse the telemetry frames to check alive_count over time
frames = [out[i:i+32] for i in range(0, len(out), 32) if len(out[i:i+32]) == 32]
print(f"Total frames: {len(frames)}")

for i, frame in enumerate(frames):
    if len(frame) == 32 and frame[0] == 0xa0 and frame[1] == 0xa1:
        alive_count = int.from_bytes(frame[16:19], byteorder='little')
        if i % 30 == 0 or alive_count > 1:
            print(f"Tick {i:03d} -> alive_count: {alive_count}")
