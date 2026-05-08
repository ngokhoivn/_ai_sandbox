cmake_minimum_required(VERSION 3.22.1)

project("citta")

# Bao gồm thư mục gốc của Soulbound để lấy các header
include_directories(
    ../../../../../../
    ../../../../../../citta
)

# Thu thập các source file của Lõi Citta và Kaya (giống hệt AGNI.sh)
set(CITTA_SRC
    ../../../../../../citta/citta_vithi.cpp
    ../../../../../../kaya/alaya/bija_chung_tu.cpp
    ../../../../../../kaya/alaya/rupa_sac_uan.cpp
    ../../../../../../kaya/alaya/cytoplasm_dich_bao.c
    ../../../../../../kaya/alaya/sankhara_hanh_uan.cpp
    ../../../../../../kaya/indriya/cakkhu_nadi.c
    ../../../../../../kaya/indriya/cakkhu_stub.c
    ../../../../../../kaya/indriya/cakkhu_nav.c
    ../../../../../../kaya/indriya/cakkhu_ojas.c
    ../../../../../../kaya/indriya/ghana_phero.c
    ../../../../../../kaya/kamma/kamma_phero.c
    ../../../../../../kaya/kamma/kamma_ca.c
    ../../../../../../kaya/indriya/srota_rakta.cpp
    ../../../../../../kaya/indriya/srota_yantra.cpp
    ../../../../../../kaya/indriya/srota_citta_topology.cpp
    ../../../../../../kaya/kamma/vaca_udana.cpp
    ../../../../../../kaya/kamma/kamma_vata_seed.c
    ../../../../../../bardo/viveka_gabhira_v2.c
)

# Compile thành thư viện nhúng (.so) để Java JNI có thể gọi
add_library(
        citta
        SHARED
        kaya_jni_bridge.cpp
        # ${CITTA_SRC} # Tạm ẩn để tránh lỗi compiler khi bridge chưa hoàn chỉnh, sẽ mở lại sau
)

# Cấu hình cờ biên dịch tịnh hóa của AGNI
target_compile_options(citta PRIVATE
    -std=c++2b
    -O2
    -fno-exceptions
    -fno-rtti
    -fno-unwind-tables
    -fno-asynchronous-unwind-tables
    -Wall
    -Wextra
)

# Link với thư viện Android cơ bản
target_link_libraries(
        citta
        android
        log
)
