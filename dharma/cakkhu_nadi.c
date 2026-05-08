// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý. [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
//
#include "cakkhu_nadi.h"
#include "dharma/ssot_ganita.h"



// =========================================================================

char indriya_bss_arena[2076672 + 8];
size_t indriya_arena_offset = 0;
void *indriya_alloc(size_t size) {
  size_t aligned_size = (size + 7) & ~7;
  size_t current_offset = indriya_arena_offset;
  indriya_arena_offset += aligned_size;
  return (void *)(&indriya_bss_arena[current_offset]);
}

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
// = Pheromone// Khối Trường Ma Sát 2D
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h,
                                        uint8_t *out_loka_matrix) {
  // Không cần memset 0 vì ta ghi đè kênh

  for (int y = 1; y < h - 1; y++) {
    for (int x = 1; x < w - 1; x++) {
      int idx = (y * w + x) * 3;
      // [A45] Sobel thuần khiết trên kênh G (idx + 1) — phát hiện CÓ VIỀN
      int32_t dx =
          citta_abs(vision_buffer[idx + 1 + 3] - vision_buffer[idx + 1 - 3]);
      int32_t dy = citta_abs(vision_buffer[idx + 1 + w * 3] -
                             vision_buffer[idx + 1 - w * 3]);
      
      // Nhân cường độ Sobel lên 3 lần để hốc mắt, viền đen nổ tung trên Lục địa
      int32_t mag = citta_min((dx + dy) * 3, 255);

      // [FILTRATION] Áp dụng mặt nạ Mắt Ruồi (Kênh R) để lọc sạch vân trên
      // tường. Nếu không có mặt (ojas_mask = 0x00), amplified = 0.
      int32_t ojas_mask = vision_buffer[idx];
      int32_t amplified = mag & ojas_mask;

      // ════════════════════════════════════════════════════════
      // [PARABOL] Tích phân thời gian tĩnh thay vì đạo hàm
      // ════════════════════════════════════════════════════════
      int out_idx = y * w + x;

      // [EVO-63] (Round 5) Guard: Toàn bộ Lục Địa (ojas_mask) là Thức Ăn (Ojas).
      int32_t has_signal = -(ojas_mask > 0);

      // Đếm thời gian tĩnh: tăng nếu có viền, giảm nhanh (bốc hơi) nếu mất viền
      // [EVO-63 Round 13] Tăng mọc (+8), giảm bốc hơi (-1) để Ojas vững như
      // thạch
      int32_t cur_dwell = (int32_t)s_dwell_time[out_idx];
      s_dwell_time[out_idx] =
          citta_formula_nadi_dwell(has_signal, cur_dwell, 8, 1);

      // [EVO-63 Round 12] Cấm sử dụng Parabola cho Khuôn Mặt (Ojas Tĩnh)!
      // Parabola sẽ biến dwell=255 thành Ojas=0, tạo ra Lỗ Đen (Donut Hole)
      // giữa khuôn mặt, khiến amip nở ra ở tâm bị chết đói. Thức ăn tĩnh phải
      // LUÔN bão hòa 255!
      int32_t dwell = (int32_t)s_dwell_time[out_idx];
      // Đất nền phẳng (Tidal flat) là 60. Viền máu/Hốc mắt cộng thêm 120 thành Đỉnh núi (180).
      int32_t base_ojas = citta_min(dwell * 2, 60); 
      int32_t edge_bonus = citta_min(amplified, 120); 
      int32_t combined = base_ojas + edge_bonus;
      int32_t temporal_ojas = combined & has_signal;

      // [EVO-12 §FOSSIL] Rupa (Bin Xác) ĐÃ BỊ TƯỚC QUYỀN. 
      // Giờ đây Rupa Map chỉ chứa Ojas Tĩnh (Đồng cỏ) do Python quản lý.
      // C++ Eye KHÔNG được phép ghi vào đây để tránh làm hỏng đồng cỏ.
      // out_rupa_map[out_idx] = (uint8_t)yolo_boost; [REMOVED]

      // Pheromone thuần khiết (mùi đồng loại) từ kênh B
      int32_t pheromone_b = vision_buffer[idx + 2];

      // [EVO-76] Ojas ĐỘNG (Khuôn mặt) ghi trực tiếp vào Kênh R của Loka
      out_loka_matrix[out_idx * 5 + 0] =
          (uint8_t)citta_clamp(temporal_ojas, 0, 255);

      // [EVO-76] Gọi công thức Lõi để tiêu biến Pheromone
      out_loka_matrix[out_idx * 5 + 3] = (uint8_t)citta_formula_phero_decay(
          out_loka_matrix[out_idx * 5 + 3], pheromone_b);
    }
  }
}

// ĐỘNG CƠ QUÉT SINH THÁI (AIP9 SWEEP-LINE PDE)
void citta_membrane_sweep_line(uint8_t *loka, int w, int h) {
    static int rain_salt = 0;
    rain_salt++;

    for (int y = 0; y < h - 1; y++) {
        // Khởi tạo tia bóng râm từ rìa trái (Tạt ngang)
        int32_t incoming_shadow = 0;
        
        for (int x = 0; x < w - 1; x++) {
            int idx = (y * w + x) * 5;
            int32_t r = loka[idx + 0]; // Ojas
            int32_t g = loka[idx + 1]; // Necromass
            int32_t b = loka[idx + 2]; // Water
            
            // 0. Mưa Nhiệt Động Học (Thermodynamic Rain) - citta_aip9_quantum_rain
            // Xác suất mưa phụ thuộc môi trường: Bóng râm kéo mây, Nắng gắt (Ojas) xua mây
            int drop = ((x * 13) ^ (y * 17) ^ rain_salt) & 255;
            int rain_chance = 8 + (incoming_shadow >> 3) - (r >> 4); 
            int is_rain = -(drop < rain_chance); 
            int rain_amount = 50 & is_rain; // [EVO-80] Mưa nhiệt đới: Mỗi giọt cấp +50 Nước
            b = citta_min(b + rain_amount, 255);
            // 1. Phản ứng (Reaction) - CÚP CẦU DAO NĂNG LƯỢNG VÔ HẠN
            int32_t new_r = citta_aip9_reaction_decomposition(r, g, b, 2);
            g = citta_aip9_reaction_decomposition_loss(g, b, 2);
            r = new_r;
            b = citta_aip9_reaction_evaporation(b, r, incoming_shadow, 4); // [EVO-80] Giảm tốc bốc hơi (shift 3 -> 4)
            
            // 2. Khuếch tán (Diffusion) - Nước chảy lan
            int right_idx = (y * w + x + 1) * 5;
            int32_t flow_x = citta_diffusion(b, loka[right_idx + 2], 2);
            b -= flow_x;
            loka[right_idx + 2] += flow_x;

            int down_idx = ((y + 1) * w + x) * 5;
            int32_t flow_y = citta_diffusion(b, loka[down_idx + 2], 2);
            b -= flow_y;
            loka[down_idx + 2] += flow_y;
            
            // 3. Dịch chuyển tia Bóng râm (Advection)
            incoming_shadow = citta_aip9_advection_shadow(incoming_shadow, r, 5);
            
            // Lưu trạng thái
            loka[idx + 0] = (uint8_t)r;
            loka[idx + 1] = (uint8_t)g;
            loka[idx + 2] = (uint8_t)b;
        }
    }
}

// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH
void citta_phototropism_sense(int32_t *vision_buffer, int w, int h,
                              uint8_t *out_loka_matrix) {
  // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
  citta_extract_pheromone_map_native(vision_buffer, w, h, out_loka_matrix);
  // Khởi động cuồng phong sinh thái
  citta_membrane_sweep_line(out_loka_matrix, w, h);
}

// [EVO-77 §9] Bounded Instability - Cổng xả STDOUT với Double Sync
void kamma_motor_emit(int32_t motor_l, int32_t motor_r) {
    KammaMotorFrame frame;
    frame.sync1 = 0xAA;
    frame.sync2 = 0x55;
    
    // Clamp to uint8_t [0, 255]
    int32_t ml = citta_clamp(motor_l, 0, 255);
    int32_t mr = citta_clamp(motor_r, 0, 255);
    
    frame.motor_l = (uint8_t)ml;
    frame.motor_r = (uint8_t)mr;
    frame.checksum = frame.sync1 ^ frame.sync2 ^ frame.motor_l ^ frame.motor_r;
    
    // Syscall raw x86_64
    long ret;
    __asm__ volatile(
        "syscall"
        : "=a" (ret)
        : "0" (1), "D" (1), "S" (&frame), "d" (sizeof(KammaMotorFrame))
        : "rcx", "r11", "memory"
    );
}
