#include "antara_setu.h"

/* viveka_gabhira_v2()
 * ============================================================
 * Định hình khung xương vật lý (A50) và cấp phát Page Arena (A17).
 * Không sử dụng OS Heap. Không phụ thuộc config con người.
 * ============================================================ */

#ifdef __cplusplus
extern "C" {
#endif

long viveka_gabhira_v2(void** out_grid) {
    struct zen_sysinfo si;
    zen_abi_sysinfo(&si);
    
    // RAM trống tính bằng bytes
    zen_u64 free_ram = (zen_u64)si.freeram * si.mem_unit;
    
    // Thuật toán mọc tầng (A50)
    // 32 bytes là sizeof(SoulboundDNA) - SSOT
    zen_u64 cells = 1;
    zen_i32 depth = 0;
    
    // Giới hạn an toàn: dùng tối đa 1/8 RAM trống
    zen_u64 ram_budget = free_ram / 8;

    while (depth < 7 && (cells * 10 + 1) * 32 <= ram_budget) {
        // cells(d) = 1 + 10^1 + 10^2 + ... + 10^d
        zen_u64 next_cells = cells * 10 + 1;
        
        cells = next_cells;
        depth++;
    }

    // Cấp phát Page Arena vật lý (A17 Doctrine)
    void* addr = zen_abi_mmap(0, 
                              cells * 32, 
                              ZEN_PROT_READ | ZEN_PROT_WRITE, 
                              ZEN_MAP_ANONYMOUS | ZEN_MAP_PRIVATE, 
                              -1, 0);
    
    // [A47] Bít lỗ đen nếu mmap fail (MAP_FAILED = -1)
    long failed = ((long)addr == -1);
    *out_grid = (void*)((long)addr * (!failed));

    return (long)cells * (!failed);
}

#ifdef __cplusplus
}
#endif
