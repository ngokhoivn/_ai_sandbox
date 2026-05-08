// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// ⛩️ TẠNG SANKHARA (HÀNH) - BẢN THỂ HỢP NHẤT

#include "dharma/alaya_mandala.hpp"
#include "khandha/vedana/vedana_tho_uan.hpp"

// ============================================================================
// PHÂN KHU 1: ANICCA SANTI - VIJNANA THITI (TEMPORAL FILTER)
// ============================================================================

void anicca_santi_init(AniccaSanti* s, int32_t tapas_q16) {
    s->vijnana_thiti = 0;
    s->tapas = tapas_q16;
    s->is_arisen = 0;
}

int32_t anicca_santi_apply(AniccaSanti* s, int32_t phassa) {
    int32_t phassa_q16 = phassa << 16;
    
    // diff = phassa - thiti
    int32_t sankhara_diff = phassa_q16 - s->vijnana_thiti;
    int32_t adjustment = (int32_t)(((int64_t)s->tapas * sankhara_diff) >> 16);
    
    int32_t next_thiti = s->vijnana_thiti + adjustment;
    
    // Lựa chọn giữa sự tiếp diễn hoặc khởi sinh mới
    s->vijnana_thiti = (s->is_arisen & next_thiti) | (~s->is_arisen & phassa_q16);
    s->is_arisen = -1; 

    // Kết quả tịnh chỉ (Rounding back to int)
    return (s->vijnana_thiti + 32768) >> 16;
}

void anicca_santi_nirodha(AniccaSanti* s) {
    s->is_arisen = 0;
    s->vijnana_thiti = 0;
}

// ============================================================================
// PHÂN KHU 2: CITTA RUPA - KALAPA SAMUHA (SPATIAL BLOBS)
// ============================================================================

static inline int32_t citta_tapas_lerp(int32_t udaya, int32_t vaya, int32_t i, int32_t sankhara_size) {
    int32_t samadhi = sankhara_size - 1;
    int32_t maya_mask = -(samadhi > 0);
    int32_t kamma_val = (udaya * (samadhi - i) + vaya * i);
    return (maya_mask & (kamma_val / (samadhi + (~maya_mask & 1)))) | (~maya_mask & udaya);
}

RupaKalapa sankhara_rupa_agga(
    const int32_t* dhutanga_graph,
    int32_t sankhara_size,
    int32_t tapas_start,
    int32_t tapas_end,
    int32_t akasa_tolerance,
    int32_t thita_multiplier
) {
    RupaKalapa agga = {0, 0, 0};
    int32_t pathavi_start = -1;
    int32_t current_bala = 0;
    int32_t akasa_count = 0;
    int32_t last_thita_idx = -1;
    int32_t last_vaca_idx = -1;

    for (int32_t i = 0; i < sankhara_size; i++) {
        int32_t thita_gate = citta_tapas_lerp(tapas_start, tapas_end, i, sankhara_size);
        int32_t thita_limit = thita_gate * thita_multiplier;
        int32_t phassa = dhutanga_graph[i];

        struct VedanaSensation v = vedana_evaluate_phassa(phassa, thita_gate);
        int32_t is_vedana = -(v.is_painful);
        
        int32_t is_birth = -(pathavi_start == -1) & is_vedana;
        pathavi_start = (is_birth & i) | (~is_birth & pathavi_start);
        
        current_bala += (is_vedana & v.dukkha_weight);
        last_vaca_idx = (is_vedana & i) | (~is_vedana & last_vaca_idx);

        int32_t is_solid = -(phassa > thita_limit);
        akasa_count = (~is_solid & (akasa_count + 1)) | (is_solid & 0);
        last_thita_idx = (is_solid & i) | (~is_solid & last_thita_idx);

        int32_t has_bhava = -(pathavi_start != -1);
        int32_t is_decay = has_bhava & -(akasa_count > akasa_tolerance);
        
        int32_t is_new_agga = is_decay & -(current_bala > agga.bala);
        
        int32_t has_thita = -(last_thita_idx != -1);
        int32_t pathavi_end = (has_thita & last_thita_idx) | (~has_thita & last_vaca_idx);
        
        agga.pathavi_min = (is_new_agga & pathavi_start) | (~is_new_agga & agga.pathavi_min);
        agga.pathavi_max = (is_new_agga & pathavi_end) | (~is_new_agga & agga.pathavi_max);
        agga.bala = (is_new_agga & current_bala) | (~is_new_agga & agga.bala);
        
        pathavi_start = (is_decay & -1) | (~is_decay & pathavi_start);
        current_bala = (is_decay & 0) | (~is_decay & current_bala);
    }

    int32_t has_trailing_rupa = -(pathavi_start != -1);
    int32_t is_final_agga = has_trailing_rupa & -(current_bala > agga.bala);
    int32_t has_final_thita = -(last_thita_idx != -1);
    int32_t final_max = (has_final_thita & last_thita_idx) | (~has_final_thita & last_vaca_idx);
    
    agga.pathavi_min = (is_final_agga & pathavi_start) | (~is_final_agga & agga.pathavi_min);
    agga.pathavi_max = (is_final_agga & final_max) | (~is_final_agga & agga.pathavi_max);
    agga.bala = (is_final_agga & current_bala) | (~is_final_agga & agga.bala);

    return agga;
}
