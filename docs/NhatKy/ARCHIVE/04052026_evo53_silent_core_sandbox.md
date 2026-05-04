# Sandbox: EVO-53 Silent Core & Hibernate (v2 — Sau Rà Soát Lỗ Hổng)
**Ngày:** 04/05/2026  
**Phiên bản:** v2 — Đã vá 6 lỗ hổng từ Audit 04:49

## Trọng Tâm (Focus)
1. Câm lặng hóa Citta bằng cách chuyển Heartbeat sang `/dev/shm`.
2. Giấc ngủ sinh học (Hibernate) — C++ tự thân ghi đĩa mỗi 60.000 tick.
3. Không gộp SHM (Telemetry và Vaca tách rời để module hóa).

---

## 1. Màng Không Gian: `samsara_matrix.json`

```diff
     "TOPOLOGY": {
+        "TELEMETRY_SHM_SIZE": 32,
         "PHEROMONE_SIZE": 32,
         ...
     "PHYSIOLOGY": {
+        "HIBERNATE_INTERVAL": 60000,
         "RESONANCE_MAX": 127,
```

> ✅ [LH-2 FIX] `TELEMETRY_SHM_SIZE` = **32** (giữ nguyên kích thước gói gốc, không nén).

---

## 2. Đường Dẫn SHM: `bardo/bardo_shm.h`

```diff
 // 1. ĐƯỜNG DẪN SHARED MEMORY (RAM Disk — /dev/shm)
 #define SHM_CAKKHU   "/dev/shm/citta_alaya.bin"
 #define SHM_SROTRA   "/dev/shm/bardo_srotra.bin"
 #define SHM_HUD      "/dev/shm/bardo_hud.bin"
 #define SHM_VACA     "/dev/shm/bardo_vaca.bin"
+#define SHM_TELEMETRY "/dev/shm/citta_telemetry.bin"
 #define SHM_SYNC     "/dev/shm/bardo_sync.bin"
```

---

## 3. Cầu Nối Bộ Nhớ: `kaya/kaya_mmap_bridge.h`

```diff
 extern unsigned char *g_membrane_map;
 extern unsigned char *g_rupa_map;
 extern int g_mmap_retry_counter;
+extern unsigned char *g_telemetry_map;   // [EVO-53] Telemetry SHM (32 bytes)
```

> ✅ [LH-4 FIX] Kiểu `unsigned char*` đồng bộ với Nadi Bus.

Trong `bardo/bardo_mmap_bridge.c`, thêm init:
```diff
+unsigned char *g_telemetry_map = 0;
+
+static void init_telemetry_shm() {
+    int fd = zen_abi_open("/dev/shm/citta_telemetry.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
+    void (*fns[2])(int) = { init_telemetry_noop, init_telemetry_actual };
+    fns[(fd > 0) & 1](fd);
+}
+static void init_telemetry_noop(int fd) {}
+static void init_telemetry_actual(int fd) {
+    zen_abi_ftruncate(fd, 32);
+    g_telemetry_map = (unsigned char *)zen_abi_mmap(0, 32,
+                        ZEN_PROT_READ | ZEN_PROT_WRITE,
+                        ZEN_MAP_SHARED, fd, 0);
+    zen_abi_close(fd);
+}
```

---

## 4. Câm Lặng Hóa: `citta/chetana_dvara.hpp`

Giữ nguyên **toàn bộ logic đóng gói 32-bytes** (7 axes, 6 drawers, nuance, alive_count, tension, tick). Chỉ thay dòng cuối cùng — đổi phương thức truyền.

```diff
     inline void emit_heartbeat() {
         Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
         packet[0] = zen::matrix::opcode::GATEWAY_EMIT;
         packet[1] = zen::matrix::opcode::TELEMETRY_TENSION;
         // ... (giữ nguyên toàn bộ logic đóng gói dòng 16-40) ...
         
-        syscall::write(1, packet, zen::matrix::topology::EEPROM_KARMA_SIZE);
+        // [EVO-53] Silent Core: Ghi SHM thay vì STDOUT (Branchless A33)
+        extern unsigned char *g_telemetry_map;
+        // Function pointer dispatch: noop nếu chưa mmap, memcpy nếu đã sẵn sàng
+        long valid = -((long)g_telemetry_map > 0);
+        // Branchless memcpy 32 bytes (4 × 8-byte copy)
+        unsigned long long *dst = (unsigned long long *)g_telemetry_map;
+        unsigned long long *src = (unsigned long long *)packet;
+        // Dùng mask valid để zero-out nếu ptr null (ghi vào dummy thay vì crash)
+        static unsigned long long dummy_shm[4] = {0};
+        unsigned long long *safe_dst = (unsigned long long *)(
+            ((long)dst & valid) | ((long)dummy_shm & ~valid)
+        );
+        safe_dst[0] = src[0];
+        safe_dst[1] = src[1];
+        safe_dst[2] = src[2];
+        safe_dst[3] = src[3];
     }
```

> ✅ [LH-2 FIX] Giữ nguyên 32-bytes đầy đủ (7 axes + 6 drawers + nuance + alive + tension + tick).  
> ✅ [LH-3 FIX] Không dùng `if/return`. Dùng branchless mask pointer (cùng pattern với `cytoplasm_dich_bao.c`).

---

## 5. Vô Hiệu Hóa STDOUT Rò Rỉ: `citta/alaya_vijnana.hpp`

```diff
 // ── Tiện ích nhả Pheromone ──────────
-inline void pheromone_emit(Byte b) { syscall::write(1, &b, 1); }
-inline void pheromone_emit_frame(const void *src, unsigned long size) {
-  syscall::write(1, src, size);
-}
+// [EVO-53] STDOUT đã bị tắt. Hai hàm này giữ lại signature để không break caller.
+// Nếu cần phát pheromone, dùng SHM hoặc STDERR.
+inline void pheromone_emit(Byte b) { (void)b; }
+inline void pheromone_emit_frame(const void *src, unsigned long size) {
+  (void)src; (void)size;
+}
```

> ✅ [LH-1 FIX] Bịt kín nguồn rò rỉ STDOUT còn sót lại. Không caller nào đang gọi (đã grep), nhưng giữ signature để tránh lỗi link.

---

## 6. Nhịp Thở Sâu (Hibernate): `citta/samsara_boot.hpp`

### 6a. Hàm `hibernate_snapshot()` — Lưu DNA + Kaya State

```diff
+  // [EVO-53] Hibernate — C++ tự quản lý ghi đĩa
+  extern "C" void kaya_alaya_save_matrix(int fd, int max_cells, long offset);
+  extern "C" void kaya_alaya_load_matrix(int fd, int max_cells, long offset);
+
+  inline void hibernate_snapshot() {
+      // Layout: [8 bytes Cell Count] + [N × 32 bytes DNA] + [N × sizeof(AlayaState) Kaya]
+      int fd = zen::syscall::open("state/hibernate.bin",
+                                  zen::matrix::system::SYS_O_WRONLY |
+                                  zen::matrix::system::SYS_O_CREAT |
+                                  zen::matrix::system::SYS_O_TRUNC,
+                                  0644);
+      int cond_fd = -(fd > 0);
+      int safe_fd = citta_select(cond_fd, fd, -1);
+      
+      // Phần 1: Header (số lượng cell)
+      long capacity = zen::genome::max_cell_capacity;
+      zen::syscall::write(safe_fd, &capacity, sizeof(long));
+      
+      // Phần 2: DNA Arena (Citta)
+      long dna_bytes = capacity * sizeof(zen::genome::SoulboundDNA);
+      zen::syscall::write(safe_fd, zen::genome::mandala_grid, dna_bytes);
+      
+      // Phần 3: Kaya State (Cytoplasm — tọa độ, mass, radius, v.v.)
+      kaya_alaya_save_matrix(safe_fd, (int)capacity, sizeof(long) + dna_bytes);
+      
+      zen::syscall::close(safe_fd);
+      zen::syscall::write(zen::matrix::system::SYS_STDERR, "[H] HIBERNATE OK\n", 18);
+  }
```

> ✅ [LH-5 FIX] Ghi cả DNA Arena VÀ Kaya Cytoplasm (tọa độ x/y, mass, radius) vào cùng file.  
> Dùng hàm `kaya_alaya_save_matrix()` ĐÃ CÓ SẴN tại `cytoplasm_dich_bao.c:324-328`.

### 6b. Hàm `hibernate_restore()` — Đọc DNA + Kaya State + Đăng Ký Density

```diff
+  inline int hibernate_restore() {
+      int fd = zen::syscall::open("state/hibernate.bin", zen::matrix::system::SYS_O_RDONLY, 0);
+      int is_ok = -(fd > 0);
+      int safe_fd = citta_select(is_ok, fd, -1);
+      
+      // Đọc Header
+      long saved_capacity = 0;
+      zen::syscall::read(safe_fd, &saved_capacity, sizeof(long));
+      int match = -(saved_capacity == zen::genome::max_cell_capacity);
+      
+      // Phần 1: DNA Arena
+      long dna_bytes = saved_capacity * sizeof(zen::genome::SoulboundDNA);
+      // Chỉ đọc nếu match (safe_fd = -1 nếu không match, pread sẽ fail gracefully)
+      int read_fd = citta_select(match & is_ok, safe_fd, -1);
+      zen::syscall::read(read_fd, zen::genome::mandala_grid, dna_bytes);
+      
+      // Phần 2: Kaya Cytoplasm
+      kaya_alaya_load_matrix(read_fd, (int)saved_capacity, sizeof(long) + dna_bytes);
+      
+      zen::syscall::close(safe_fd);
+      
+      // Phần 3: Đăng ký lại density map từ tọa độ đã restore
+      // (Density map là Anonymous mmap, không persist → phải rebuild)
+      int awaken = (match & is_ok) != 0;
+      return awaken;
+  }
```

> ✅ [LH-5 FIX] Restore cả Kaya Cytoplasm (tọa độ + mass) bằng `kaya_alaya_load_matrix()`.

### 6c. Chuỗi Boot: `samsara_boot.hpp` — Thay đổi quy trình khởi động

```diff
   // [CP-3 — QUEEN GENESIS] Nạp DNA + Retina từ EEPROM
-  zen::genome::dna_load_from_eeprom();
+  // [EVO-53] Ưu tiên Tỉnh Giấc từ Hibernate trước
+  int awaken = hibernate_restore();
+  // Nếu không tỉnh giấc → Nạp từ EEPROM (Big Bang)
+  void (*load_fns[2])() = { zen::genome::dna_load_from_eeprom, [](){} };
+  load_fns[awaken & 1]();
```

> ✅ [LH-6 FIX] `hibernate_restore()` chạy SAU `kaya_cakkhu_init()` / `kaya_alaya_init()` (dòng 114-115), không gây Race.  
> Vì `kaya_alaya_init()` mmap vùng SHM trước → `kaya_alaya_load_matrix()` đè data lên vùng SHM đó → Tọa độ được khôi phục nguyên vẹn.  
> Density map (Anonymous mmap) cần rebuild bằng vòng lặp `kaya_alaya_register()` ở dòng 227-238 (đã có sẵn trong boot sequence, chạy cho CẢ 2 trường hợp EEPROM lẫn Hibernate).

---

## 7. Kích hoạt Giấc Ngủ: `citta/citta_vithi.cpp`

```diff
+    // [EVO-53] Hibernate — Nhịp Thở Sâu mỗi 60.000 tick
+    static int tick_since_hibernate = 0;
+    tick_since_hibernate++;
+    int do_hibernate = -(tick_since_hibernate >= zen::matrix::physiology::HIBERNATE_INTERVAL);
+    tick_since_hibernate = citta_select(do_hibernate, 0, tick_since_hibernate);
+    
+    // Branchless dispatch: hibernate hoặc noop
+    void (*hibernate_fns[2])() = { zen::medulla::noop_commit, zen::samsara::hibernate_snapshot };
+    hibernate_fns[do_hibernate & 1]();
```

> Vị trí: Sau dòng 59 (`kaya_kamma_ca_step()`), trước `boot_grace_ticks` (dòng 62).  
> Pattern function pointer dispatch giống hệt `do_metabolism_heartbeat()` (dòng 310-315).

---

## 8. Python Reader: `maya/bardo_daemon.py`

```diff
-def f0_stdout_reader():
-    global citta_tension, citta_active_cells, citta_logs
-    while f0_process and f0_process.poll() is None:
-        try:
-            packet = f0_process.stdout.read(32)
-            ...
+import mmap
+
+def f0_shm_reader():
+    """Đọc Telemetry từ SHM thay vì STDOUT pipe."""
+    global citta_tension, citta_active_cells
+    try:
+        fd = os.open("/dev/shm/citta_telemetry.bin", os.O_RDONLY)
+        mm = mmap.mmap(fd, 32, access=mmap.ACCESS_READ)
+    except:
+        return
+    
+    while f0_process and f0_process.poll() is None:
+        mm.seek(0)
+        packet = mm.read(32)
+        if len(packet) >= 32 and packet[0] == 0x55 and packet[1] == 0x56:
+            citta_active_cells = (packet[16] << 16) | (packet[17] << 8) | packet[18]
+            citta_tension = packet[22]
+        time.sleep(1/60)  # 60 FPS polling
+    mm.close()
+    os.close(fd)
```

Và ở dòng 143:
```diff
-    threading.Thread(target=f0_stdout_reader, daemon=True).start()
+    threading.Thread(target=f0_shm_reader, daemon=True).start()
```

---

## Checklist Lỗ Hổng Đã Vá

| # | Lỗ hổng | Bản vá | Status |
|---|---|---|---|
| 1 | STDOUT rò rỉ (`pheromone_emit`) | §5: Vô hiệu hóa thành noop | ✅ |
| 2 | Telemetry thiếu dữ liệu (16 vs 32 bytes) | §1+§4: Giữ nguyên 32-bytes, đổi transport | ✅ |
| 3 | `if/return` vi phạm A33 | §4: Branchless mask pointer (pattern cytoplasm) | ✅ |
| 4 | Nadi Bus kiểu `void*` | §3: `unsigned char *g_telemetry_map` | ✅ |
| 5 | Hibernate mất tọa độ Kaya | §6a: Dùng `kaya_alaya_save_matrix()` có sẵn | ✅ |
| 6 | Boot race hibernate vs kaya_init | §6c: Restore SAU init, density rebuild tự động | ✅ |
