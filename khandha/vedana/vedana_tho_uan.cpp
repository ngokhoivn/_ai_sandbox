// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "vedana_tho_uan.hpp"

// ============================================================================
// ĐỊNH HÌNH CẢM THỌ (VEDANA) TỪ XÚC (PHASSA)
// ============================================================================
struct VedanaSensation vedana_evaluate_phassa(int32_t phassa, int32_t threshold) {
    struct VedanaSensation v;
    
    // Nếu phassa vượt ngưỡng đau (threshold) -> mask = -1
    int32_t is_painful_mask = -(phassa > threshold);
    
    v.is_painful = is_painful_mask & 1;
    v.is_pleasant = (~is_painful_mask) & (-(phassa > 0) & 1); 
    
    // Khổ (Pain) làm TĂNG Lực Căng (Dương)
    int32_t pain_weight = is_painful_mask & phassa; 
    // Lạc (Pleasure) làm GIẢM Lực Căng (Âm)
    int32_t pleasant_weight = (~is_painful_mask) & (-phassa); 
    
    // An toàn tuyệt đối với Branchless Cộng
    v.dukkha_weight = pain_weight + pleasant_weight;
    
    return v;
}

// ============================================================================
// XỬ LÝ CẢM THỌ VÀ KÍCH HOẠT HỒI MÁU (INV-CORE-017)
// ============================================================================
void vedana_process_sensation(struct VedanaSensation* v, int32_t* current_tension) {
    // Cảm Là Chữa (INV-CORE-017)
    int32_t is_painful_mask = -(v->is_painful);
    
    // Dùng >> 1 thay vì / 2 để tránh Compiler sinh lệnh nhảy (Branching) trên số âm
    int32_t heal_amount = is_painful_mask & (v->dukkha_weight >> 1); 
    
    // Nỗi đau tăng Tension, nhưng cơ chế tự lành dập tắt bớt 1 nửa
    *current_tension = *current_tension + v->dukkha_weight - heal_amount; 
}
