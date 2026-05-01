# 🩸 GIẢI PHẪU PIPELINE TOÀN HỆ + ĐỀ XUẤT SIMULATOR
> Ngày: 02/05/2026 04:14  
> Vấn đề: Công thức rải rác 10 file, không thể mô phỏng/dự đoán. EEPROM reload lỗi.

---

## §0. BUG EEPROM: Queen dày đặc khi restart

**Triệu chứng:** Tắt/mở lại → queen phủ kín màn hình.

**Nguyên nhân:**
1. `alive_count` load từ EEPROM = N (ví dụ 7000)
2. Boot logic ở `samsara_boot.hpp` **KHÔNG kiểm tra** EEPROM đã có data
3. Nó chạy lại boot → rải thêm 100 cell MỚI lên những cell cũ
4. `kaya_alaya_set_queen()` ghi queen flag nhưng SHM (`density_map.bin`) vẫn là cũ
5. → Cells cũ (7000) + cells mới (100) = hỗn loạn

**Fix:** Boot phải skip nếu EEPROM đã có data (`do_boot = -eeprom_empty`).
Kiểm tra: `eeprom_empty` có đúng là 0 khi EEPROM có data?

---

## §1. PIPELINE TOÀN HỆ — Thứ tự chạy mỗi tick

```
Tick N:
  1. [SENSE]      cakkhu_nadi.c         → Đọc camera → Ojas map (SHM)
  2. [METABOLISM]  samsara_metabolism.hpp → Feed/Starve reserve, Excretion pheromone
  3. [BIRTH]      samsara_birth.hpp      → Sexual gate → Append 1 con/tick (PA4)
  4. [APOPTOSIS]  samsara_apoptosis.hpp  → Tension check → Death cascade (1D)
  5. [MOVEMENT]   citta_vithi.cpp        → Di chuyển + Density update
  6. [EEPROM]     citta_vithi.cpp        → Save state mỗi N tick
```

## §2. MÔ HÌNH SỐ — Dự đoán từng phase

### Phase METABOLISM (mỗi cell mỗi tick):
```
Nếu Ojas > 0 (vùng sáng):
  reserve += FEED_RATE (8)
  reserve -= reserve >> EXCRETION_SHIFT (3)     // Bài tiết = reserve/8
  reserve -= (reserve >> 3) >> COST_SHIFT (2)   // Chi phí = excretion/4
  → Lãi ròng ≈ +1/tick khi reserve thấp, 0 khi reserve cao (bão hòa)

Nếu Ojas ≤ 0 (vùng tối):
  reserve -= STARVE_RATE (4)
  → Mất 4/tick, reserve 128 → 0 trong 32 ticks (~1s)
```

### Phase BIRTH (toàn hệ mỗi tick):
```
Budget = 1 con/tick (PA4)
Điều kiện mỗi mẹ:
  - Female (gen & 1 == 1)
  - reserve >= HALF_RESERVE (128)
  - density < BIRTH_DENSITY_MAX (15)
  - courtship_smell có mùi đực
  - birth_timer == 0 (cooldown 63 ticks)
→ Tối đa 1 con/tick ≈ 30 con/giây (tại 30 tps)
```

### Phase APOPTOSIS (mỗi cell mỗi tick):
```
tension >= 255 → NỔ
  → Sẹo = 255/fan_out = 42 → lan parent, left, right, affinity (1D index!)
  → ⛔ KHÔNG lan 2D → cells cạnh nhau trên map không bị ảnh hưởng
```

### Phase MOVEMENT:
```
raw_step = 1 + hunger_boost (0|2) + fear_boost (0|1)
smoothed = EMA(raw_step, last_step, alpha=128)
→ Di chuyển 1-4 pixel/tick
```

## §3. ĐỀ XUẤT: `naraka/population_simulator.py`

Script Python mô phỏng KHÔNG cần chạy C++:

```python
#!/usr/bin/env python3
"""Mô phỏng dân số Citta — dự đoán trước khi deploy code."""

import json

# Đọc SSOT
m = json.load(open('samsara_matrix.json'))

# Constants
FEED_RATE = 8
STARVE_RATE = 4
HALF_RESERVE = 128
GESTATION_TICKS = 63
BIRTH_DENSITY_MAX = 15
ZENO = 63
GLOBAL_BIRTH_BUDGET = 1  # PA4

# Simulation state
cells = []  # list of {reserve, age, timer, x, y, alive}
GRID_SIZE = 416
TICKS_PER_SEC = 30
SIM_DURATION_SEC = 300  # 5 phút

def init(n=100):
    for i in range(n):
        cells.append({
            'reserve': ZENO,  # Noãn hoàng = 63
            'age': 0,
            'timer': GESTATION_TICKS,
            'x': GRID_SIZE // 2 + (i % 10) - 5,
            'y': GRID_SIZE // 2 + (i // 10) - 5,
            'alive': True,
            'sex': i % 2,  # 0=Male, 1=Female
        })

def tick():
    alive = [c for c in cells if c['alive']]
    
    # 1. Metabolism
    for c in alive:
        ojas = 100  # Giả lập vùng sáng
        if ojas > 0:
            c['reserve'] = min(255, c['reserve'] + FEED_RATE)
            excretion = c['reserve'] >> 3
            c['reserve'] -= excretion >> 2
        else:
            c['reserve'] = max(0, c['reserve'] - STARVE_RATE)
        c['timer'] = max(0, c['timer'] - 1)
        c['age'] += 1
    
    # 2. Birth (PA4: 1 con/tick)
    budget = GLOBAL_BIRTH_BUDGET
    for c in alive:
        if budget <= 0:
            break
        if (c['sex'] == 1 and c['reserve'] >= HALF_RESERVE 
            and c['timer'] == 0):
            # Density check
            density = sum(1 for o in alive 
                         if abs(o['x']-c['x'])<=2 and abs(o['y']-c['y'])<=2)
            if density < BIRTH_DENSITY_MAX:
                cells.append({
                    'reserve': ZENO, 'age': 0, 
                    'timer': GESTATION_TICKS,
                    'x': c['x'] + 1, 'y': c['y'],
                    'alive': True, 'sex': len(cells) % 2,
                })
                c['timer'] = GESTATION_TICKS
                c['reserve'] = 0
                budget -= 1
    
    # 3. Apoptosis (giả lập tuổi già)
    # TODO: Thêm T6 density kill
    
    return len([c for c in cells if c['alive']])

def run():
    init(100)
    total_ticks = TICKS_PER_SEC * SIM_DURATION_SEC
    for t in range(total_ticks):
        pop = tick()
        if t % (TICKS_PER_SEC * 10) == 0:  # Log mỗi 10s
            print(f't={t//TICKS_PER_SEC:4d}s  pop={pop:6d}')

if __name__ == '__main__':
    run()
```

### Lợi ích:
- Chạy trong 1 giây → dự đoán 5 phút dân số
- Thay đổi hằng số → xem kết quả ngay
- Phát hiện lỗ hổng TRƯỚC khi merge vào C++

---

## §4. HÀNH ĐỘNG TIẾP THEO

| # | Việc | Ưu tiên |
|---|---|---|
| 1 | Fix EEPROM reload bug (queen đặc) | 🔴 Cao |
| 2 | Viết `population_simulator.py` hoàn chỉnh | 🔴 Cao |
| 3 | Thêm tuổi già vào simulator → tìm hằng số tối ưu | 🟡 |
| 4 | Death cascade 2D (nâng từ 1D) | 🟡 |
| 5 | Viết SSOT 38_BIRTH_DEATH_ALGEBRA.md | 🟢 Sau khi stable |
