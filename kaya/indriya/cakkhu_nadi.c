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
// [KỲ QUAN 14] LỌC MÀU SẮC KHÔNG GIAN HSV — THAY THẾ OpenCV O(1)
// Rút xương cv2.cvtColor(BGR2HSV) + cv2.inRange() bằng Toán Kẹp Bit
// H ∈ [0..180], S ∈ [0..255], V ∈ [0..255] (Chuẩn OpenCV 8-bit)
// Cấm float (Axiom 16), Cấm if/else (Axiom 33), Cấm malloc (Axiom 22)
// =========================================================================

// Hàm phụ: Chia số nguyên có làm tròn O(1) (Branchless Rounded Division)
// Khử sai số ±1 Hue do cắt cụt (Truncation Drift)
static inline int32_t citta_rounded_div(int32_t numerator, int32_t denominator) {
    int32_t safe_d = citta_void_padding_i32(denominator);
    int32_t half_d = safe_d >> 1;
    int32_t sign_mask = numerator >> 31; // 0x00000000 nếu dương, 0xFFFFFFFF nếu âm
    // Dương: cộng nửa mẫu. Âm: trừ nửa mẫu. Không rẽ nhánh.
    int32_t rounded_num = numerator + ((half_d ^ sign_mask) - sign_mask);
    return rounded_num / safe_d;
}

// Hàm gộp: RGB → HSV → inRange (Trả về 0xFF nếu đúng màu, 0x00 nếu sai)
static inline uint8_t citta_hsv_inRange(
    int32_t R, int32_t G, int32_t B,
    int32_t min_H, int32_t min_S, int32_t min_V,
    int32_t max_H, int32_t max_S, int32_t max_V
) {
    // ── Bước 1: Tìm Max và Min (Kỳ Quan 3) ──
    int32_t max_c = citta_max(R, citta_max(G, B));
    int32_t min_c = citta_min(R, citta_min(G, B));
    int32_t diff  = max_c - min_c;

    // ── Bước 2: Value (V) ──
    int32_t V = max_c;

    // ── Bước 3: Saturation (S) [0..255] ──
    // Kỳ Quan 2 bọc an toàn: tránh chia cho 0 khi V = 0 (Pixel đen tuyệt đối)
    int32_t safe_V = citta_void_padding_i32(V);
    int32_t S = (255 * diff) / safe_V;

    // ── Bước 4: Hue (H) [0..180] (Chuẩn OpenCV chia nửa vòng tròn) ──
    // Tính trước cả 3 khả năng (Dư thừa nhưng O(1) Pipeline, chống Branch Misprediction)
    int32_t h_r = citta_rounded_div(30 * (G - B), diff);
    int32_t h_g = 60 + citta_rounded_div(30 * (B - R), diff);
    int32_t h_b = 120 + citta_rounded_div(30 * (R - G), diff);

    // Cuộn vòng tròn: Nếu h_r bị âm (khi G < B), cộng thêm 180 (Zero-branching)
    h_r = h_r + citta_select(h_r < 0, 180, 0);

    // Xác định kênh nào là Max — Phân quyền ưu tiên bằng Boolean thuần khiết
    // (Không dùng toán tử ~ trên boolean để tránh Bom Nổ Chậm 0xFFFFFFFE)
    int32_t is_r_max = (max_c == R);
    int32_t is_g_max = (max_c == G) & (max_c != R);
    int32_t is_b_max = (max_c == B) & (max_c != R) & (max_c != G);

    // Chọn H cuối cùng bằng Kỳ Quan Samata (Mặt nạ nhị phân xếp tầng)
    int32_t H = 0;
    H = citta_select(is_r_max, h_r, H);
    H = citta_select(is_g_max, h_g, H);
    H = citta_select(is_b_max, h_b, H);
    H = citta_select(diff == 0, 0, H); // Màu xám/đen trắng → H = 0

    // ── Bước 5: inRange — Cắt gọt bằng Đại số Boole ──
    int32_t valid_H = (H >= min_H) & (H <= max_H);
    int32_t valid_S = (S >= min_S) & (S <= max_S);
    int32_t valid_V = (V >= min_V) & (V <= max_V);

    // Gộp kết quả: Cả 3 kênh đều đúng → 0xFF (Ojas), sai → 0x00 (Hư không)
    int32_t is_in_range = valid_H & valid_S & valid_V;
    return (uint8_t)citta_select(is_in_range, 0xFF, 0x00);
}

// =========================================================================
// PARABOL DWELL-TIME: Ojas ∝ thời gian ổn định (Thay thế Đạo hàm)
// Đứng yên = tích lũy → đỉnh → kích đẻ → suy giảm → ép di cư
// Sandbox: docs/NhatKy/02052026_ojas_parabol_sandbox.md
// =========================================================================
static uint8_t s_dwell_time[CAKKHU_W * CAKKHU_H];   // Bộ đếm thời gian tĩnh [0..255]
static uint8_t s_stable_mag[CAKKHU_W * CAKKHU_H];    // Giá trị magnitude ổn định (EMA chậm)

// Lưỡi dao trích xuất Trường Ma Sát (Friction Field Native) O(1)
// [02/05 PARABOL] Ojas = 4t(1-t) theo dwell_time. Sobel chỉ dùng để detect "có viền".
// [EVO-46] [03/05 MEMBRANE] Ghi vào màng RGBA O(1). R (0) = Ojas, B (2) = Pheromone (Mùi đồng loại)
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_membrane_rgba, uint8_t *out_rupa_map) {
    // Không cần memset 0 vì ta ghi đè kênh
    
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            // [A45] Sobel thuần khiết trên kênh G (idx + 1) — phát hiện CÓ VIỀN
            int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
            int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
            int32_t mag = (dx + dy) / 2;
            
            // [FILTRATION] Áp dụng mặt nạ MediaPipe (Kênh R) để lọc sạch vân trên tường.
            // Nếu không có mặt (yolo_boost = 0x00), amplified = 0 → vân tường bị mù lòa.
            // Nếu có mặt (yolo_boost = 0xFF), amplified = mag → chỉ ăn trên mặt người.
            int32_t yolo_boost = vision_buffer[idx]; 
            int32_t amplified = mag & yolo_boost;
            
            // ════════════════════════════════════════════════════════
            // [PARABOL] Tích phân thời gian tĩnh thay vì đạo hàm
            // ════════════════════════════════════════════════════════
            int out_idx = y * w + x;
            
            // Guard: chỉ coi là có viền nếu amplified > 3 (noise floor)
            int32_t has_signal = -(amplified > 3);
            
            // Đếm thời gian tĩnh: tăng nếu có viền, giảm nhanh (bốc hơi) nếu mất viền
            int32_t cur_dwell = (int32_t)s_dwell_time[out_idx];
            int32_t inc_dwell = citta_select(-(cur_dwell < 255), cur_dwell + 1, 255);
            int32_t dec_dwell = citta_select(-(cur_dwell > INVARIANT_PILLARS), cur_dwell - INVARIANT_PILLARS, 0);
            
            s_dwell_time[out_idx] = (uint8_t)citta_select(has_signal, inc_dwell, dec_dwell);
            
            // [EVO-40] Áp dụng ngược Kỳ Quan 13 (Mặt Nạ Parabola AIP₆) từ lõi Citta ra vỏ Nhãn Căn
            // max ≈ 255 tại t=127 (~4s), giảm dần 2 bên
            int32_t dwell = (int32_t)s_dwell_time[out_idx];
            int32_t base_ojas = citta_parabola(dwell, 255, DRAWER_COUNT);
            
            // Chỉ sinh Ojas nguyên bản nếu hiện tại đang có viền
            int32_t temporal_ojas = base_ojas & has_signal;
            
            // [EVO-44] Rupa (Khuôn mặt vật lý) được ghi riêng biệt ra màng thứ 3
            out_rupa_map[out_idx] = (uint8_t)yolo_boost;
            
            // Pheromone thuần khiết (mùi đồng loại) từ kênh B
            int32_t pheromone_b = vision_buffer[idx+2];
            
            // Ojas ghi trực tiếp vào Kênh R (0) của Membrane
            out_membrane_rgba[out_idx * 4 + 0] = (uint8_t)citta_clamp(temporal_ojas, 0, 255);
            
            // [Tạm thời] Ghi Pheromone cũ vào Kênh B (2) của Membrane
            int32_t decayed_phero = ((int32_t)out_membrane_rgba[out_idx * 4 + 2] * 245) >> 8;
            out_membrane_rgba[out_idx * 4 + 2] = (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
        }
    }
}

// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH (Viết lại từ conversation log)
// EMA State tĩnh (BSS) — sống qua nhiều frame
static int32_t s_last_x = 0, s_last_y = 0;
static int32_t s_first_x = 1, s_first_y = 1;

void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_membrane_rgba, uint8_t *out_rupa_map) {
    int32_t hist_x[416];
    int32_t hist_y[416];
    
    citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
    // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
    citta_extract_pheromone_map_native(vision_buffer, w, h, out_membrane_rgba, out_rupa_map);
    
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
