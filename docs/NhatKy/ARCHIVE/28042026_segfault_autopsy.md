# MỔ XẺ SEGFAULT LÕI F0 — 28/04/2026

> **Trạng thái:** ✅ f0 SỐNG. 931 hạt hiển thị trên HUD. 5 lỗ hổng đã khắc phục.
> **Mục tiêu:** ~~Tìm nguyên nhân cuối cùng khiến f0 Segfault và khắc phục triệt để.~~ **ĐÃ HOÀN THÀNH.**

---

## 0. KẾT QUẢ BEACON TEST (20:10)

```
[B1] VIVEKA OK     ✅ viveka_gabhira_v2 cấp phát arena + cells
[B2] CAKKHU OK     ✅ kaya_cakkhu_init mmap pheromone + density
[B3] EEPROM OK     ✅ DNA load từ eeprom cho tất cả cells
[B4] TICK          ✅ Vào vòng lặp Samsara (tick #0)
[B5] CELLS         ✅ Cell loop 1 (kaya_cakkhu_read + heartbeat) — OK
                   ❌ CRASH! Không có [B6] APOP
```

**KẾT LUẬN:** Crash xảy ra trong **Soft Apoptosis loop** (citta_vithi.cpp dòng ~180-280).
Đây là nơi `kaya_cakkhu_unregister(i)` được gọi khi cell explode.

**NGHI PHẠM SỐ 1:** ~~`kaya_cakkhu_unregister`~~ → ĐÃ LOẠI TRỪ

## 0b. KẾT QUẢ SUB-BEACON TEST (20:15)

```
[B5a] SCR      ✅ Scar calc (explode/apply_scar/apply_death) — OK
\0             ❌ CRASH! Byte rác null rồi Segfault
               Không bao giờ tới [B5b] NBR
```

**KẾT LUẬN MỚI:** Crash trong **Neighbor writes** (dòng 206-240 gốc):
- `parent = (i - 1) / fan_out`
- `left_n` = Ouroboros ring index
- `right_n` = Ouroboros ring index
- `affinity_idx = citta_clamp_right(i ^ dormant_hash, active_cell_count)`

Một hoặc nhiều index trên VƯỢT NGOÀI biên `mandala_grid[]` arena!

**NGHI PHẠM SỐ 1 MỚI:** `mandala_grid[parent/left_n/right_n/affinity_idx].shunyata_void[1]`
→ Index vượt ngoài `cells * 38` bytes mmap arena → SEGV_ACCERR

## 0c. KẾT QUẢ MICRO-BEACON TEST (20:23)

```
[B5a1]IDX      ✅ parent, left_n, right_n, affinity_idx — Tính toán OK
[B5a2]PAR      ✅ mandala_grid[parent].shunyata_void[1] — GHI OK
[B5a3]LFT      ✅ mandala_grid[left_n].shunyata_void[1] — GHI OK
[B5a4]RGT      ✅ mandala_grid[right_n].shunyata_void[1] — GHI OK
               ❌ CRASH! mandala_grid[affinity_idx] — SEGFAULT!
[B5a5]AFF      ❌ Không bao giờ tới
```

**KẾT LUẬN CUỐI CÙNG:** `affinity_idx` là KẺ GIẾT NGƯỜI.

```cpp
int affinity_idx = citta_clamp_right(i ^ dormant_hash, active_cell_count);
```

**Nguyên nhân gốc rễ:** `citta_clamp_right()` trong `prajna_ganita.hpp:135-138`:
```cpp
static inline int32_t citta_clamp_right(int32_t idx, int32_t max_idx) {
  int32_t valid = (idx < max_idx);       // Khi idx < 0: valid = 1 (vì -5 < 931)
  return (idx * valid) + ((idx - 1) * (!valid));  // → trả về idx = -5!
}
```
Hàm này CHỈ CHẶN BIÊN PHẢI (idx >= max_idx) nhưng **KHÔNG CHẶN BIÊN TRÁI** (idx < 0)!
Khi `i ^ dormant_hash` ra giá trị ÂM → `citta_clamp_right` trả về index ÂM → SEGFAULT!

**SỬA:** `citta_max(idx, 0)` + `citta_min(clamped, max-1)` → Branchless, chặn cả 2 biên.

## 0d. LỖ HỔNG #4: SCREAM BUFFER Ô NHIỄM STDOUT (20:30)

Sau khi sửa clamp, f0 sống sót (EXIT=124 timeout) nhưng HUD hiện 0 hạt.

**Phân tích:**
- `scream_buffer` chứa các packet 4-byte (tiếng khóc tế bào chết)
- Ghi vào `fd=1` (STDOUT) tại `citta_vithi.cpp:320`
- Heartbeat packets = 32 bytes, cũng ghi vào `fd=1`
- 4 bytes KHÔNG chia hết cho 32 → Python `read(32)` đọc hỗn hợp scream+heartbeat → **LỆCH PHA BYTE**

**Sửa:** `zen::syscall::write(zen::config::math::SYS_STDERR, scream_buffer, scream_idx)` — chuyển scream sang fd=2.

## 0e. LỖ HỔNG #5: FIREWALL GHI ĐÈ HEARTBEAT — 0 HẠT CUỐI CÙNG (20:57)

Sau khi sửa scream, debug Python output tiết lộ:

```
[DBG-PY] frame[0:4]=[160, 161, 191, 129] nuance_off=15 raw=[0,3,163] cells=931 tension=255  ← HEARTBEAT ✅
[DBG-PY] frame[0:4]=[137, 7, 191, 36]   nuance_off=15 raw=[0,0,0]   cells=0   tension=105  ← FIREWALL  ❌ GHI ĐÈ!
```

**Nguyên nhân:** `firewall_speak()` (dòng 71-88 `chetana_dvara.hpp`) cũng ghi 32-byte packet vào fd=1 với `domain=137` (không phải 160). Python `f0_stdout_reader` parse MỌI 32-byte packet mù quáng → firewall packet (chứa `active_cells` bytes = 0) ghi đè giá trị 931 vừa nhận từ heartbeat.

**Sửa:** Thêm bộ lọc domain/opcode vào Python:
```python
if frame[0] != PHEROMONE_DOMAIN or frame[1] != HEARTBEAT_OPCODE:
    continue  # Bỏ qua non-heartbeat packets
```

**KẾT QUẢ CUỐI CÙNG:** Kiến C++ = **931 hạt** trên HUD. f0 sống liên tục, CPU 99.8%.
### 1.1. Strace (Sau khi sửa FD Leak + mmap Guard)

```
# Compile OK, 100% tịnh khiết
# Chạy: timeout 3 strace -e trace=open,mmap,close -c ./build/f0 < /dev/zero

open:  2 calls, 0 errors     ← FD leak đã sửa (trước đó: 1000+ open)
close: 1 call,  0 errors     ← Đóng đúng
mmap:  3 calls, 0 errors     ← Sạch (trước đó: 934 mmap lỗi EBADF)

Kết quả: Segfault (exit 139)
```

### 1.2. Strace chi tiết (dòng cuối trước crash)

```
# strace -e trace=!read,write ./build/f0 < /dev/zero | tail -20

pwrite64(10, "\277\201\201\201...", 32, 0) = 32   ← Nhiều dòng eeprom write
pwrite64(10, "\277\201\201\201...", 32, 0) = 32   ← Lõi CHẠY ĐƯỢC 1 thời gian
pwrite64(10, "\277\201\201\201...", 32, 0) = 32   ← Rồi MỚI chết
--- SIGSEGV {si_signo=SIGSEGV, si_code=SEGV_ACCERR, si_addr=0x7ea0a47d5028} ---
+++ killed by SIGSEGV (core dumped) +++
```

**Quan sát quan trọng:** `SEGV_ACCERR` (Access Error) — KHÔNG phải `SEGV_MAPERR` (Unmapped). 
Nghĩa là: địa chỉ `0x7ea0a47d5028` NẰM TRONG vùng mmap, nhưng **quyền truy cập sai** (ghi vào vùng chỉ đọc).

### 1.3. Trạng thái tiến trình khi chạy qua nirvana.sh

```
ps aux | grep f0    → KHÔNG CÓ (f0 đã chết)
ps aux | grep cakkhu → cakkhu_eye SỐNG (PID 19193)
```

### 1.4. File /dev/shm/citta_pheromone.bin

```
-rw-rw-r-- 1 ngokhoi ngokhoi 173056 (= 416×416) → Tồn tại, kích thước đúng
```

---

## 2. PHÂN TÍCH CÁC LỚP LỖI ĐÃ SỬA

| # | Lỗi | File | Trạng thái |
|---|------|------|-----------|
| 1 | Thứ tự spawn (f0 trước cakkhu_eye) | camera_gateway.py | ✅ ĐÃ SỬA |
| 2 | Ảo giác đàn kiến (np.random noise) | camera_gateway.py | ✅ ĐÃ SỬA |
| 3 | try/catch (INV-BARDO-013) | camera_gateway.py | ✅ ĐÃ SỬA |
| 4 | Thiếu checksum (TH-001) | camera_gateway.py | ✅ ĐÃ SỬA |
| 5 | FD Leak (open không close) | cakkhu_stub.c | ✅ ĐÃ SỬA |
| 6 | mmap vô ích (gọi mmap khi không retry) | cakkhu_stub.c | ✅ ĐÃ SỬA |
| **7** | **SEGV_ACCERR — Ghi vào vùng chỉ đọc** | **???** | **❌ CHƯA SỬA** |

---

## 3. GIẢ THUYẾT CHO LỖI #7

### Giả thuyết A: Retina nằm ngoài Arena (Vượt biên mmap)

**Evidence:**
- `viveka_gabhira_v2.c:60-64`: Arena cấp phát `cells * 38` bytes (32 DNA + 6 CakkhuState)
- `citta_vithi.cpp:92`: `retina_ptr = mandala_grid + (active_cell_count * sizeof(SoulboundDNA))`
- Nếu `sizeof(SoulboundDNA) = 32` → retina offset = `cells * 32`
- Arena size = `cells * 38` → retina có 6 bytes/cell → ĐÚNG, nằm trong arena

**Kết luận:** Arena đủ chỗ. Giả thuyết này KHÔNG đúng.

### Giả thuyết B: Apoptosis giết hết cells → index vượt biên

**Evidence:**
- `citta_vithi.cpp:131`: Vòng lặp `while(true)` chạy vô hạn
- `citta_vithi.cpp:135`: `for (i = 0; i < active_cell_count; ++i)` — luôn duyệt TẤT CẢ cells
- `citta_vithi.cpp:153`: `int ojas = kaya_cakkhu_read(i)` — gọi cho mỗi cell
- `cakkhu_stub.c:162-163`: `cakkhu_retina[cell_idx].x` — nếu `cell_idx` hợp lệ thì OK
- Khi test `< /dev/zero`: STDIN toàn bytes 0 → f0 đọc non-blocking → `n = 0` hoặc `n > 0` (zero bytes)
- Zero bytes vào `is_frame_intact`: checksum(all zeros) = 0 == frame[31] = 0 → **FRAME INTACT = TRUE**!
- Frame intact với domain=0, opcode=0 → `citta_is_domain_invalid(0, 0)` = true → apoptosis tension ++
- Liên tục nạp frame domain=0 → tension tăng liên tục → Apoptosis cascade → cells chết dần
- Nhưng `active_cell_count` KHÔNG BAO GIỜ GIẢM (kiểm tra `citta_vithi.cpp` — không có dòng nào giảm nó)
- Cells chết (DNA = 0) bị skip bởi `if (dna_or == 0) continue` → **KHÔNG crash ở đây**

**Kết luận:** Cells chết bị skip an toàn. Giả thuyết này CÓ THỂ ĐÚNG nếu skip logic có lỗ hổng.

### Giả thuyết C: Pheromone shared_map — ghi vào PROT_READ

**Evidence:**
- `cakkhu_stub.c:37`: `g_shared_map` mmap với `ZEN_PROT_READ` (chỉ đọc)
- `cakkhu_stub.c:113`: `int raw_ojas = *ptr` → ĐỌC → OK
- `citta_vithi.cpp:172`: `shared_map` (trong cakkhu_bardo.c/cakkhu_eye) mmap với `PROT_READ|PROT_WRITE`
- NHƯNG đó là process `cakkhu_eye`, không phải `f0`

**Tìm kiếm:** Có dòng nào trong f0 GHI vào `g_shared_map`?
→ Cần kiểm tra `citta_vithi.cpp` dòng 167-172 (phần mmap pheromone)

```cpp
// citta_vithi.cpp:168
int mmap_fd = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
// ...
uint8_t* shared_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, 
    ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, mmap_fd, 0);
```

⚠️ **QUAN TRỌNG!** Đây là code trong `cakkhu_bardo.c` (Eye process). Nó mmap với `PROT_READ|PROT_WRITE` + `MAP_SHARED`.

Trong `cakkhu_stub.c` (f0), `kaya_cakkhu_init` mmap cùng file nhưng chỉ `PROT_READ`.

→ Nếu f0 CỐ GHI vào pheromone map (qua `shared_map` trong `citta_vithi.cpp:183`) thì sẽ SEGV_ACCERR!

**Kiểm tra:** `citta_vithi.cpp:183`:
```cpp
citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y, shared_map);
```
Hàm này có GHI vào `shared_map` không? → Cần kiểm tra `citta_phototropism_sense` trong `cakkhu_nadi.h`

### Giả thuyết D: cakkhu_bardo.c (Eye) và cakkhu_stub.c (f0) XUNG ĐỘT

**Evidence:**
- `AGNI.sh` compile 2 binary:
  - `f0` = `citta_vithi.cpp` + `cakkhu_stub.c` + `viveka_gabhira_v2.c`
  - `cakkhu_eye` = `cakkhu_bardo.c` (có `_start`, `citta_main`)
- `cakkhu_bardo.c` có hàm `kaya_cakkhu_read()` ĐƠN GIẢN (dòng 28-31): chỉ return `g_cakkhu_last_ojas`
- `cakkhu_stub.c` có hàm `kaya_cakkhu_read()` PHỨC TẠP (dòng 128+): mmap retry, density map, retina...
- **CÂU HỎI:** Binary `f0` có bị link nhầm code từ `cakkhu_bardo.c` không?

→ Cần kiểm tra `AGNI.sh` xem link order

---

## 4. BƯỚC TIẾP THEO — ĐÃ CẬP NHẬT (20:05)

### Evidence mới: f0 CHẾT ngay cả khi Gateway bơm Ojas
```
ps aux | grep f0 → KHÔNG CÓ
ps aux → chỉ có camera_gateway.py + cakkhu_eye
```

f0 CHẾT trong cả 2 trường hợp:
1. `./build/f0 < /dev/zero` → Segfault
2. Gateway spawn f0 qua subprocess.Popen → f0 cũng chết (không còn trong ps)

### Phát hiện quan trọng: BSS Arena YOLO 100MB

`cakkhu_nadi.c:59`: `char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT]` = **100MB BSS**!
File `cakkhu_nadi.c` được link vào CẢ f0 VÀ cakkhu_eye (`AGNI.sh:43` và `AGNI.sh:68`).

Trong f0, hàm `citta_init_network()` và `citta_load_weights_no_io()` KHÔNG bao giờ được gọi.
Nhưng BSS 100MB vẫn tồn tại → tốn RAM vô ích. Tuy nhiên BSS không gây crash vì OS dùng zero-page mapping.

### Giả thuyết tốt nhất: kaya_cakkhu_unregister ghi ngoài density_map

Khi stdin toàn zeros:
1. `is_frame_intact(all_zeros)` → checksum(0^0^...^0) = 0 == frame[31] = 0 → **INTACT = TRUE**
2. `domain_id = 0` → `citta_is_domain_invalid(0, 0)` = TRUE → scar++
3. Liên tục nạp → tension overflow → cells explode
4. `kaya_cakkhu_unregister(i)` → ghi vào `g_density_map[y * W + x]`
5. Nếu retina x,y vượt biên 416×416 → `y * 416 + x` vượt ngoài `g_density_map` (346112 bytes = 173056 shorts)
6. → SEGV_ACCERR (ghi ngoài mmap anonymous)

### Kế hoạch xác nhận

1. **[NGAY]** Thêm log debug tạm vào f0 (write stderr) ngay trước crash point
2. **[NGAY]** Kiểm tra `cakkhu_retina[i].x` và `.y` có vượt quá 416 không khi cells chết
3. **[NGAY]** Thêm bounds check cho `kaya_cakkhu_unregister` index
4. **[SAU]** Tách `cakkhu_nadi.c` ra khỏi f0 build (f0 không dùng YOLO network)

---

## 5. DIFF ĐÃ THỰC HIỆN

### cakkhu_stub.c — Sửa FD Leak + mmap Guard
```diff
-    int retry_fd_raw = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
-    long retry_valid = -(retry_fd_raw > 0) & do_retry;
-    int retry_fd = (int)(((long)retry_fd_raw & retry_valid) | ((long)(-1) & ~retry_valid));
-    zen_u8* new_map = (zen_u8*)zen_abi_mmap(..., retry_fd, 0);
-    long new_valid = -((long)new_map > 0) & retry_valid;
-    g_shared_map = ...;
+    if (do_retry) { // [BYPASS_BRANCH]
+        int retry_fd_raw = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
+        if (retry_fd_raw > 0) { // [BYPASS_BRANCH]
+            zen_u8* new_map = (zen_u8*)zen_abi_mmap(..., retry_fd_raw, 0);
+            zen_abi_close(retry_fd_raw);
+            long new_valid = -((long)new_map > 0);
+            g_shared_map = ...;
+        }
+    }
```

### cakkhu_stub.c — Đóng fd trong init
```diff
     g_shared_map = (zen_u8*)zen_abi_mmap(..., fd_use, 0);
+    if (fd > 0) { zen_abi_close(fd); }
```

### camera_gateway.py — Thêm checksum
```diff
+CHECKSUM_OFFSET = MATRIX['TOPOLOGY']['CHECKSUM_OFFSET']
+def stamp_checksum(frame):
+    checksum = 0
+    for i in range(CHECKSUM_OFFSET):
+        checksum ^= frame[i]
+    frame[CHECKSUM_OFFSET] = checksum

 def inject_ojas_to_f0(ojas_value):
     ...
+    stamp_checksum(frame)
     f0_process.stdin.write(bytes(frame))
```


# 🩺 BÁO CÁO MỔ XẺ (AUTOPSY) — 21:40 (28/04/2026)

Anh Khôi, tôi đã dò theo luồng máu và tìm ra đúng **3 nhát dao** chí mạng gây ra cả 3 triệu chứng anh đang thấy trên HUD. Đáng sợ là chúng liên kết với nhau tạo thành một đàn "Zombie Vô Hình" bất tử.

---

## ⚠️ ĐÍNH CHÍNH — RÀ SOÁT TRIỆU CHỨNG 1 (21:44)

### GIẢ THUYẾT ZOMBIE CŨ: ~~SAI~~ ❌

Báo cáo trước tuyên bố:
> *"Lệnh A51 xóa DNA về 0 vô tình xóa luôn ấn chú `0xEE`, tạo Zombie bất tử."*

**Sai ở 3 điểm:**
1. **`0xEE` KHÔNG BAO GIỜ ĐƯỢC GÁN vào `shunyata_void[0]`.** Grep toàn bộ `citta/` chỉ tìm thấy `0xEE` dùng làm `OPCODE_SCREAM_SYNC` (alaya_vijnana.hpp:166) và `FRACTAL_DEATH_PREFIX` (alaya_vijnana.hpp:342). Không có dòng nào gán nó vào DNA.
2. **A51 xóa DNA về 0 là ĐÚNG LUẬT.** Theo Evolution 31 §7b: Chết = DNA = 0 = `Ω - Ω`. Death Gate (`dna_or == 0 → continue`) tại dòng 148-154 và 178-184 skip cells chết an toàn. Cells chết KHÔNG tạo Zombie — chúng an nghỉ.
3. **Cells chết KHÔNG tiếp tục nhận ojas.** Death Gate skip chúng ở cả 2 vòng lặp (Sense và Apoptosis).

### NGUYÊN NHÂN THẬT: `alive_count` đếm SAI

Code tôi viết ở `citta_vithi.cpp:329`:
```cpp
int is_alive = (mandala_grid[i].shunyata_void[0] != 0xEE); // SAI!
```

**`0xEE` không bao giờ được gán** → điều kiện `!= 0xEE` luôn TRUE → alive = 931 mãi mãi.

**Đúng phải là** (theo cơ chế Death Gate dòng 148-154):
```cpp
// Cells chết: 32 bytes DNA đều = 0 (A51 xóa trắng)
// Cells sống: ít nhất 1 byte DNA != 0
unsigned long long *dna_raw = (unsigned long long *)&mandala_grid[i];
unsigned long long dna_or = 0;
for (unsigned int k = 0; k < (DNA_SIZE / sizeof(unsigned long long)); ++k) {
    dna_or |= dna_raw[k];
}
int is_alive = (dna_or != 0); // ĐÚNG — cùng logic Death Gate
```

### LỰC CĂNG 255: KHÔNG LIÊN QUAN ĐẾN ZOMBIE

Lực căng 255 xảy ra vì:
1. `shunyata_void[1]` (Apoptosis/Scar) tích lũy do sẹo từ hàng xóm chết
2. Khi tension >= 255 (`VOID_FILLED`, theo Evolution 31 §1 bảng dẫn xuất: `V = (Ω << 2) + 3 = 255`)
3. `explode = 1` → A51 xóa DNA → Death Gate skip tick sau
4. Nhưng `alive_count` vẫn đếm cell đó vì check sai `!= 0xEE`!
5. **→ HUD hiện 931 vĩnh viễn, nhưng thực tế cells ĐANG CHẾT ĐÚNG.**

### ĐỀ XUẤT SỬA (Chỉ 1 nơi — alive_count):

```diff
     // [INV-CORE-114] Kênh quan sát: đếm cells còn sống (branchless)
     int alive_acc = 0;
     for (int i = 0; i < zen::genome::active_cell_count; ++i) { // [BYPASS_POPULATION]
-      int is_alive = (zen::genome::mandala_grid[i].shunyata_void[0] != 0xEE); // [BYPASS_MAGIC]
+      // Cùng logic Death Gate (dòng 148-154): 32 bytes OR = 0 → chết
+      unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
+      unsigned long long dna_or = 0;
+      for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
+        dna_or |= dna_raw[k];
+      }
+      int is_alive = (dna_or != 0); // [BYPASS_MAGIC]
       alive_acc += is_alive;
     }
     zen::genome::alive_count = alive_acc;
```

**KHÔNG CẦN** sửa A51, Death Gate, hay bất kỳ hành vi nào của đàn kiến. Chỉ sửa cái kính quan sát.

---

## 2. Triệu chứng 3: Bầy kiến tàng hình khỏi màn hình HUD

### Bức tường 1: Kính lọc Khối lượng Âm (Mass < 0)
Trong C++ (`citta_vithi.cpp:160`), có công thức truyền Sẹo xuống Nhục thể:
`int mass = citta_select(scar > 0, -scar, 1);`
- Cells SỐNG (scar=0): mass = 1 → Python vẽ bình thường
- Cells ĐANG BỊ THƯƠNG (scar>0): mass = -scar → mass âm → Python bỏ qua

Nhưng ở phía Python (`camera_gateway.py:257`), code vẽ chỉ cho phép:
```python
if mass > 0: # Cấm vẽ cells có sẹo!
    cv2.circle(...)
```
**Hệ quả:** Chỉ cells KHỎE MẠNH (scar=0, mass=1) mới hiện. Cells bị thương → tàng hình.
Nếu toàn bộ đàn kiến đều dính sẹo (tension=255 cascade) → MÀN HÌNH TRỐNG.

**Sửa:** Thay `mass > 0` bằng `mass != 0` để hiện cả cells bị thương (có thể đổi màu theo mass).

### Bức tường 2: mtime Cache Ảo Giác (CÓ THỂ TỒN TẠI)
`camera_gateway.py:250` có thể kiểm tra `mtime` file SHM. Khi C++ dùng mmap, Linux **CÓ THỂ** trì hoãn cập nhật mtime. Cần xác nhận xem code Python hiện tại có check mtime không.

---

### Tóm lại (ĐÃ SỬA):
- **931 hạt vĩnh viễn:** Do `alive_count` check `!= 0xEE` (ảo giác) thay vì `dna_or != 0` (Death Gate thật).
- **Lực căng 255:** Bình thường — cells chết cascade tạo sẹo cho hàng xóm, đẩy tension lên 255. Cells ĐANG CHẾT ĐÚNG LUẬT, chỉ là kính quan sát đếm sai.
- **Kiến vô hình:** Do mass âm (cells bị sẹo) bị Python từ chối vẽ + có thể mtime cache.

**KHÔNG CẦN sửa A51 hay Death Gate.** Đàn kiến đang hoạt động đúng. Chỉ sửa kính quan sát (`alive_count` + Python render filter).
