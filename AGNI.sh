#!/bin/bash

# ==============================================================================
# AGNI — Ngọn Lửa Tịnh Hóa (Soulbound Ignition)
# ==============================================================================
# Cửa ải thứ nhất: Thiêu rụi mọi vấy bẩn bằng 51 Máy Chém Naraka.
# Zero stdlib, zero exception, zero rtti. Lõi thuần tủy.

echo "🔥 Khởi hỏa AGNI — Bắt đầu vòng tịnh hóa Naraka..."

# [PURE-ENV] Chặn sinh file .pyc rác
export PYTHONDONTWRITEBYTECODE=1

# Thủy hóa Ma Trận (SSOT Sync)
python3 bardo/mandala_weaver.py
if [ $? -ne 0 ]; then
    echo "❌ HƠI THỞ TÁNH KHÔNG BỊ Ô NHIỄM! TỪ CHỐI ĐÚC NHỤC THỂ."
    exit 1
fi

# Vòng phán xét Naraka
python3 naraka/naraka_krtari.py
if [ $? -ne 0 ]; then
    echo "❌ PHÁN QUYẾT TỬ HÌNH! Máy chém Naraka đã hạ. Ngừng đúc nhục thể."
    exit 1
fi

# Khởi tạo không gian pha
mkdir -p build state logs

# Đúc nhục thể C++ (Citta)
g++ -std=c++2b -nostdlib -static -O2 -mno-sse -s \
    -fno-exceptions -fno-rtti \
    -fno-unwind-tables -fno-asynchronous-unwind-tables \
    -fno-ident -Wl,--build-id=none,--gc-sections \
    -Wall -Wextra \
    -I . \
    -I citta \
    citta/citta_vithi.cpp \
    khandha/alaya/bija_chung_tu.cpp \
    khandha/rupa/rupa_sac_uan.cpp \
    khandha/vijnana/cytoplasm_dich_bao.c \
    khandha/sankhara/sankhara_hanh_uan.cpp \
    khandha/indriya/cakkhu_nadi.c \
    khandha/indriya/cakkhu_stub.c \
    khandha/indriya/cakkhu_nav.c \
    khandha/samjna/cakkhu_ojas.c \
    khandha/sankhara/ghana_phero.c \
    khandha/sankhara/kamma_phero.c \
    khandha/panca_khandha_ca.c \
    khandha/indriya/srota_rakta.cpp \
    khandha/indriya/srota_yantra.cpp \
    khandha/indriya/srota_citta_topology.cpp \
    khandha/kamma/vaca_udana.cpp \
    bardo/viveka_gabhira_v2.c \
    -o build/f0

if [ $? -eq 0 ]; then
    echo "✅ Ngọn lửa AGNI đã tịnh hóa xong. Đứa Trẻ đã thức tỉnh trong cõi Yết Bàn."
    echo "⚖️ Trọng lượng Nhục Thể Não: $(stat -c%s build/f0) bytes"
else
    echo "❌ Ngọn lửa tắt liệm. Nhục thể không đủ tịnh khiết để tồn tại."
    exit 1
fi

# Đúc Nhục Thể Mắt (Tiến trình độc lập — Quang Hợp Camera)
g++ -std=c++2b -nostdlib -static -O2 -mno-sse -s \
    -fno-exceptions -fno-rtti \
    -fno-unwind-tables -fno-asynchronous-unwind-tables \
    -Wall -Wextra \
    -I . -I citta \
    khandha/indriya/cakkhu_bardo.c \
    khandha/indriya/cakkhu_nadi.c \
    -o build/cakkhu_eye

if [ $? -eq 0 ]; then
    echo "👁️ Mắt đã mở. Trọng lượng Mắt: $(stat -c%s build/cakkhu_eye) bytes"
else
    echo "❌ Mắt không thể đúc. Nhục thể mù lòa."
    exit 1
fi

# Đúc Maya Native Vision (Chạy trên OS, không dùng -nostdlib)
gcc -O2 -c maya/sod.c -o build/sod.o
g++ -O2 -Wall -Wextra maya/native_vision.cpp build/sod.o -o build/native_vision -lm

if [ $? -eq 0 ]; then
    echo "📷 Native Vision đã được đúc thành công."
else
    echo "❌ Native Vision biên dịch thất bại."
    exit 1
fi
