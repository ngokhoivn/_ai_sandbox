import struct
data = b'\x01\x00\x02\x00\x03\x00\x04\x05\x06\x07\x08\x09\x0A'
print(struct.calcsize('<HHhBBBBBBB'))
print(struct.unpack('<HHhBBBBBBB', data))
