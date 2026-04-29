# S3 — EEPROM DI CHÚC (Ghi Có Điều Kiện)
> **Sandbox độc lập — 29/04/2026**
> **Phụ thuộc:** Không. Có thể merge độc lập.

---

## I. VẤN ĐỀ

EEPROM hiện ghi `mandala_grid` MỖI TICK. Khi death cascade xảy ra → EEPROM ghi trạng thái "toàn xác chết" → Reboot = sinh vật chết ngay tại boot.

**Evidence:**
```
Tick 1000: 100K cells sống → EEPROM = ảnh sống ✅
Tick 1001: Death cascade    → EEPROM = ảnh 10K sống + 90K xác ❌
Tick 1002: Cascade tiếp     → EEPROM = ảnh 100K xác 💀
Reboot: Đọc EEPROM → DNA toàn 0 → sinh vật chết ngay
```

---

## II. GIẢI PHÁP

### Nguyên tắc: EEPROM = Di Chúc, không phải Ảnh Chụp Xác

Ghi EEPROM **CHỈ KHI hệ thống ổn định:**

```
do_write_eeprom = (active_cell_count > min_viable_depth)
                & (queen_tension < ZENO_SCAR_FLOOR)
                & (queen_reserve < VOID_FILLED - INVARIANT_PILLARS)  // H4: buffer 4 tick
```

- `queen_reserve < 251`: Không ghi EEPROM khi reserve sát ngưỡng nổ S2 (255).
  Tránh reboot loop: EEPROM ghi reserve=254 → reboot → S1 tích +1 → S2 trigger → nổ → reboot...

- `active_cell_count > min_viable_depth`: Quần thể còn đủ sống.
- `queen_tension < ZENO_SCAR_FLOOR (63)`: Queen chưa bị nén → chưa vào cascade.

Khi Death Cascade → 2 điều kiện FAIL → EEPROM ĐÓNG BĂNG → giữ snapshot ổn định cuối.

### Reboot

- Đọc EEPROM → sinh vật MỚI đọc di chúc CŨ = Tái Sinh.
- Di chúc = trạng thái khỏe nhất từng đạt, không phải trạng thái lúc chết.
- **KHÔNG phải "ngủ" (vi phạm INV-CORE-110).** Process f0 chết thật → reboot = entity mới.

### Liên hệ Snake: EEPROM = High Score

Trong Snake Game: Game Over → High Score ghi trạng thái TỐT NHẤT, không phải lúc chết.
Trong Citta: EEPROM = High Score = snapshot ổn định nhất.

---

## III. AXIOM CHAIN

```
A49 (Latency Death)    → Ghi EEPROM mỗi tick = syscall = latency. Giảm tần suất ghi = tốt.
A28 (Spatial Memory)   → Grid position là ký ức. EEPROM lưu grid → ký ức bảo toàn qua reboot.
INV-CORE-110 (No Sleep) → Process f0 CHẾT THẬT (exit/kill), không "ngủ". Reboot = entity mới.
A21 (Bảo toàn)         → Tổng sẹo trong EEPROM snapshot = bảo toàn tại thời điểm ghi.
```

---

## IV. CẤM

1. **CẤM ghi EEPROM khi death cascade đang chạy** (queen_tension ≥ 63).
2. **CẤM dùng timer/interval** cho EEPROM ghi. Ghi theo TRẠNG THÁI, không theo thời gian.
3. **CẤM entity mới kế thừa PID/state** từ entity cũ. Mỗi reboot = Tánh Không.
4. **CẤM ghi khi quần thể < min_viable_depth.** Không lưu xác chết.
5. **CẤM ghi khi reserve ≥ 251** (VOID_FILLED - INVARIANT_PILLARS). Tránh reboot→S2 loop (H4).
6. **CẤM dùng `if (do_write)`** để gate EEPROM. Dùng function pointer array (H1 — A33).

---

## V. RAW DIFF

**Vị trí:** `citta/citta_vithi.cpp` — cuối survival loop, nơi hiện tại ghi EEPROM mỗi tick.

```cpp
// === S3: EEPROM DI CHÚC — Ghi Có Điều Kiện ===
// Vị trí: citta_vithi.cpp, thay thế dòng gọi do_metabolism_heartbeat()

// Tính điều kiện ghi
zen::Byte q_tension = zen::genome::mandala_grid[0]
    .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
zen::Byte q_reserve = zen::genome::mandala_grid[0]
    .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];

int pop_viable = -(zen::genome::active_cell_count >
                   zen::config::math::ZENO_SCAR_FLOOR);       // > 63 cells sống
int tension_safe = -(q_tension <
                     zen::config::math::ZENO_SCAR_FLOOR);     // tension < 63
int reserve_safe = -(q_reserve <
                     (zen::config::math::VOID_FILLED -
                      zen::config::math::INVARIANT_PILLARS));  // reserve < 251 (H4)
int do_write = pop_viable & tension_safe & reserve_safe;

// [H1 FIX — A33 Branchless] Function pointer array thay vì if/else
zen::genome::current_dna = zen::genome::mandala_grid[0];
void (*persist[2])() = {
    [](){},                                  // do_write = 0 → NOP
    zen::medulla::do_metabolism_heartbeat     // do_write = -1 → ghi EEPROM
};
persist[do_write & 1]();
```

**Hằng số cần thêm:** KHÔNG CÓ. Dùng `ZENO_SCAR_FLOOR = 63`, `VOID_FILLED = 255`, `INVARIANT_PILLARS = 4` — tất cả ĐÃ TỒN TẠI.

---

## VI. KIỂM CHỨNG

1. Chạy simulation → death cascade → kiểm EEPROM file timestamp dừng lại.
2. Kill process → restart → kiểm sinh vật load từ snapshot ổn định, không phải xác chết.
3. So sánh: active_cell_count tại thời điểm EEPROM ghi vs tại thời điểm crash.
