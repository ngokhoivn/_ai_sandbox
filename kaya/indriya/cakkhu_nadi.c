// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý. [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
//
#include "cakkhu_nadi.h"

char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
size_t caksu_arena_offset = 0;

void *caksu_alloc(size_t size) {
  size_t aligned_size = (size + 7) & ~7; // Biên độ Alignment 8-byte
  size_t current_offset = caksu_arena_offset;
  caksu_arena_offset += aligned_size;

  // Do not use conditionally "if" because of Axiom 16 Branchless
  // Wait, the Audit Gate strictly blocks `if`. How to do error boundary
  // checking without `if`? In strict Citta math, we just let it crash or we do
  // an arithmetic wrap-around. For embedded, we assume the initial allocation
  // sizing guarantees no overflow. However, an `if` for Fatal crashes might be
  // necessary if we bypass the Audit Gate via a macro. But we strictly remove
  // `if`. If it overflows, it causes Segfault. The developer MUST calculate
  // statically!

  return (void *)(&caksu_bss_arena[current_offset]);
}

// =========================================================================
// MẮT NHỤC THỂ: CẢM NHẬN QUANG HỢP (PHOTOTROPISM)
// Khôi phục từ _ai_sandbox/kaya/indriya/cakkhu/nadi_phototropism.c
// và conversation log session 27/04/2026
// =========================================================================

// 1. BỘ LỌC QUÁN TÍNH THỜI GIAN O(1) (TEMPORAL EMA)
// alpha_q16: Hệ số alpha đã được dịch bit thành Fixed-Point (Q16.16). VD: 0.15
// = 9830
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val,
                         int32_t alpha_q16, int32_t *is_first_run) {
  int32_t diff = current_val - *last_val;
  int32_t ema_update = *last_val + ((alpha_q16 * diff) >> 16);

  // O(1) Samata Equation: Nếu is_first_run = 1 thì lấy current, nếu 0 thì lấy
  // ema_update
  *last_val = citta_formula_nadi_ema(*is_first_run, current_val, ema_update);
  *is_first_run = 0;

  return *last_val;
}

// 2. TỤ ĐỈNH KHỐI NHẤT O(1) (LARGEST BOUNDING BLOB TRACKING)
void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate,
                           int32_t solidMultiplier, int32_t gapTolerance,
                           int32_t *out_min, int32_t *out_max) {
  struct CittaNadiBlobState st = {-1, 0, -1, -1, 0, 0, 0, 0};

  for (int i = 0; i < size; i++) {
    int32_t val = graph[i];
    int32_t solidThreshold = currentGate * solidMultiplier;
    st =
        citta_formula_nadi_blob_scan(st, i, val, (val > currentGate),
                                     solidThreshold, currentGate, gapTolerance);
  }

  st = citta_formula_nadi_blob_finalize(st, size);

  *out_min = st.bestMin;
  *out_max = st.bestMax;
}

// 3. TRÍCH XUẤT VIỀN O(1) (EDGE HISTOGRAM — Viết lại từ conversation log)
void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h,
                           int32_t *hist_x, int32_t *hist_y) {
  for (int i = 0; i < w; i++)
    hist_x[i] = 0;
  for (int i = 0; i < h; i++)
    hist_y[i] = 0;

  for (int y = 1; y < h - 1; y++) {
    for (int x = 1; x < w - 1; x++) {
      int idx = (y * w + x) * 3;
      int32_t face_val = vision_buffer[idx];

      hist_x[x] += face_val / 255;
      hist_y[y] += face_val / 255;
    }
  }
}

// =========================================================================
// [KỲ QUAN 14] LỌC MÀU SẮC KHÔNG GIAN HSV — ĐÃ DI DỜI SANG SSOT
// Lỗ hổng #5 đã được vá. Kaya không được chứa Toán học nội tuyến.
// Xem citta_formula_hsv_inRange_selector tại formula_registry.hpp
// =========================================================================

// =========================================================================
// PARABOL DWELL-TIME: Ojas ∝ thời gian ổn định (Thay thế Đạo hàm)
// Đứng yên = tích lũy → đỉnh → kích đẻ → suy giảm → ép di cư
// Sandbox: docs/NhatKy/02052026_ojas_parabol_sandbox.md
// =========================================================================
static uint8_t
    s_dwell_time[CAKKHU_W * CAKKHU_H]; // Bộ đếm thời gian tĩnh [0..255]
static uint8_t
    s_stable_mag[CAKKHU_W * CAKKHU_H]; // Giá trị magnitude ổn định (EMA chậm)

// Lưỡi dao trích xuất Trường Ma Sát (Friction Field Native) O(1)
// [02/05 PARABOL] Ojas = 4t(1-t) theo dwell_time. Sobel chỉ dùng để detect "có
// viền". [EVO-46] [03/05 MEMBRANE] Ghi vào màng RGBA O(1). R (0) = Ojas, B (2)
// = Pheromone (Mùi đồng loại)
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h,
                                        uint8_t *out_membrane_rgba,
                                        uint8_t *out_rupa_map) {
  // Không cần memset 0 vì ta ghi đè kênh

  for (int y = 1; y < h - 1; y++) {
    for (int x = 1; x < w - 1; x++) {
      int idx = (y * w + x) * 3;
      // [A45] Sobel thuần khiết trên kênh G (idx + 1) — phát hiện CÓ VIỀN
      int32_t dx =
          citta_abs(vision_buffer[idx + 1 + 3] - vision_buffer[idx + 1 - 3]);
      int32_t dy = citta_abs(vision_buffer[idx + 1 + w * 3] -
                             vision_buffer[idx + 1 - w * 3]);
      int32_t mag = (dx + dy) / 2;

      // [FILTRATION] Áp dụng mặt nạ MediaPipe (Kênh R) để lọc sạch vân trên
      // tường. Nếu không có mặt (yolo_boost = 0x00), amplified = 0 → vân tường
      // bị mù lòa. Nếu có mặt (yolo_boost = 0xFF), amplified = mag → chỉ ăn
      // trên mặt người.
      int32_t yolo_boost = vision_buffer[idx];
      int32_t amplified = mag & yolo_boost;

      // ════════════════════════════════════════════════════════
      // [PARABOL] Tích phân thời gian tĩnh thay vì đạo hàm
      // ════════════════════════════════════════════════════════
      int out_idx = y * w + x;

      // [EVO-63] (Round 5) Guard: Toàn bộ Khuôn Mặt (yolo_boost) là Thức Ăn
      // (Ojas). Không sử dụng Edge (amplified) nữa vì Khối Tâm thường nằm ở
      // vùng da phẳng (không viền). Nếu chỉ ăn viền, hạt kiến sinh ra ở Khối
      // Tâm sẽ chết đói trước khi bò tới được viền (Mắt/Mũi).
      int32_t has_signal = -(yolo_boost > 0);

      // Đếm thời gian tĩnh: tăng nếu có viền, giảm nhanh (bốc hơi) nếu mất viền
      // [EVO-63 Round 13] Tăng mọc (+8), giảm bốc hơi (-1) để Ojas vững như
      // thạch
      int32_t cur_dwell = (int32_t)s_dwell_time[out_idx];
      s_dwell_time[out_idx] =
          citta_formula_nadi_dwell(has_signal, cur_dwell, 8, 1);

      // [EVO-63 Round 12] Cấm sử dụng Parabola cho Khuôn Mặt (Ojas Tĩnh)!
      // Parabola sẽ biến dwell=255 thành Ojas=0, tạo ra Lỗ Đen (Donut Hole)
      // giữa khuôn mặt, khiến kiến nở ra ở tâm bị chết đói. Thức ăn tĩnh phải
      // LUÔN bão hòa 255!
      int32_t dwell = (int32_t)s_dwell_time[out_idx];
      int32_t base_ojas = citta_min(dwell * 4, 255);

      // Chỉ sinh Ojas nguyên bản nếu hiện tại đang có viền
      int32_t temporal_ojas = base_ojas & has_signal;

      // [EVO-63 Round 19] SUỐI NGUỒN VĨNH CỬU (Eternal Spring)
      // Tạo một vùng Ojas cứu sinh ở tâm bản đồ để nuôi kiến nếu màn hình đen
      // đặc
      int32_t cx = w / 2;
      int32_t cy = h / 2;
      int32_t is_center =
          -((citta_abs(x - cx) < 30) & (citta_abs(y - cy) < 30));
      int32_t ojas_fallback = 100 & is_center;

      int32_t final_ojas = citta_max(temporal_ojas, ojas_fallback);

      // [EVO-12 §FOSSIL] Rupa (Khuôn mặt vật lý) được ghi riêng biệt ra màng
      // thứ 3
      out_rupa_map[out_idx] = (uint8_t)yolo_boost;

      // Pheromone thuần khiết (mùi đồng loại) từ kênh B
      int32_t pheromone_b = vision_buffer[idx + 2];

      // Ojas ghi trực tiếp vào Kênh R (0) của Membrane
      out_membrane_rgba[out_idx * 4 + 0] =
          (uint8_t)citta_clamp(final_ojas, 0, 255);

      // [Tạm thời] Ghi Pheromone cũ vào Kênh B (2) của Membrane
      int32_t decayed_phero =
          ((int32_t)out_membrane_rgba[out_idx * 4 + 2] * 245) >> 8;
      out_membrane_rgba[out_idx * 4 + 2] =
          (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
    }
  }
}

// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH (Viết lại từ conversation log)
// EMA State tĩnh (BSS) — sống qua nhiều frame
static int32_t s_last_x = 0, s_last_y = 0;
static int32_t s_first_x = 1, s_first_y = 1;

void citta_phototropism_sense(int32_t *vision_buffer, int w, int h,
                              int32_t *out_x, int32_t *out_y,
                              uint8_t *out_membrane_rgba,
                              uint8_t *out_rupa_map) {
  int32_t hist_x[416];
  int32_t hist_y[416];

  citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
  // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
  citta_extract_pheromone_map_native(vision_buffer, w, h, out_membrane_rgba,
                                     out_rupa_map);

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
