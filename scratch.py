import mmap, os
import numpy as np

loka_path = '/dev/shm/citta_loka.bin'
LOKA_SIZE = 416 * 416 * 5
if os.path.exists(loka_path):
    loka_fd = os.open(loka_path, os.O_RDWR)
    loka_mmap = mmap.mmap(loka_fd, LOKA_SIZE, mmap.MAP_SHARED, mmap.PROT_READ)
    loka_matrix = np.ndarray(shape=(416, 416, 5), dtype=np.uint8, buffer=loka_mmap)
    print("Ojas max:", np.max(loka_matrix[:, :, 0]))
    print("Rupa max:", np.max(loka_matrix[:, :, 1]))
    os.close(loka_fd)
else:
    print("No loka")
