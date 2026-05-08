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
    ../../../../../../dharma/alaya_bija.cpp
    ../../../../../../khandha/rupa/rupa_sac_uan.cpp
    ../../../../../../khandha/vijnana/cytoplasm_dich_bao.c
    ../../../../../../khandha/sankhara/sankhara_hanh_uan.cpp
    ../../../../../../khandha/vedana/vedana_tho_uan.cpp
    ../../../../../../dharma/nadi_vedana.c
    ../../../../../../dharma/cakkhu_nadi.c
    ../../../../../../dharma/cakkhu_stub.c
    ../../../../../../dharma/cakkhu_nav.c
    ../../../../../../khandha/samjna/cakkhu_ojas.c
    ../../../../../../khandha/sankhara/ghana_phero.c
    ../../../../../../khandha/sankhara/kamma_phero.c
    ../../../../../../dharma/ssot_panca_khandha_ca.c
    ../../../../../../dharma/srota_rakta.cpp
    ../../../../../../dharma/srota_yantra.cpp
    ../../../../../../dharma/srota_citta_topology.cpp
    ../../../../../../dharma/kamma_vaca.cpp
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
