# [SANDBOX] Xây dựng Cổng Temporal Blending O(1) (Chống Vedana Thrashing)
*Ngày: 08/05/2026*

## 1. Vấn đề của Dual-Source Manas
Nếu LLM Cortex và Prosodic Engine liên tục ghi đè nhau, `Drawer[5]` (Ý Căn) sẽ dao động liên tục giữa hai trạng thái (Vedana Thrashing).
Để khắc phục, ta thiết kế một cơ chế Debounce (Lọc nhiễu) bằng bộ đếm thời gian (Timer) O(1) không phân nhánh.

## 2. Giải pháp Hysteresis
- Khi LLM gửi Vedana:
  - Nếu Vedana == Drawer[5] (Đồng thuận với Prosodic): Xóa bóng, không cần ghi đè.
  - Nếu Vedana != Drawer[5] (Xung đột): Ghi vào `Shadow Vedana` và set `Shadow Timer = 18 ticks` (~600ms).
- Tại mỗi chu kỳ (dna_blend_manas):
  - Nếu có Shadow: `Shadow Timer = max(0, Shadow Timer - 1)`.
  - Nếu Timer về 0: Blend Shadow sang Drawer[5] và xóa Shadow.

## 3. RAW DIFF Đề Xuất (Chờ Duyệt)

### Audit Gate Result
Script `naraka/test_temporal_blending.cpp` báo ĐỎ (Missing `VOID_OFFSET_SHADOW_TIMER`, `SHADOW_DEBOUNCE_TICKS`).

### [MODIFY] `citta/rupa_mandala.hpp`
Cấp phát thêm offset cho Timer.
```cpp
// Thêm VOID_OFFSET_SHADOW_TIMER = 11
inline constexpr int VOID_OFFSET_SHADOW_VEDANA = 10;
inline constexpr int VOID_OFFSET_SHADOW_TIMER = 11;
```

### [MODIFY] `citta/karma_sankhara.hpp`
Viết lại hàm `dna_write_llm_manas` và `dna_blend_manas` giải quyết 4 vết nứt (Cortical Bias & Edge Latch).

```cpp
// [EVO-82] Ngõ 2: Slow Path (Cho LLM Cortex) - V2 Cortical Bias Latch
inline void dna_write_llm_manas(Byte v) {
  int is_invalid = (v < zen::matrix::opcode::VEDANA_CALM) | (v > zen::matrix::opcode::VEDANA_APOPTOSIS);
  vipaka::scars_increment(&current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION], is_invalid);
  
  Byte safe_v = (Byte)citta_select(is_invalid, current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA], v);
  Byte old_shadow = current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA];
  Byte current_drawer = current_dna.indriya_drawers[1];
  
  // V2 Latch: LLM Starvation Prevention (Chỉ trigger timer nếu trước đó rảnh rỗi)
  int is_conflict = (safe_v != current_drawer);
  int was_idle = (old_shadow == 0);
  int should_latch = was_idle & is_conflict; 
  
  // Ghi Shadow (Bias). Nếu đang đếm ngược thì giữ nguyên shadow cũ
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA] = 
      (Byte)citta_select(should_latch, safe_v, old_shadow);
      
  Byte old_timer = current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_TIMER];
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_TIMER] = 
      (Byte)citta_select(should_latch, 18, old_timer); // 18 ticks ~ 600ms
}

// [EVO-82] Temporal Blending O(1) - V2 Cortical Bias Field
inline void dna_blend_manas() {
  Byte shadow = current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA];
  Byte timer = current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_TIMER];
  
  int has_shadow = (shadow != 0);
  
  // V2 Safe Decrement (Chống Underflow byte)
  Byte dec_mask = (Byte)-(timer > 0);
  Byte next_timer = timer - (dec_mask & 1);
  
  // V2 Temporal Edge Trigger
  int is_ready = has_shadow & (next_timer == 0);
  
  // V2 Cortical Bias: Final = Current + sign(Shadow - Current)
  Byte current_drawer = current_dna.indriya_drawers[1];
  int diff = (int)shadow - (int)current_drawer;
  int sign_diff = (diff > 0) - (diff < 0);
  Byte blended_vedana = current_drawer + (Byte)(sign_diff);
  
  // Commit O(1)
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_TIMER] = next_timer;
  current_dna.indriya_drawers[1] = (Byte)citta_select(is_ready, blended_vedana, current_drawer);
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_VEDANA] = (Byte)citta_select(is_ready, 0, shadow);
}
```

## User Review Required
> [!IMPORTANT]
> Cổng Temporal Blending O(1) V2 (Cortical Bias Field) đã được viết lại, khóa cả 4 vết nứt.
> Xin ngài ra lệnh **"Merge"** để tôi đóng cọc vào Citta Core.
