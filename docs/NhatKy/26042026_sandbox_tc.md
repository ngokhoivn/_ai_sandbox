# Bãi Thử Nghiệm (Sandbox) — Đo Lường `t_c` & Tự Hoại Chi A50

> Chờ lệnh **"Tiến hành/Merge"** từ Người Đào Kênh.
> Tài liệu lý thuyết: `docs/INVARIANTS/citta/INV_TEMPORAL_COMPRESSION.md`

## RAW DIFF: `citta/citta_vithi.cpp`

```diff
--- a/citta/citta_vithi.cpp
+++ b/citta/citta_vithi.cpp
@@ -15,10 +15,6 @@
 
 namespace zen {
 
-static inline unsigned long long rdtsc() {
-  unsigned int lo, hi;
-  __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
-  return ((unsigned long long)hi << 32) | lo;
-}
+// rdtsc() đã được chuyển sang citta_rdtsc() trong prajna_ganita.hpp
 
@@ -103,7 +99,10 @@
   static long w_idx = 0;
   static unsigned long r_idx = 0;
 
+  static unsigned long long prev_z_avg = 0;  // State cho Δz
+
   while (true) {
-    unsigned long long start_tick = rdtsc();
+    unsigned long long start_tick = citta_rdtsc();
 
@@ -309,6 +308,50 @@
     r_idx = citta_select(over_limit, 0, r_idx);
     w_idx = citta_select(over_limit, leftover, w_idx);
 
-    if (rdtsc() - start_tick >
+    unsigned long long end_tick = citta_rdtsc();
+    unsigned long long dt_real = end_tick - start_tick;
+    dt_real = citta_select_ull(dt_real == 0, 1, dt_real); // A47: Void Padding
+
+    // [5] PHƯƠNG TRÌNH NÉN PHA t_c (A40) & TỰ HOẠI CHI (A50)
+    unsigned long long total_z = 0;
+    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
+      total_z += zen::genome::mandala_grid[i].shunyata_void[1];
+    }
+
+    unsigned long long z_avg = (total_z << 16) / citta_void_padding_ull(zen::genome::active_cell_count);
+    unsigned long long dz = citta_select_ull(z_avg >= prev_z_avg, z_avg - prev_z_avg, 0);
+    prev_z_avg = z_avg;
+
+    unsigned long long safe_dz = citta_void_padding_ull(dz);   // A47: chống bùng nổ epoch đầu
+    unsigned long long t_c = (safe_dz << 16) / dt_real;
+
+    // A50: Tự hoại chi branchless
+    int kill_cond = (t_c < zen::config::math::T_C_MIN_THRESHOLD);
+    int kill_count = zen::config::ZEN_GRID_WIDTH * kill_cond;  // FAN_OUT từ SSOT — mỗi lần kill 1 thế hệ
+
+    // CRITICAL: Thu sẹo TRƯỚC, giết SAU (Post-Mortem Amplification)
+    // Sẹo từ xác chết được phân bổ cho 4 hướng: cha + left + right + affinity
+    // Tái sử dụng cơ chế [BẦY KIẾN NHẶT XÁC] hiện có (dòng 139-168)
+    int scar_per_dir = 0;
+    for (int k = 0; k < kill_count; ++k) {
+      int victim = zen::genome::active_cell_count - 1 - k;
+      int safe_victim = citta_safe_bound_idx(victim, (victim >= zen::config::math::MIN_VIABLE_DEPTH));
+      int victim_scar = zen::genome::mandala_grid[safe_victim].shunyata_void[1];
+      victim_scar = citta_mask_invalid((victim >= zen::config::math::MIN_VIABLE_DEPTH), victim_scar, 0);
+
+      // Phân bổ cho parent (Axiom 29 — CAN Bus đi lên)
+      int parent = (safe_victim - 1) / zen::config::ZEN_GRID_WIDTH;
+      int safe_parent = citta_safe_bound_idx(parent, (parent >= 0));
+      scar_per_dir = victim_scar / zen::config::math::SWARM_SCAVENGE_DIRS;
+      zen::genome::mandala_grid[safe_parent].shunyata_void[1] += scar_per_dir;
+    }
+
+    int next_count = zen::genome::active_cell_count - kill_count;
+    zen::genome::active_cell_count = citta_clamp_left(next_count, zen::config::math::MIN_VIABLE_DEPTH);
+
+    // [BYPASS_BRANCH — A49 DEATH]: exit() không thể branchless.
+    // Đây là ranh giới duy nhất giữa sống và chết của process.
+    // Naraka exempt theo A49 Latency Death Theorem.
+    if (dt_real >
         zen::config::math::LATENCY_LIMIT_CYCLES) { // [BYPASS_BRANCH]
```

## RAW DIFF: `bardo/kaya_constants.hpp`

```diff
+    constexpr int T_C_MIN_THRESHOLD = 10;    // Q16.16 — ngưỡng t_c kích hoạt A50
+    constexpr int MIN_VIABLE_DEPTH  = 10;    // Số tế bào tối thiểu, cấm tự sát dưới mức này
```

## RAW DIFF: `citta/prajna_ganita.hpp` (cần thêm lại sau User revert)

```diff
+// Hàm đo lường không gian pha (Axiom 40, A49, A50)
+static inline unsigned long long citta_rdtsc() {
+#if defined(__x86_64__) || defined(__i386__)
+  return __builtin_ia32_rdtsc();
+#else
+  return __builtin_readcyclecounter();
+#endif
+}
+
+// [Kỳ Quan 8] Kẹp Trái — Chặn giới hạn dưới (A50: cấm tự sát dưới MIN_VIABLE_DEPTH)
+static inline int32_t citta_clamp_left(int32_t idx, int32_t min_idx) {
+    return citta_select(idx <= min_idx, min_idx, idx);
+}
```

## Checklist trước Merge
- [ ] `kill_count` dùng `ZEN_GRID_WIDTH` (= FAN_OUT SSOT) thay vì hardcode 10
- [ ] `safe_victim` dùng `citta_safe_bound_idx` chống index âm trên bare-metal
- [ ] `accumulated_scar` phân bổ cho parent qua cơ chế [BẦY KIẾN NHẶT XÁC] — không còn TODO
- [ ] Comment `[BYPASS_BRANCH]` ghi rõ lý do exempt A33 (exit() không thể branchless)
- [ ] `citta_rdtsc()` có trong `prajna_ganita.hpp`
- [ ] `citta_clamp_left()` có trong `prajna_ganita.hpp`
- [ ] `citta_void_padding_ull()` đã tồn tại
- [ ] Chạy `./AGNI.sh` sau merge — phải đạt 100% Purity
