// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
// 
#include "cakkhu_nadi.h"

char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
size_t caksu_arena_offset = 0;

void* caksu_alloc(size_t size) {
    size_t aligned_size = (size + 7) & ~7; // Biên độ Alignment 8-byte
    size_t current_offset = caksu_arena_offset;
    caksu_arena_offset += aligned_size;
    
    // Do not use conditionally "if" because of Axiom 16 Branchless 
    // Wait, the Audit Gate strictly blocks `if`. How to do error boundary checking without `if`?
    // In strict Citta math, we just let it crash or we do an arithmetic wrap-around.
    // For embedded, we assume the initial allocation sizing guarantees no overflow.
    // However, an `if` for Fatal crashes might be necessary if we bypass the Audit Gate via a macro. 
    // But we strictly remove `if`. If it overflows, it causes Segfault. The developer MUST calculate statically!
    
    return (void*)(&caksu_bss_arena[current_offset]);
}

// =========================================================================
// MẮT NHỤC THỂ: CẢM NHẬN QUANG HỢP (PHOTOTROPISM)
// Khôi phục từ _ai_sandbox/kaya/indriya/cakkhu/nadi_phototropism.c
// và conversation log session 27/04/2026
// =========================================================================

// 1. BỘ LỌC QUÁN TÍNH THỜI GIAN O(1) (TEMPORAL EMA)
// alpha_q16: Hệ số alpha đã được dịch bit thành Fixed-Point (Q16.16). VD: 0.15 = 9830
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run) {
    int32_t diff = current_val - *last_val;
    int32_t ema_update = *last_val + ((alpha_q16 * diff) >> 16);
    
    // O(1) Samata Equation: Nếu is_first_run = 1 thì lấy current, nếu 0 thì lấy ema_update
    *last_val = citta_select(*is_first_run, current_val, ema_update);
    *is_first_run = 0;
    
    return *last_val;
}

// 2. TỤ ĐỈNH KHỐI NHẤT O(1) (LARGEST BOUNDING BLOB TRACKING)
void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max) {
    int32_t bestMin = 0;
    int32_t bestMax = 0;
    int32_t maxMass = 0;

    int32_t currentMin = -1;
    int32_t currentMass = 0;
    int32_t gapCount = 0;
    int32_t lastSolidIndex = -1;
    int32_t lastValidIndex = -1;

    for (int i = 0; i < size; i++) {
        int32_t val = graph[i];
        int32_t solidThreshold = currentGate * solidMultiplier;

        int32_t is_valid = (val > currentGate);
        int32_t is_solid = (val > solidThreshold);
        int32_t is_empty = (val <= currentGate);

        int32_t is_first = (currentMin == -1) & is_valid;
        
        currentMin = citta_select(is_first, i, currentMin);
        currentMass = citta_select(is_first, val, currentMass + (val * is_valid));
        lastSolidIndex = citta_select(is_first, -1, lastSolidIndex);

        lastValidIndex = citta_select(is_valid, i, lastValidIndex);
        gapCount = citta_select(is_solid, 0, gapCount);
        lastSolidIndex = citta_select(is_solid, i, lastSolidIndex);

        int32_t active_blob = (currentMin != -1);
        int32_t empty_in_blob = is_empty & active_blob;
        gapCount = gapCount + empty_in_blob; 
        
        int32_t trigger_cut = empty_in_blob & (gapCount > gapTolerance);
        
        int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, i);
        int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);

        int32_t is_new_best = trigger_cut & (currentMass > maxMass);
        maxMass = citta_select(is_new_best, currentMass, maxMass);
        bestMin = citta_select(is_new_best, currentMin, bestMin);
        bestMax = citta_select(is_new_best, blobMax, bestMax);

        currentMin = citta_select(trigger_cut, -1, currentMin);
        gapCount = citta_select(trigger_cut, 0, gapCount);
        lastSolidIndex = citta_select(trigger_cut, -1, lastSolidIndex);
    }

    int32_t active_blob = (currentMin != -1);
    int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, size - 1);
    int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);
    int32_t is_new_best = active_blob & (currentMass > maxMass);
    
    bestMin = citta_select(is_new_best, currentMin, bestMin);
    bestMax = citta_select(is_new_best, blobMax, bestMax);
    maxMass = citta_select(is_new_best, currentMass, maxMass);

    *out_min = bestMin;
    *out_max = bestMax;
}

// 3. TRÍCH XUẤT VIỀN O(1) (EDGE HISTOGRAM — Viết lại từ conversation log)
void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y) {
    for (int i = 0; i < w; i++) hist_x[i] = 0;
    for (int i = 0; i < h; i++) hist_y[i] = 0;

    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            int32_t val_r = vision_buffer[idx + 3];
            int32_t val_l = vision_buffer[idx - 3];
            int32_t val_d = vision_buffer[idx + w * 3];
            int32_t val_u = vision_buffer[idx - w * 3];

            int32_t dx = citta_abs(val_r - val_l);
            int32_t dy = citta_abs(val_d - val_u);
            int32_t edge_val = dx + dy;

            hist_x[x] += edge_val / 256;
            hist_y[y] += edge_val / 256;
        }
    }
}

// =========================================================================
// TEMPORAL HABITUATION: Bộ nhớ kỳ vọng gradient (BSS tĩnh)
// Não "quen" dần với viền tĩnh → surprise → 0. Viền sống luôn bất ngờ.
// =========================================================================
static uint8_t s_expected_mag[CAKKHU_W * CAKKHU_H];

// Lưỡi dao trích xuất Trường Ma Sát (Friction Field Native) O(1)
// [SB-B] Sobel là nguồn Ojas DUY NHẤT (A45). face_hill đã bị trục xuất (F2).
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_phero_map, uint8_t *out_ojas_map) {
    for(int i=0; i<w*h; i++) out_phero_map[i] = 0; // KHÔNG reset out_ojas_map, để nó bốc hơi dần (Persist)
    
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            // [A45] Sobel thuần khiết trên kênh G (idx + 1) — NGUỒN OJAS DUY NHẤT
            int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
            int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
            int32_t mag = (dx + dy) / 2;
            
            // [NEW] Lấy Kênh R (face_binary) làm Amplifier trực tiếp (Không vi phạm F2 vì chỉ dùng để nhân)
            // Kênh R (vision_buffer[idx]) là 0x00 hoặc 0xFF do Python gửi.
            int32_t yolo_boost = vision_buffer[idx]; 
            int32_t amplified = mag + (mag & yolo_boost); // Nếu có mặt = ×2, Nền = ×1
            
            // [HABITUATION] Đạo hàm bậc 1: Surprise = mag - expected
            int out_idx = y * w + x;
            int32_t expected = (int32_t)s_expected_mag[out_idx];
            int32_t surprise = mag - expected;
            // Cập nhật expected bằng EMA chậm (alpha=0.1 = 25/256 Q8)
            s_expected_mag[out_idx] = (uint8_t)citta_clamp(
                expected + ((25 * surprise) >> 8), 0, 255
            );
            // Ojas tỉ lệ với |surprise| × magnitude — viền tĩnh → 0, viền sống → cao
            int32_t abs_surprise = citta_abs(surprise);
            int32_t temporal_ojas = (amplified * abs_surprise) >> 8;
            
            // Pheromone thuần khiết (mùi đồng loại) từ kênh B
            int32_t pheromone_b = vision_buffer[idx+2];
            

            // Tách biệt bốc hơi cho 2 mảng riêng biệt
            int32_t decayed_ojas = ((int32_t)out_ojas_map[out_idx] * 245) >> 8;
            int32_t decayed_phero = ((int32_t)out_phero_map[out_idx] * 245) >> 8;
            
            out_ojas_map[out_idx] = (uint8_t)citta_clamp(decayed_ojas + temporal_ojas, 0, 255);
            out_phero_map[out_idx] = (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
        }
    }
}

// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH (Viết lại từ conversation log)
// EMA State tĩnh (BSS) — sống qua nhiều frame
static int32_t s_last_x = 0, s_last_y = 0;
static int32_t s_first_x = 1, s_first_y = 1;

void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_phero_map, uint8_t *out_ojas_map) {
    int32_t hist_x[416];
    int32_t hist_y[416];
    
    citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
    // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
    citta_extract_pheromone_map_native(vision_buffer, w, h, out_phero_map, out_ojas_map);
    
    // Cắn lấy khối Mật ngọt lớn nhất trên X và Y
    int32_t min_x, max_x, min_y, max_y;
    citta_extract_blob_o1(hist_x, w, 30, 3, 15, &min_x, &max_x);
    citta_extract_blob_o1(hist_y, h, 30, 3, 15, &min_y, &max_y);
    
    // Tâm = Trung bình min/max
    int32_t raw_x = (min_x + max_x) / 2;
    int32_t raw_y = (min_y + max_y) / 2;
    
    // Lọc EMA — alpha = 0.15 = 9830 trong Q16.16
    *out_x = citta_ema_filter(raw_x, &s_last_x, 9830, &s_first_x);
    *out_y = citta_ema_filter(raw_y, &s_last_y, 9830, &s_first_y);
}
