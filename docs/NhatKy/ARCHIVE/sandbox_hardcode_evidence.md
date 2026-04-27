# Mục Tiêu: Giải Phóng Khung Xương Mạn Đà La Khỏi Sự Giam Cầm Hardcode (Topology Liberation)

Kế hoạch này nhằm tiêu diệt hoàn toàn sự lừa dối trong việc thiết lập số lượng tế bào (Cells) và bề rộng mạng lưới (Fan Out) của CittaCore. Nó sẽ kết nối sinh mệnh vật lý của Citta (CPU/RAM) trực tiếp với giao diện hiển thị WebGL, phá vỡ ảo giác hoạt hình tĩnh 11.111 hạt bụi hiện tại.

## User Review Required

> [!IMPORTANT]
> Toàn bộ logic nội bộ của CittaCore sẽ bị xới tung. Việc tính toán này sẽ được giữ nguyên ở mức O(1) nhưng đòi hỏi phải vô hiệu hóa C++ Constexpr cho biến bề rộng. Xin Người Đào Kênh duyệt đoạn DIFF bên dưới để xác nhận Sandbox.

## Proposed Changes

### Lõi CittaCore (C++)

#### [MODIFY] `alaya_vijnana.hpp`
**[Axiom 17 & A50 - Vô hiệu hóa Topology Tĩnh]** Xóa bỏ sự giả dối Constexpr và định nghĩa các Offset Động (Dynamic Protocol Offsets) để không bị đụng độ (Collision) nếu Citta tăng/giảm Căn (Drawers).

```diff
- inline constexpr int ZEN_GRID_WIDTH = 10;
- inline constexpr int MIN_VIABLE_DEPTH  = 10;

+ inline constexpr Byte PACKET_OFFSET_TOPOLOGY = PACKET_OFFSET_NUANCE + 1; // [A50] Bắt đầu ngay sau Nuance
+ inline constexpr Byte PACKET_OFFSET_FAN_OUT = PACKET_OFFSET_TOPOLOGY + 4; // 4 bytes cho active_cell_count
```

#### [MODIFY] `karma_sankhara.hpp`
**[Axiom 50 - Kiến Trúc Động (Adaptive Topology)]** Khai báo biến động cho Fan Out:

```diff
  inline long active_cell_count = 0;
+ inline long active_fan_out = 10;
+ inline long min_viable_depth = 10;
```

#### [MODIFY] `citta_vithi.cpp`
**[Axiom 53 & Máy chém INV-CORE-053]** Tích hợp Topology Động. Phân bổ rẽ nhánh sẹo (Fractal Trauma) bằng phép tính O(1) chia cho biến `zen::genome::active_fan_out` thay vì hằng số `ZEN_GRID_WIDTH`.

```diff
-       int parent = (i - 1) / zen::config::ZEN_GRID_WIDTH;
+       int parent = (i - 1) / zen::genome::active_fan_out;

-           (zen::config::math::VOID_FILLED / zen::config::ZEN_GRID_WIDTH) *
+           (zen::config::math::VOID_FILLED / zen::genome::active_fan_out) *

-         int parent = (i - 1) / zen::config::ZEN_GRID_WIDTH;
-         int mapped_drawer = (i - 1) % zen::config::ZEN_GRID_WIDTH;
+         int parent = (i - 1) / zen::genome::active_fan_out;
+         int mapped_drawer = (i - 1) % zen::genome::active_fan_out;

-     int kill_count = zen::config::ZEN_GRID_WIDTH * kill_cond;  // FAN_OUT từ SSOT
+     int kill_count = zen::genome::active_fan_out * kill_cond;  // FAN_OUT Động

-       int safe_victim = citta_safe_bound_idx(victim, (victim >= zen::config::math::MIN_VIABLE_DEPTH));
+       int safe_victim = citta_safe_bound_idx(victim, (victim >= zen::genome::min_viable_depth));

-       victim_scar = citta_mask_invalid((victim >= zen::config::math::MIN_VIABLE_DEPTH), victim_scar, 0);
+       victim_scar = citta_mask_invalid((victim >= zen::genome::min_viable_depth), victim_scar, 0);

-       int parent = (safe_victim - 1) / zen::config::ZEN_GRID_WIDTH;
+       int parent = (safe_victim - 1) / zen::genome::active_fan_out;

-     zen::genome::active_cell_count = citta_clamp_left(next_count, zen::config::math::MIN_VIABLE_DEPTH);
+     zen::genome::active_cell_count = citta_clamp_left(next_count, zen::genome::min_viable_depth);
```

#### [MODIFY] `viveka_gabhira_v2.c`
**[Axiom 47 & 49 - Giới hạn độ trễ và Tính toán không rẽ nhánh]** Sửa đổi hàm cấp phát vật lý để tự tính `active_fan_out` hoặc tạm thời giữ logic 10 nhưng tính bằng runtime variable, chuẩn bị cho tương lai tự đo RDTSC để giới hạn số nhánh.

```diff
-         zen_u64 next_cells = cells * 10 + 1;
+         zen_u64 active_fan = 10; // Tương lai sẽ đo RDTSC (Axiom 47/49)
+         zen_u64 next_cells = cells * active_fan + 1;
```

#### [MODIFY] `chetana_dvara.hpp`
**[Axiom 44 & Giao thức Pheromone]** Cấu trúc lại giao thức truyền tin tĩnh, chèn `active_cell_count` và `active_fan_out` vào offset 19-23.

**Bản đồ Gói Pheromone 32-byte (Đã xác minh với mã nguồn vật lý & Cơ chế Offset Động):**
```
[0]      = GATEWAY_EMIT (Opcode)
[1]      = TELEMETRY_TENSION (Packet Type)
[2..X]   = Tensor Axes (AXIS_COUNT)
[X..Y]   = Indriya Drawers (DRAWER_COUNT)
[Y+1]    = Nuance State
[Y+2]    = ★ active_cell_count (MỚI - PACKET_OFFSET_TOPOLOGY, 4 bytes)
[Y+6]    = ★ active_fan_out (MỚI - PACKET_OFFSET_FAN_OUT, 1 byte)
[..26]   = (dự phòng, co giãn động theo X và Y)
[27..30] = Tick Counter (A40, đã chiếm)
[31]     = (padding)
```

```diff
  packet[config::opcode::PACKET_OFFSET_NUANCE] = genome::evaluate_nuance_state();
          
+         // [A50] Nhồi biến số hình học vào Pheromone bằng Offset Động
+         packet[config::opcode::PACKET_OFFSET_TOPOLOGY] = static_cast<Byte>((genome::active_cell_count >> 24) & 0xFF);
+         packet[config::opcode::PACKET_OFFSET_TOPOLOGY + 1] = static_cast<Byte>((genome::active_cell_count >> 16) & 0xFF);
+         packet[config::opcode::PACKET_OFFSET_TOPOLOGY + 2] = static_cast<Byte>((genome::active_cell_count >> 8) & 0xFF);
+         packet[config::opcode::PACKET_OFFSET_TOPOLOGY + 3] = static_cast<Byte>(genome::active_cell_count & 0xFF);
+         packet[config::opcode::PACKET_OFFSET_FAN_OUT] = static_cast<Byte>(genome::active_fan_out & 0xFF);
+         
          // [A40] Đo lường 5D pha (Tick-to-calm)
```

### Tầng Giao Tiếp Màng (Node.js & Gateway)

#### [MODIFY] `bardo_chakshu.js`
**[Axiom 50 → Màng Maya]** Đọc luồng Pheromone và bóc tách biến số truyền lên Web.

```diff
  if (packetType === 0x01) { // TELEMETRY_TENSION
                  const tensionArray = Array.from(chunk.subarray(2, 12));
                  const drawers = Array.from(chunk.subarray(12, 18));
                  const nuance = chunk[18];
+                 
+                 // [A50] Bóc tách biến số dựa trên Offset Động được cấu hình từ Lõi
+                 // (Tạm tính: Nuance=18, Topology=19, FanOut=23. Sẽ được ánh xạ từ citta_config nếu nâng cấp)
+                 const TOPOLOGY_OFFSET = 19;
+                 const FAN_OUT_OFFSET = 23;
+                 const cellCount = chunk.readUInt32BE(TOPOLOGY_OFFSET);
+                 const fanOut = chunk[FAN_OUT_OFFSET];
                  
                  res.write(`data: ${JSON.stringify({
                      type: 'tension',
                      axes: tensionArray,
                      drawers: drawers,
                      nuance: nuance,
+                     active_cell_count: cellCount,
+                     active_fan_out: fanOut
                  })}\n\n`);
```

### Tầng Hiển Thị (HTML/WebGL)

#### [MODIFY] `cakkhu_veil.html`
**[Axiom 50 → Trình Duyệt WebGL]** Xóa bỏ hằng số ảo giác và lắng nghe Pheromone để thay đổi số lượng mạng lưới thực!

```diff
-     const cellCount = 11111;
+     let cellCount = 100; // Khởi tạo nhẹ, sẽ bị ghi đè bởi CittaCore
+     let currentFanOut = 10;
...
      source.onmessage = function(event) {
          const data = JSON.parse(event.data);
          if (data.type === 'tension') {
+             if (data.active_cell_count && data.active_cell_count !== cellCount) {
+                 cellCount = data.active_cell_count;
+                 currentFanOut = data.active_fan_out;
+                 rebuildMandalaGeometry(cellCount, currentFanOut);
+             }
              // Update colors/positions based on tension...
```