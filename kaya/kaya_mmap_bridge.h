#pragma once
// @dukkha: Tủy sống phơi bày nội tạng, nhưng nó là lối thoát duy nhất khỏi khối u God Object.

#ifdef __cplusplus
extern "C" {
#endif

// =========================================================================
// [EVO-48] NADI BUS: Hệ Kinh Mạch Tủy Sống (Shared Memory Bridge)
// Kết nối Lục Căn (Indriya) và Cơ Bắp (Kamma) tới Màng Membrane
// =========================================================================

#include "bardo/bardo_shm.h"

extern unsigned char *g_loka_map;
extern unsigned char *g_telemetry_map;
extern int *g_weather_map;
extern int g_mmap_retry_counter;

#ifdef __cplusplus
}
#endif
