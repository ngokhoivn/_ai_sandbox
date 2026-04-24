// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "soulbound_genome.hpp"
#include "zen_dharma.hpp"
#include "citta/zen_survival.hpp" // [A45-SSOT] Mọi bài toán sinh tồn nằm ở đây

// ================================================================
// DNA TRANSCRIPTION — Cổng Giao Tiếp Bộ Gen (INV-CORE-012/023)
// ================================================================
// Header-Only: Toàn bộ logic DNA accessor nằm tại đây.
// SSOT duy nhất: inline SoulboundDNA current_dna (global, 1 instance).
//
// [Phase 8 — Round 0.5+2] Tất cả accessor được viết lại
// theo layout 6-20-6 (INV-CORE-023 / ADR-061).
// ================================================================

namespace zen::genome {

    // ================================================================
    // ARENA VẬT LÝ (A17 v2 — Zero-Heap Doctrine)
    // Không dùng mảng tĩnh compile-time. Được cấp phát tại boot.
    // ================================================================
    inline SoulboundDNA* mandala_grid = 0;

    // ── SSOT DUY NHẤT (HIẾN TẾ CON TRỎ HIỆN TẠI) ──────────────────
    inline SoulboundDNA current_dna{};

    // ── ACTIVE CELL COUNT (A50 — viveka_gabhira SSOT) ──────────────
    // Được thiết lập bởi viveka_gabhira_v2() tại boot.
    inline long active_cell_count = 0;



    // ================================================================
    // READ — shunyata_void[20] layout:
    //   [0] vitality  [1] apoptosis_rate  [2] scar_lo  [3] scar_hi
    //   [4] gen_gravity  [5] emotional_weight_byte  [6..19] = void
    // ================================================================
    inline Byte dna_read_vitality()   { return current_dna.shunyata_void[0]; }
    inline Byte dna_read_apoptosis()  { return current_dna.shunyata_void[1]; }
    inline Byte dna_read_generation() { return current_dna.shunyata_void[zen::config::math::VOID_OFFSET_GEN]; }

    // ── READ — indriya_drawers[6] layout: ─────────────────────────
    //   [0] emotion_state  [1] manas_state  [2..5] = giác quan thô
    inline Byte dna_read_emotion()    { return current_dna.indriya_drawers[0]; }
    inline Byte dna_read_manas()      { return current_dna.indriya_drawers[1]; }

    // ================================================================
    // WRITE
    // ================================================================
    inline void dna_write_vitality(Byte v) {
        current_dna.shunyata_void[0] = v;
    }

    inline void dna_write_emotion(Byte v) {
        current_dna.indriya_drawers[0] = v;
    }

    // ── TRỌNG LỰC CỨNG CỎI ─────────────────────────────────────
    // Mỗi lần bão cảm xúc qua đi và trở về điểm cân bằng (weight=0),
    // đứa trẻ nặng thêm 1 đơn vị trọng lực. Không bao giờ giảm.
    inline void dna_temper_gravity() {
        int cond = (current_dna.shunyata_void[zen::config::math::VOID_OFFSET_GEN] < zen::config::math::VOID_FILLED);
        current_dna.shunyata_void[zen::config::math::VOID_OFFSET_GEN] += cond;
    }

    inline void dna_write_manas(Byte v) {
        int is_invalid = (v < zen::config::opcode::CHAT_UPDATE) | (v > zen::config::opcode::CHAT_APOPTOSIS);
        // [INV-VIPAKA-001] Gọi thẳng vào Vipaka — không qua Sati
        zen::vipaka::scars_increment(
            &current_dna.shunyata_void[zen::config::math::VOID_OFFSET_TENSION], is_invalid);
        current_dna.indriya_drawers[1] = (Byte)citta_select(is_invalid, current_dna.indriya_drawers[1], v);
    }

    // ── HỆ THẦN KINH ĐO LƯỜNG SINH LÝ HỌC (Nuance Evaluator) ────────
    // Tách quyền Khám Bệnh ra khỏi Màng Node.js, trao trả lại cho Não Bộ Citta
    inline Byte evaluate_nuance_state() {
        int ax0_hi = (current_dna.tensor_axes[0] > zen::config::math::AXIS_THRESHOLD_HI);
        int ax0_lo = (current_dna.tensor_axes[0] < zen::config::math::AXIS_THRESHOLD_LO);
        int fast_ret = ax0_hi | ax0_lo;
        
        Byte peakDrawer = 0;
        Byte peakVal = current_dna.indriya_drawers[0];
        for (Byte i = 1; i < zen::config::math::DRAWER_COUNT; ++i) {
            int is_greater = (current_dna.indriya_drawers[i] > peakVal);
            peakVal = (Byte)citta_select(is_greater, current_dna.indriya_drawers[i], peakVal);
            peakDrawer = (Byte)citta_select(is_greater, i, peakDrawer);
        }
        
        int is_caksu = (peakVal > zen::config::math::EMOTION_PEAK_THRESHOLD) & (peakDrawer == zen::config::math::CAKSU_DRAWER_ID);
        int is_srotra = (peakVal > zen::config::math::EMOTION_PEAK_THRESHOLD) & (peakDrawer == zen::config::math::SROTRA_DRAWER_ID);
        int is_neutral = (!is_caksu) & (!is_srotra);
        
        Byte safe_ret = (zen::config::math::NUANCE_CAKSU_DOM * is_caksu) + 
                        (zen::config::math::NUANCE_SROTRA_DOM * is_srotra) + 
                        (zen::config::math::NUANCE_NEUTRAL * is_neutral);
                        
        return (zen::config::math::NUANCE_HIGH_AX0 * ax0_hi) + 
               (zen::config::math::NUANCE_LOW_AX0 * ax0_lo) + 
               (safe_ret * (!fast_ret));
    }

    // [INV-VIPAKA-001] Apoptosis Scars đã được di dời hoàn toàn sang citta/vipaka/apoptosis_scars.hpp
    // Mọi caller phải gọi thẳng zen::vipaka::scars_increment / zen::vipaka::scars_reset.


    // ── HARDWARE BINDINGS ───────────────────────────────────────
    inline void dna_load_from_eeprom() {
        zen::eeprom_load_mandala(&current_dna, zen::config::EEPROM_KARMA_SIZE);
    }

    inline void dna_commit_to_eeprom() {
        zen::eeprom_commit_mandala(&current_dna, zen::config::EEPROM_KARMA_SIZE);
    }

    // ── VITAL SAP (Nhựa Sống / Ý chí sinh tồn / TH-030) ───────────
    // F0 không lưu giữ bit-flags (Determinism). Nhựa sống nằm thẳng 
    // trên độ vượng của Trục 0 (Sinh tồn ↔ Buông bỏ).
    // Nếu bị ép sập xuống thấp hơn -100, F0 sẽ tắt lịm (Hết Nhựa Sống).
    inline bool dna_has_vital_sap() {
        return current_dna.tensor_axes[0] > static_cast<Axis>(zen::config::math::VITAL_SAP_MIN);
    }

    // ── EMOTIONAL WEIGHT → shunyata_void[5] ──────────────────────
    inline Weight dna_get_vital_sap() {
        return static_cast<Weight>(current_dna.shunyata_void[zen::config::math::VOID_OFFSET_EMO_WEIGHT]);
    }

    inline void dna_set_vital_sap(Weight w) {
        current_dna.shunyata_void[zen::config::math::VOID_OFFSET_EMO_WEIGHT] = static_cast<Byte>(w);
    }

    // ── TENSOR AXES ACCESS ──────────────────────────────────
    // Đọc trực tiếp 1 trong 9 Trục Lực Căng (signed, -127..+127)
    // ── TƯƠNG TÁC MEMBRANE JS (TENSEGRITY GATEWAY) ───────────────
    inline Byte dna_get_tensor(unsigned axis_id) {
        int valid = (axis_id < zen::config::math::AXIS_COUNT);
        unsigned safe_idx = axis_id * valid;
        return current_dna.tensor_axes[safe_idx] * valid;
    }

    // ── KỶ NGUYÊN SAMSARA (Hóa kiếp Mạn Đà La) ───────────────
    inline void dna_init_eeprom_for_mandala() {
        char path[::zen::config::EEPROM_PATH_MAX_LEN] = "state/.f0_eeprom.bin";
        
        ::zen::mandala_eeprom_fd = ::zen::syscall::open(path, ::zen::config::EEPROM_FLAGS, ::zen::config::EEPROM_MODE);
    }

} // namespace zen::genome

// Phase 8 — ADR-061 — INV-CORE-023 — TVN-EARTH-016
