import struct
with open('/dev/shm/queen_spawn.bin', 'rb') as f:
    data = f.read()
    print("queen_spawn.bin contains:", len(data), "bytes")
    if len(data) > 0:
        print("num queens:", data[0])
