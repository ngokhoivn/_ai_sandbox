#!/usr/bin/env python3
"""
🩸 POPULATION SIMULATOR v2 — Parabol Birth, Exponential Death
§3 Precessing Cone: Lên chậm (parabol), giữ đỉnh lâu, xuống nhanh (4^t)

Usage:
  python3 naraka/population_simulator.py                     # So sánh 3 mô hình
  python3 naraka/population_simulator.py --model parabolic   # Chỉ chạy parabol
  python3 naraka/population_simulator.py --duration 600      # 10 phút
"""

import json, os, sys, argparse, random
from dataclasses import dataclass

# ═══════════════════════════════════════════════════════════════════
# §0. SSOT CONSTANTS
# ═══════════════════════════════════════════════════════════════════

def resolve_ssot():
    c = {}
    c['INVARIANT_PILLARS'] = 4
    c['AXIS_COUNT'] = 7
    c['DRAWER_COUNT'] = 6
    c['VOID_FILLED'] = 255
    c['INSTINCT_COUNT'] = 3
    c['ZENO_SCAR_FLOOR'] = (1 << c['DRAWER_COUNT']) - 1  # 63
    c['HALF_RESERVE'] = 128
    c['GESTATION_TICKS'] = c['ZENO_SCAR_FLOOR']  # 63
    c['BIRTH_DENSITY_MAX'] = c['ZENO_SCAR_FLOOR'] >> 2  # 15
    c['METABOLISM_FEED_RATE'] = 8
    c['METABOLISM_STARVE_RATE'] = 4
    c['EXCRETION_SHIFT'] = 3
    c['EXCRETION_COST_SHIFT'] = 2
    c['SWARM_SCAVENGE_DIRS'] = c['AXIS_COUNT'] - c['INSTINCT_COUNT']  # 4
    c['MAX_LIFESPAN_TICKS'] = c['ZENO_SCAR_FLOOR'] ** 2 * c['INVARIANT_PILLARS']  # 15876
    c['AGE_PRESSURE_SHIFT'] = c['DRAWER_COUNT']  # 6
    c['AGE_GRACE_PERIOD'] = c['ZENO_SCAR_FLOOR']  # 63
    c['GLOBAL_BIRTH_BUDGET'] = c['INVARIANT_PILLARS'] - c['INSTINCT_COUNT']  # 1
    c['CAKKHU_W'] = 416
    c['SPAWN_RADIUS'] = 1
    # Parabol birth shift — dẫn xuất từ {8,7,6}
    # Đỉnh parabol tại K/2: rate = K/2 × K/2 >> SHIFT = K²/4 >> SHIFT
    # Muốn peak rate ≈ 1: SHIFT = 2 × log2(K) - 2
    # Với K = 500: SHIFT ≈ 16. Với K = 200: SHIFT ≈ 13 (= AXIS + DRAWER!)
    c['PARABOLIC_BIRTH_SHIFT'] = c['AXIS_COUNT'] + c['DRAWER_COUNT']  # 13
    return c

# ═══════════════════════════════════════════════════════════════════
# §1. CELL
# ═══════════════════════════════════════════════════════════════════

@dataclass
class Cell:
    x: int; y: int; reserve: int; tension: int; age: int
    birth_timer: int; gen: int; sex: int; alive: bool = True

# ═══════════════════════════════════════════════════════════════════
# §2. SIMULATOR
# ═══════════════════════════════════════════════════════════════════

class Sim:
    def __init__(self, c, tps=30, max_cap=500, model='parabolic'):
        self.c = c
        self.cells = []
        self.tps = tps
        self.max_cap = max_cap
        self.model = model
        self.tick_n = 0
        self.births = 0
        self.deaths = 0
        self.history = []  # (tick, alive, births, deaths)

    def boot(self, n=100):
        cx = self.c['CAKKHU_W'] // 2
        for i in range(n):
            self.cells.append(Cell(
                x=cx + (i % 10) - 5, y=cx + (i // 10) - 5,
                reserve=self.c['HALF_RESERVE'], tension=0, age=0,
                birth_timer=self.c['GESTATION_TICKS'], gen=0, sex=i % 2
            ))

    def _density(self, x, y):
        return sum(1 for c in self.cells if c.alive and abs(c.x-x)<=2 and abs(c.y-y)<=2)

    def _birth_budget(self, alive):
        """Tính birth budget theo mô hình."""
        if self.model == 'fixed':
            # PA4 cũ: cố định 1 con/tick
            return self.c['GLOBAL_BIRTH_BUDGET']

        elif self.model == 'parabolic':
            # §3 PARABOL: budget = alive × (max - alive) >> SHIFT
            # Đỉnh tại alive = max/2, giá trị = max²/4 >> SHIFT
            # Shift = 13 → peak ≈ 500²/4 >> 13 = 62500/8192 ≈ 7
            x = alive
            K = self.max_cap
            raw = (x * (K - x)) >> self.c['PARABOLIC_BIRTH_SHIFT']
            return max(0, min(raw, self.c['BIRTH_DENSITY_MAX']))  # Cap tại DENSITY_MAX

        elif self.model == 'unlimited':
            # Không giới hạn (mô hình cũ — exponential)
            return 999999

    def tick(self):
        alive_list = [c for c in self.cells if c.alive]
        alive = len(alive_list)

        # ─── METABOLISM ───
        for c in alive_list:
            density = self._density(c.x, c.y)
            ojas = 100 - density * self.c['SWARM_SCAVENGE_DIRS']
            if ojas > 0:
                c.reserve = min(255, c.reserve + self.c['METABOLISM_FEED_RATE'])
                exc = c.reserve >> self.c['EXCRETION_SHIFT']
                c.reserve = max(0, c.reserve - (exc >> self.c['EXCRETION_COST_SHIFT']))
            else:
                c.reserve = max(0, c.reserve - self.c['METABOLISM_STARVE_RATE'])
            c.birth_timer = max(0, c.birth_timer - 1)
            c.age += 1

        # ─── BIRTH (Parabol / Fixed / Unlimited) ───
        budget = self._birth_budget(alive)
        tick_births = 0
        for c in alive_list:
            if budget <= 0: break
            if c.sex != 1 or c.reserve < self.c['HALF_RESERVE'] or c.birth_timer > 0:
                continue
            density = self._density(c.x, c.y)
            if density >= self.c['BIRTH_DENSITY_MAX']:
                continue
            # Courtship: male nearby
            if not any(o.alive and o.sex == 0 and abs(o.x-c.x)<=3 and abs(o.y-c.y)<=3
                       for o in alive_list):
                continue

            dx = random.randint(-self.c['SPAWN_RADIUS'], self.c['SPAWN_RADIUS'])
            dy = random.randint(-self.c['SPAWN_RADIUS'], self.c['SPAWN_RADIUS'])
            self.cells.append(Cell(
                x=c.x+dx, y=c.y+dy, reserve=self.c['ZENO_SCAR_FLOOR'],
                tension=0, age=0, birth_timer=self.c['GESTATION_TICKS'],
                gen=c.gen+1, sex=len(self.cells) % 2
            ))
            c.reserve = 0
            c.birth_timer = self.c['GESTATION_TICKS']
            budget -= 1
            tick_births += 1

        # ─── APOPTOSIS (Tuổi già + T6 + Death Cascade 2D) ───
        tick_deaths = 0
        alive_list = [c for c in self.cells if c.alive]
        for c in alive_list:
            # Tuổi già → tension tăng dần (parabol ngược!)
            age_pressure = (c.age >> self.c['AGE_PRESSURE_SHIFT']) - self.c['AGE_GRACE_PERIOD']
            if age_pressure > 0:
                c.tension = min(255, c.tension + age_pressure)

            # T6 density kill
            density = self._density(c.x, c.y)
            if density > self.c['ZENO_SCAR_FLOOR'] and c.reserve == 0:
                c.tension = 255

            # NỔ → Death Cascade 2D (lan sẹo sang hàng xóm KHÔNG GIAN)
            if c.tension >= 255:
                c.alive = False
                tick_deaths += 1
                # Sóng sẹo 2D: lan sang cells GẦN NHẤT trên bản đồ
                scar = self.c['VOID_FILLED'] // self.c['SWARM_SCAVENGE_DIRS']  # 255/4 = 63
                neighbors_2d = sorted(
                    [o for o in self.cells if o.alive and abs(o.x-c.x)<=3 and abs(o.y-c.y)<=3],
                    key=lambda o: abs(o.x-c.x) + abs(o.y-c.y)
                )
                for n in neighbors_2d[:self.c['SWARM_SCAVENGE_DIRS']]:
                    n.tension = min(255, n.tension + scar)

        self.births += tick_births
        self.deaths += tick_deaths
        self.tick_n += 1
        alive = sum(1 for c in self.cells if c.alive)
        self.history.append((self.tick_n, alive, tick_births, tick_deaths))
        return alive

    def run(self, duration_sec=300, log_sec=30):
        total = self.tps * duration_sec
        log_every = self.tps * log_sec

        print(f'\n  MODEL: {self.model.upper():12s} | K={self.max_cap} | TPS={self.tps}')
        print(f'  {"Time":>6s} {"Pop":>6s} {"Births":>7s} {"Deaths":>7s} {"Budget":>7s} {"B/D":>6s}')
        print(f'  {"─"*6} {"─"*6} {"─"*7} {"─"*7} {"─"*7} {"─"*6}')

        last_b, last_d = 0, 0
        for t in range(total):
            pop = self.tick()
            if (t+1) % log_every == 0:
                sec = (t+1) // self.tps
                db = self.births - last_b
                dd = self.deaths - last_d
                bd = f'{db/(dd+0.01):.2f}'
                budget = self._birth_budget(pop)
                print(f'  {sec:5d}s {pop:6d} {db:7d} {dd:7d} {budget:7d} {bd:>6s}')
                last_b, last_d = self.births, self.deaths
                if pop == 0:
                    print('  ⛔ TUYỆT CHỦNG')
                    break

        alive = sum(1 for c in self.cells if c.alive)
        print(f'  ═══ CUỐI: pop={alive}, sinh={self.births}, tử={self.deaths}')

# ═══════════════════════════════════════════════════════════════════
# §3. SO SÁNH 3 MÔ HÌNH
# ═══════════════════════════════════════════════════════════════════

def compare(c, duration=300, tps=30, max_cap=500, pop=100):
    print('╔══════════════════════════════════════════════════════════════╗')
    print('║  SO SÁNH 3 MÔ HÌNH SINH SẢN — §3 Precessing Cone          ║')
    print('╠══════════════════════════════════════════════════════════════╣')
    print('║  UNLIMITED : Không giới hạn (bug cũ — exponential)         ║')
    print('║  FIXED     : PA4 = 1 con/tick (linear)                     ║')
    print('║  PARABOLIC : 4x(1-x) — lên chậm, đỉnh lâu, xuống nhanh   ║')
    print('╚══════════════════════════════════════════════════════════════╝')

    for model in ['unlimited', 'fixed', 'parabolic']:
        s = Sim(c, tps=tps, max_cap=max_cap, model=model)
        s.boot(pop)
        s.run(duration_sec=duration, log_sec=30)

    # Bảng dẫn xuất parabol
    print(f'\n  ┌─ PARABOL BIRTH BUDGET vs alive_count (K={max_cap})')
    print(f'  │  {"alive":>6s} {"alive/K":>7s} {"budget":>8s}  {"graph (■=1)":s}')
    for pct in [0, 5, 10, 20, 30, 40, 50, 60, 70, 80, 90, 95, 100]:
        alive = max_cap * pct // 100
        raw = (alive * (max_cap - alive)) >> c['PARABOLIC_BIRTH_SHIFT']
        budget = max(0, min(raw, c['BIRTH_DENSITY_MAX']))
        bar = '■' * budget
        print(f'  │  {alive:6d} {pct:6d}% {budget:8d}  {bar}')
    print(f'  └─ Shift = AXIS+DRAWER = {c["PARABOLIC_BIRTH_SHIFT"]}')


def main():
    parser = argparse.ArgumentParser(description='Citta Population Simulator v2')
    parser.add_argument('--duration', type=int, default=300)
    parser.add_argument('--tps', type=int, default=30)
    parser.add_argument('--pop', type=int, default=100)
    parser.add_argument('--max-cap', type=int, default=500)
    parser.add_argument('--model', choices=['unlimited','fixed','parabolic','compare'], default='compare')
    args = parser.parse_args()

    c = resolve_ssot()
    if args.model == 'compare':
        compare(c, args.duration, args.tps, args.max_cap, args.pop)
    else:
        s = Sim(c, tps=args.tps, max_cap=args.max_cap, model=args.model)
        s.boot(args.pop)
        s.run(duration_sec=args.duration, log_sec=30)


if __name__ == '__main__':
    main()
