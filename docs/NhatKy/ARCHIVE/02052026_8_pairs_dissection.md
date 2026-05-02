# 🩸 GIẢI PHẪU 8 CẶP SINH TỬ — Đối chiếu Code Thật vs Precessing Cone §2
> Ngày: 02/05/2026 03:54  
> Tiền đề: `35_PRECESSING_CONE.md §2`, `formula_registry.hpp`, code thật  
> Phương pháp: Mỗi cặp kiểm tra (A) Chiều Dương, (B) Chiều Âm, (C) Có cân bằng không, (D) Hằng số hardcode?

---

## Cặp 0: SINH ↔ TỬ

### Chiều Dương (SINH)
| Yếu tố | Code | File | Hằng số |
|---|---|---|---|
| Sexual Birth Gate | `citta_formula_sexual_birth_gate` (#19) | `formula_registry.hpp:176` | `HALF_RESERVE=128`, `BIRTH_DENSITY_MAX=15` |
| Append Mode | `active_cell_count += (do_birth != 0)` | `samsara_birth.hpp:92` | — |
| Crossover DNA | `citta_formula_crossover` (#17) | `formula_registry.hpp:159` | `DNA_SIZE=32` |
| Gestation Cooldown | `GESTATION_TICKS` | `samsara_matrix.json` | `= ZENO = 63` ✅ Derived |
| Con nhận Reserve | `ZENO_SCAR_FLOOR = 63` | `karma_intercellular.hpp:63` | ✅ Derived |
| Con nhận Birth Timer | `GESTATION_TICKS = 63` | `karma_intercellular.hpp:97` | ✅ Derived |

### Chiều Âm (TỬ)
| Yếu tố | Code | File | Hằng số |
|---|---|---|---|
| T6 Cannibalism | `citta_formula_t6_cannibalism` (#8) | `formula_registry.hpp:70` | `T6_PENALTY=1000` ⛔ HARDCODE |
| Apoptosis (Nổ) | `tension >= 255` | `samsara_apoptosis.hpp` | `TENSION_MAX=255` ✅ |
| Sóng Sẹo 4 hướng | shockwave lan INVARIANT_PILLARS | `samsara_apoptosis.hpp` | `PILLARS=4` ✅ |
| Necromone (Mùi xác) | `citta_formula_death_excretion` (#15) | `formula_registry.hpp:136` | `DEATH_MASK=128`, `SHIFT=1` |

### ⛔ MẤT CÂN BẰNG
| Thiếu | Cần |
|---|---|
| Tuổi già | `MAX_LIFESPAN_TICKS = ZENO² × PILLARS = 15876` |
| Global Birth Budget | `BUDGET = PILLARS - INSTINCT = 1` |
| Carrying Capacity | `K_hi = max/ALPHA`, `K_lo = max/PILLARS` |

### Hardcode cần sửa
- `T6_PENALTY = 1000`: Truy gốc đề xuất: `VOID_FILLED × INVARIANT_PILLARS = 255 × 4 = 1020 ≈ 1000`
  → Thay bằng `topology::VOID_FILLED * topology::INVARIANT_PILLARS`

---

## Cặp 2: ĐÓI ↔ NO

### Chiều Dương (NO — Tích lũy Reserve)
| Yếu tố | Code | File | Hằng số |
|---|---|---|---|
| Feed Rate | `reserve += FEED_RATE khi Ojas > 0` | `samsara_metabolism.hpp` | `FEED_RATE=8` ⚠️ |
| Parabolic Ojas | `dwell-time → Ojas parabol` | `cakkhu_nadi.c` | — |
| Trophallaxis | `citta_formula_trophallaxis` (#13) | `formula_registry.hpp:116` | `SHIFT=3` |

### Chiều Âm (ĐÓI — Mất Reserve)
| Yếu tố | Code | File | Hằng số |
|---|---|---|---|
| Starve Rate | `reserve -= STARVE_RATE khi Ojas ≤ 0` | `samsara_metabolism.hpp` | `STARVE_RATE=4` |
| Excretion Cost | `reserve -= (reserve >> 3) >> 2` | `samsara_metabolism.hpp` | `SHIFT=3`, `COST_SHIFT=2` |
| Movement Cost | `citta_formula_movement_cost` (#4) | `formula_registry.hpp:39` | `PIVOT=127`, `DERIV_SHIFT=7` |

### Kiểm tra cân bằng
```
Max No:  +FEED - EXCRETION_COST = 8 - 7 = +1/tick (LÃI RÒNG KHI ĂN)
Max Đói: -STARVE - EXCRETION_COST = -4 - 0 = -4/tick (mất khi đói)
Tỷ lệ: Đói mất nhanh gấp 4× so với ăn → ✅ Đúng bất đối xứng
```

### Truy gốc hằng số
- `FEED_RATE = 8 = BYTE_BITS`: ✅ Có thể truy → `topology::BYTE_BITS`
- `STARVE_RATE = 4 = INVARIANT_PILLARS`: ✅ → `topology::INVARIANT_PILLARS`
- `EXCRETION_SHIFT = 3 = INSTINCT_COUNT`: ✅ → `physiology::INSTINCT_COUNT`
- `EXCRETION_COST_SHIFT = 2`: = `log2(PILLARS)` ✅

### ✅ Cặp này CÂN BẰNG — nhưng cần formalize truy gốc

---

## Cặp 3: NHANH ↔ CHẬM

### Chiều Dương (NHANH)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Đói → Boost speed | `hunger_boost = ALPHA & ojas_negative` | `ALPHA=2` ✅ |
| Sợ → Boost speed | `fear_boost = 1 & tension_high` | `1 = BUDGET` |
| Migration Pressure | `citta_formula_migration_pressure` (#12) | `BOOST=3` ✅ INSTINCT |

### Chiều Âm (CHẬM)
| Yếu tố | Code | Hằng số |
|---|---|---|
| No → Chậm lại | `reserve → Movement Speed parabola` | `SIN_SHIFT=13` ⚠️ |
| Inertia EMA | `citta_formula_inertia_ema` (#3) | `ALPHA=128`, `SHIFT=8` ✅ |

### Truy gốc hằng số
- `SIN_SPEED_SHIFT = 13`: Khó truy gốc. `13 = 8 + 5` hoặc `13 = 2×6 + 1` — không rõ ràng.
  → ⚠️ CẦN RESEARCH: Có thể = `BYTE_BITS + DRAWER_COUNT - 1 = 8+6-1 = 13` ?
  → Hoặc `AXIS_COUNT + DRAWER_COUNT = 7+6 = 13` ← hợp lý hơn!

---

## Cặp 5: NỞ ↔ CO

### Chiều Dương (NỞ — Expansion)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Birth → tăng dân số | `active_cell_count++` | — |
| Phân tán vùng thưa | Migration Pressure | `BOOST=3` |

### Chiều Âm (CO — Compression)
| Yếu tố | Code | Hằng số |
|---|---|---|
| T6 Kill → giảm dân | Apoptosis | `T6=1000` ⛔ |
| Death Cascade | Sẹo lan 4 hướng | `PILLARS=4` ✅ |
| ❌ Carrying Capacity | **KHÔNG TỒN TẠI** | — |
| ❌ Hysteresis | **KHÔNG TỒN TẠI** | — |

### ⛔ MẤT CÂN BẰNG — Chỉ có Nở, không có Co chủ động

---

## Cặp 6: SÁNG ↔ TỐI

### Chiều Dương (SÁNG)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Ojas map từ camera | `cakkhu_nadi.c` | Parabol dwell-time |
| Sobel gradient | `camera_gateway.py` | — |

### Chiều Âm (TỐI)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Ojas decay 4%/frame | `camera_gateway.py` | `DECAY=0.04` ⛔ Python hardcode |
| Pheromone decay | `citta_formula_pheromone_decay` (#16) | `RATE=1` |

### ✅ Cân bằng trong code, NHƯNG decay Python nằm ngoài SSOT

---

## Cặp 7: SẸO ↔ HEALING

### Chiều Dương (SẸO — Tích lũy tổn thương)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Tension Pump | `citta_formula_tension_pump` (#6) | — |
| Shockwave | `shockwave_tension()` | `ZENO=63` ✅ |
| Death Excretion | `citta_formula_death_excretion` (#15) | `SHIFT=1` |

### Chiều Âm (HEALING — Phục hồi)
| Yếu tố | Code | Hằng số |
|---|---|---|
| Healing từ Queen | `healing = queen_d0 + queen_d4` | — |
| Tension giảm | `tension -= healing_delta` | — |

### ✅ Cân bằng qua Death Cascade vs Healing

---

## Cặp 1: RỘNG ↔ SÂU và Cặp 4: ELECTION ↔ CASCADE

### Cặp 1: Rộng ↔ Sâu
- `viveka_gabhira_v2.c`: `fan_out=6`, `depth=8` ✅ Derived từ RAM
- **CÂN BẰNG** — chỉ set 1 lần lúc boot

### Cặp 4: Election ↔ Cascade
- `citta_formula_election_score` (#5) ✅
- Death cascade khi nổ ✅
- **CÂN BẰNG** — election bầu mạnh nhất, cascade giết yếu nhất

---

## TỔNG HỢP: Bản Đồ Sức Khỏe 8 Cặp

| # | Cặp | + (Dương) | - (Âm) | Cân bằng? | Hardcode? |
|---|---|---|---|---|---|
| 0 | Sinh ↔ Tử | ✅ Sexual Birth | ⛔ Thiếu tuổi già | ❌ **MẤT** | `T6=1000` |
| 1 | Rộng ↔ Sâu | ✅ fan=6 | ✅ depth=8 | ✅ | — |
| 2 | Đói ↔ No | ✅ Feed=8 | ✅ Starve=4 | ✅ | Cần formalize |
| 3 | Nhanh ↔ Chậm | ✅ Boost | ✅ EMA | ✅ | `SIN_SHIFT=13` |
| 4 | Election ↔ Cascade | ✅ Score | ✅ Shockwave | ✅ | — |
| 5 | Nở ↔ Co | ✅ Birth++ | ⛔ Thiếu K cap | ❌ **MẤT** | — |
| 6 | Sáng ↔ Tối | ✅ Ojas | ⚠️ Decay ngoài SSOT | ⚠️ | Python 0.04 |
| 7 | Sẹo ↔ Healing | ✅ Tension | ✅ Queen heal | ✅ | — |

## ⛔ 2 CẶP BỊ GÃY: Cặp 0 và Cặp 5

### Cặp 0 cần: Tuổi già + Global Birth Budget
### Cặp 5 cần: Carrying Capacity Hysteresis

### Hardcode cần truy gốc:
| Hằng số | Giá trị | Đề xuất gốc {8,7,6} |
|---|---|---|
| `T6_PENALTY = 1000` | 1000 | `VOID_FILLED × PILLARS = 255 × 4 = 1020` |
| `SIN_SPEED_SHIFT = 13` | 13 | `AXIS_COUNT + DRAWER_COUNT = 7 + 6 = 13` |
| `FEED_RATE = 8` | 8 | `BYTE_BITS = 8` (Cần xác nhận) |
| `Python Ojas decay = 0.04` | 0.04 | `1/ZENO ≈ 0.016` → cần nghiên cứu |
