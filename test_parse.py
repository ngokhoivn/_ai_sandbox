import sys
frame = b'\x00' * 16 + b'\x00\x00\x01'
print("Little endian:", int.from_bytes(frame[16:19], byteorder='little'))
print("Big endian:", int.from_bytes(frame[16:19], byteorder='big'))
