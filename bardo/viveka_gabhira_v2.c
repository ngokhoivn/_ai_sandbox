#include "antara_setu.h"

/* viveka_gabhira_v2()
 * ============================================================
 * Định hình khung xương vật lý (A50) và cấp phát Page Arena (A17).
 * Không sử dụng OS Heap. Không phụ thuộc config con người.
 * ============================================================ */

#ifdef __cplusplus
extern "C" {
#endif

long viveka_gabhira_v2(void** out_grid, int* out_fan_out, int* out_depth) {
    struct zen_sysinfo si;
    zen_abi_sysinfo(&si);
    
    // RAM trống tính bằng bytes
    zen_u64 free_ram = (zen_u64)si.freeram * si.mem_unit;
    
    // A50: Tính toán FAN_OUT động dựa trên Tổng RAM (VD: 16GB -> fan_out = 32)
    zen_u64 total_ram = (zen_u64)si.totalram * si.mem_unit;
    int fan_out = (int)(total_ram / (1024 * 1024 * 1024)) * 2;
    if (fan_out < 4) fan_out = 4;
    if (fan_out > 64) fan_out = 64;

    // 32 bytes là sizeof(SoulboundDNA) - SSOT
    zen_u64 cells = 1;
    zen_i32 depth = 0;
    
    // [Healing Theorem #28 + A44] Ngân sách sinh tồn
    // ZENO_SCAR_FLOOR = (1 << DRAWER_COUNT) - 1 = 63 (Bất biến Topo)
    // Ngưỡng chữa lành: healing_force ≥ ceil(1024/63) = 17
    // Mỗi tế bào con đóng góp TENSION_INC_MANAS = 6 vào Drawer[4]
    // Min viable = fan_out + 1 cells (A50: 1 root + fan_out con)
    // Growth room = × 63 (ZENO_SCAR_FLOOR thế hệ tiến hóa)
    // A50: Bắt đầu ở mức này, tự hoại chi/sinh sôi theo t_c
    zen_u64 min_viable = (zen_u64)(fan_out + 1) * 38;
    zen_u64 ram_budget = min_viable * 63;
    if (ram_budget > free_ram) ram_budget = free_ram; // A49: tránh swap

    // Xóa hardcode depth < 7, chỉ giới hạn bằng RAM thực tế
    // Phase 4.6: Mỗi cell cần 32 bytes (DNA) + 6 bytes (CakkhuState) = 38 bytes
    // A33: Bắt buộc Unroll vòng while để tuân thủ Zero-Branching.
    // 16 vòng lặp đủ cho 16TB RAM (với fan_out=4).
    #define VIVEKA_STEP() \
        do { \
            zen_u64 next_cells = cells * fan_out + 1; \
            int cond = ((next_cells * 38) <= ram_budget); \
            cells = (next_cells * cond) + (cells * (!cond)); \
            depth += cond; \
        } while(0)

    VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP();
    VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP();
    VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP();
    VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP(); VIVEKA_STEP();
    #undef VIVEKA_STEP

    // Cấp phát Page Arena vật lý (A17 Doctrine)
    void* addr = zen_abi_mmap(0, 
                              cells * 38, 
                              ZEN_PROT_READ | ZEN_PROT_WRITE, 
                              ZEN_MAP_ANONYMOUS | ZEN_MAP_PRIVATE, 
                              -1, 0);
    
    // [A47] Bít lỗ đen nếu mmap fail (MAP_FAILED = -1)
    long failed = ((long)addr == -1);
    *out_grid = (void*)((long)addr * (!failed));

    if (out_fan_out) *out_fan_out = fan_out;
    if (out_depth) *out_depth = depth;

    return (long)cells * (!failed);
}

#ifdef __cplusplus
}
#endif
