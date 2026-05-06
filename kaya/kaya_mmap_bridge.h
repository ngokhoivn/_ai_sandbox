#pragma once
// @dukkha: Tủy sống phơi bày nội tạng, nhưng nó là lối thoát duy nhất khỏi khối u God Object.

#ifdef __cplusplus
extern "C" {
#endif

// =========================================================================
// [EVO-48] NADI BUS: Hệ Kinh Mạch Tủy Sống (Shared Memory Bridge)
// Kết nối Lục Căn (Indriya) và Cơ Bắp (Kamma) tới Màng Membrane
// =========================================================================

extern unsigned char *g_membrane_map;
extern unsigned char *g_rupa_map;
extern int g_mmap_retry_counter;
extern unsigned char *g_telemetry_map;
extern unsigned char *g_water_map;  // [EVO-66] Kênh W: Mạch Nước Ngầm

#ifdef __cplusplus
}
#endif
