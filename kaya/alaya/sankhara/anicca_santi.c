// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
typedef signed int int32_t;
typedef signed long long int64_t;

/**
 * ⛩️ ANICCA SANTI - VIJNANA THITI (TEMPORAL FILTER)
 * ================================================
 * Bộ lọc tịnh chỉ sự biến thiên của vô thường (Anicca).
 * Duy trì sự trú ngụ của Thức (Vijnana Thiti) thông qua Tapas.
 */

typedef struct {
    int32_t vijnana_thiti; // Thức trú (Last Value)
    int32_t tapas;         // Hệ số khổ hạnh (Alpha Q16.16)
    int32_t is_arisen;     // Trạng thái khởi sinh (Mask)
} AniccaSanti;

/**
 * Khởi tạo sự tĩnh lặng
 */
void anicca_santi_init(AniccaSanti* s, int32_t tapas_q16) {
    s->vijnana_thiti = 0;
    s->tapas = tapas_q16;
    s->is_arisen = 0;
}

/**
 * ⛩️ MANTRA: anicca_santi_apply
 */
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

/**
 * Diệt trừ sự trú ngụ (Reset)
 */
void anicca_santi_nirodha(AniccaSanti* s) {
    s->is_arisen = 0;
    s->vijnana_thiti = 0;
}
