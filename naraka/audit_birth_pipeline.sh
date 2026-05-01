#!/bin/bash
# NARAKA GATE: Kiểm toán Ojas pipeline sinh sản
# Đọc trực tiếp từ SHM để chứng minh T6 đang giết Ojas

echo "=== NARAKA GATE: KIỂM TOÁN SINH SẢN ==="
echo ""

# 1. Kiểm tra Ojas map có dữ liệu không
echo "[1] Ojas Map (/dev/shm/citta_ojas.bin):"
if [ -f /dev/shm/citta_ojas.bin ]; then
    SIZE=$(stat -c %s /dev/shm/citta_ojas.bin 2>/dev/null)
    echo "  Size: $SIZE bytes"
    # Đếm pixel có Ojas > 0
    NONZERO=$(xxd -p /dev/shm/citta_ojas.bin | fold -w2 | grep -cv "00")
    TOTAL=$((SIZE))
    echo "  Non-zero pixels: $NONZERO / $TOTAL"
    # Max Ojas value
    MAX=$(xxd -p /dev/shm/citta_ojas.bin | fold -w2 | sort -r | head -1)
    echo "  Max Ojas byte: 0x$MAX"
else
    echo "  ❌ FILE NOT FOUND"
fi

echo ""

# 2. Kiểm tra Pheromone map
echo "[2] Pheromone Map (/dev/shm/citta_pheromone.bin):"
if [ -f /dev/shm/citta_pheromone.bin ]; then
    SIZE=$(stat -c %s /dev/shm/citta_pheromone.bin 2>/dev/null)
    NONZERO=$(xxd -p /dev/shm/citta_pheromone.bin | fold -w2 | grep -cv "00")
    echo "  Size: $SIZE bytes, Non-zero: $NONZERO"
else
    echo "  ❌ FILE NOT FOUND"
fi

echo ""

# 3. Kiểm tra Courtship map
echo "[3] Courtship Map (/dev/shm/citta_courtship.bin):"
if [ -f /dev/shm/citta_courtship.bin ]; then
    SIZE=$(stat -c %s /dev/shm/citta_courtship.bin 2>/dev/null)
    NONZERO=$(xxd -p /dev/shm/citta_courtship.bin | fold -w2 | grep -cv "00")
    echo "  Size: $SIZE bytes, Non-zero: $NONZERO"
    MAX=$(xxd -p /dev/shm/citta_courtship.bin | fold -w2 | sort -r | head -1)
    echo "  Max Courtship byte: 0x$MAX"
else
    echo "  ❌ FILE NOT FOUND"
fi

echo ""

# 4. Kiểm tra Density map
echo "[4] Density Map (/dev/shm/citta_density.bin):"
if [ -f /dev/shm/citta_density.bin ]; then
    SIZE=$(stat -c %s /dev/shm/citta_density.bin 2>/dev/null)
    NONZERO=$(xxd -p /dev/shm/citta_density.bin | fold -w2 | grep -cv "00")
    echo "  Size: $SIZE bytes, Non-zero: $NONZERO"
    MAX=$(xxd -p /dev/shm/citta_density.bin | fold -w2 | sort -r | head -1)
    echo "  Max Density byte: 0x$MAX (T6 threshold = 63 = 0x3F)"
else
    echo "  ❌ FILE NOT FOUND"
fi

echo ""

# 5. EEPROM: Đọc reserve và tension từ cell 0
echo "[5] EEPROM Cell 0 (state/.f0_eeprom.bin):"
if [ -f state/.f0_eeprom.bin ]; then
    # Cell size = 40 bytes. void[3] = EPIGENETIC (reserve), void[0] = TENSION
    # Offsets: axis(7) + drawer(6) + pillar(4) + void starts at 17
    # void[0] = tension @ offset 17
    # void[3] = reserve @ offset 20
    # void[6] = birth_timer @ offset 23
    CELL0=$(xxd -p -l 40 state/.f0_eeprom.bin)
    echo "  Cell 0 raw (40 bytes): $CELL0"
    # Extract key bytes
    TENSION_HEX=$(echo "$CELL0" | cut -c35-36)
    RESERVE_HEX=$(echo "$CELL0" | cut -c41-42)
    BIRTH_TIMER_HEX=$(echo "$CELL0" | cut -c47-48)
    echo "  Tension (void[0]): 0x$TENSION_HEX = $((16#$TENSION_HEX))"
    echo "  Reserve (void[3]): 0x$RESERVE_HEX = $((16#$RESERVE_HEX))"
    echo "  Birth Timer (void[6]): 0x$BIRTH_TIMER_HEX = $((16#$BIRTH_TIMER_HEX))"
else
    echo "  ❌ EEPROM NOT FOUND (not saved yet)"
fi

echo ""
echo "=== PHÁN QUYẾT ==="
echo "Nếu Ojas Non-zero = 0 → Mắt không ghi Ojas vào SHM"
echo "Nếu Density Max > 0x3F (63) → T6 Cannibalism đang giết Ojas"
echo "Nếu Courtship Non-zero = 0 → Reserve < 128 → không phát mùi giới tính"
echo "Nếu Reserve = 0-1 → ojas âm, reserve không tăng được"
