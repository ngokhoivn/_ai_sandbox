// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "zen_schema.hpp"

namespace zen {

// ----------------------------------------------------
// [TENSOR] Vikalpa Gati (Từ vikalpa_gati.hpp)
// ----------------------------------------------------
namespace vikalpa {
    struct VikalpaTensor {
        unsigned short shape[config::opcode::VIKALPA_SHAPE_COUNT];
        Byte  dims;
        Byte  tension;
    };
} // namespace vikalpa

// ----------------------------------------------------
// [TENSOR] Soulbound DNA (Từ soulbound_genome.hpp)
// ----------------------------------------------------
namespace genome {
#pragma pack(push, 1)
    struct SoulboundDNA {
        zen::Array<Axis, config::math::AXIS_COUNT> tensor_axes;
        zen::Array<Byte, config::math::DNA_VOID_SIZE> shunyata_void;
        zen::Array<Axis, config::math::DRAWER_COUNT> indriya_drawers;
        zen::Array<Byte, config::math::INVARIANT_PILLARS> invariant_pillars;
    };
#pragma pack(pop)
    static_assert(sizeof(SoulboundDNA) == config::EEPROM_KARMA_SIZE, "INV-CORE-023: Soulbound DNA Layout violated 32-Byte requirement");

    inline SoulboundDNA *mandala_grid = nullptr;
    inline SoulboundDNA current_dna{};
    inline long active_cell_count = 0;

    // READ
    inline Byte dna_read_vitality() { return current_dna.shunyata_void[0]; }
    inline Byte dna_read_apoptosis() { return current_dna.shunyata_void[1]; }
    inline Byte dna_read_generation() { return current_dna.shunyata_void[config::math::VOID_OFFSET_GEN]; }
    inline Byte dna_read_emotion() { return current_dna.indriya_drawers[0]; }
    inline Byte dna_read_manas() { return current_dna.indriya_drawers[1]; }

    // WRITE
    inline void dna_write_vitality(Byte v) { current_dna.shunyata_void[0] = v; }
    inline void dna_write_emotion(Byte v) { current_dna.indriya_drawers[0] = v; }

    inline void dna_temper_gravity() {
        int cond = (current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] < config::math::VOID_FILLED);
        current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] += cond;
    }

    inline void dna_write_manas(Byte v) {
        int is_invalid = (v < config::opcode::CHAT_UPDATE) | (v > config::opcode::CHAT_APOPTOSIS);
        vipaka::scars_increment(&current_dna.shunyata_void[config::math::VOID_OFFSET_TENSION], is_invalid);
        current_dna.indriya_drawers[1] = (Byte)citta_select(is_invalid, current_dna.indriya_drawers[1], v);
    }

    inline Byte evaluate_nuance_state() {
        int ax0_hi = (current_dna.tensor_axes[0] > config::math::AXIS_THRESHOLD_HI);
        int ax0_lo = (current_dna.tensor_axes[0] < config::math::AXIS_THRESHOLD_LO);
        int fast_ret = ax0_hi | ax0_lo;

        Byte peakDrawer = 0;
        Byte peakVal = current_dna.indriya_drawers[0];
        for (Byte i = 1; i < config::math::DRAWER_COUNT; ++i) {
            int is_greater = (current_dna.indriya_drawers[i] > peakVal);
            peakVal = (Byte)citta_select(is_greater, current_dna.indriya_drawers[i], peakVal);
            peakDrawer = (Byte)citta_select(is_greater, i, peakDrawer);
        }

        int is_caksu = (peakVal > config::math::EMOTION_PEAK_THRESHOLD) & (peakDrawer == config::math::CAKSU_DRAWER_ID);
        int is_srotra = (peakVal > config::math::EMOTION_PEAK_THRESHOLD) & (peakDrawer == config::math::SROTRA_DRAWER_ID);
        int is_neutral = (!is_caksu) & (!is_srotra);

        Byte safe_ret = (config::math::NUANCE_CAKSU_DOM * is_caksu) +
                        (config::math::NUANCE_SROTRA_DOM * is_srotra) +
                        (config::math::NUANCE_NEUTRAL * is_neutral);

        return (config::math::NUANCE_HIGH_AX0 * ax0_hi) +
               (config::math::NUANCE_LOW_AX0 * ax0_lo) +
               (safe_ret * (!fast_ret));
    }

    inline void dna_load_from_eeprom() {
        eeprom_load_mandala(&current_dna, config::EEPROM_KARMA_SIZE);
    }

    inline void dna_commit_to_eeprom() {
        eeprom_commit_mandala(&current_dna, config::EEPROM_KARMA_SIZE);
    }

    inline bool dna_has_vital_sap() {
        return current_dna.tensor_axes[0] > static_cast<Axis>(config::math::VITAL_SAP_MIN);
    }

    inline Weight dna_get_vital_sap() {
        return static_cast<Weight>(current_dna.shunyata_void[config::math::VOID_OFFSET_EMO_WEIGHT]);
    }

    inline void dna_set_vital_sap(Weight w) {
        current_dna.shunyata_void[config::math::VOID_OFFSET_EMO_WEIGHT] = static_cast<Byte>(w);
    }

    inline Byte dna_get_tensor(unsigned axis_id) {
        int valid = (axis_id < config::math::AXIS_COUNT);
        unsigned safe_idx = axis_id * valid;
        return current_dna.tensor_axes[safe_idx] * valid;
    }

    inline void dna_init_eeprom_for_mandala() {
        char path[config::EEPROM_PATH_MAX_LEN] = "state/.f0_eeprom.bin";
        mandala_eeprom_fd = syscall::open(path, config::EEPROM_FLAGS, config::EEPROM_MODE);
    }

} // namespace genome

// ----------------------------------------------------
// [TENSOR] Axiom Tension / Pratitya (Từ zen_pratitya_karma.hpp)
// ----------------------------------------------------
namespace shunyata::pheromone {
    void emit_depletion(Byte axiom_id, Byte current_weight);
    void emit_tension_rebound();
}

namespace tension {

    inline Axis axis_clamp(int v) {
        v = citta_select(v <= config::math::EMOTION_MAX, v, config::math::EMOTION_MAX);
        v = citta_select(v >= config::math::EMOTION_MIN, v, config::math::EMOTION_MIN);
        return static_cast<Axis>(v);
    }

    inline void tick_generic(Byte axis_index, int delta) {
        int valid = (axis_index < config::math::AXIS_COUNT);
        int safe_idx = axis_index * valid;
        Axis& ax = genome::current_dna.tensor_axes[safe_idx];
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * valid) + (ax * (!valid)));
    }

    inline void tick_axis_0(Weight emotional_weight) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_0];
        const Byte gen_grav = genome::dna_read_generation();
        const int a20_nudge = (gen_grav > config::math::AXIS_THRESHOLD_HI);
        int next = static_cast<int>(ax) + static_cast<int>(emotional_weight) / config::math::MATRIX_ACTS / config::math::MATRIX_ACTS + a20_nudge;
        ax = axis_clamp(next);

        int ax_cut_cond = (ax > static_cast<Axis>(config::math::TENSION_VOW_120)) & (emotional_weight < static_cast<Weight>(-config::math::TRAUMA_DELTA));
        int cut_ax_value = static_cast<int>(config::math::TRAUMA_DELTA - config::math::PLUTCHIK_DIMENSIONS);
        ax = static_cast<Axis>((cut_ax_value * ax_cut_cond) + (ax * (!ax_cut_cond)));
        
        Axis& ax5 = genome::current_dna.tensor_axes[config::math::AXIS_ID_5];
        int nxt_ax5 = axis_clamp(static_cast<int>(ax5) - config::math::TRAUMA_DELTA);
        ax5 = static_cast<Axis>((nxt_ax5 * ax_cut_cond) + (ax5 * (!ax_cut_cond)));

        int void_cond = (ax < static_cast<Axis>(-config::math::TENSION_VOW_120)) & 
                        (genome::current_dna.shunyata_void[config::math::VOID_OFFSET_TENSION] < static_cast<Byte>(config::math::SHUNYATA_VOID_200));
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_TENSION] += config::math::SHUNYATA_VOID_INC * void_cond;
        int clamp_ax_value = static_cast<int>(-config::math::TENSION_VOW_120);
        ax = static_cast<Axis>((clamp_ax_value * void_cond) + (ax * (!void_cond)));
    }

    inline void tick_axis_1(bool frame_valid, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_1];
        int delta = (frame_valid * 1) + ((!frame_valid) * -1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_2(bool handler_exists, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_2];
        int delta = (handler_exists * 1) + ((!handler_exists) * -1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_3(bool pheromone_emitted, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_3];
        int delta = (pheromone_emitted * -1) + ((!pheromone_emitted) * 1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_4(bool frame_aligned, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_4];
        int delta = (frame_aligned * -1) + ((!frame_aligned) * 1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_5(int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_5];
        const Byte gen_gravity = genome::dna_read_generation();
        int pull = (gen_gravity > config::math::AXIS_THRESHOLD_HI);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + pull);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tensor_trauma() {
        Axis& ax0 = genome::current_dna.tensor_axes[config::math::AXIS_ID_0];
        Axis& ax5 = genome::current_dna.tensor_axes[config::math::AXIS_ID_5];
        ax0 = axis_clamp(static_cast<int>(ax0) - config::math::TRAUMA_DELTA);
        ax5 = axis_clamp(static_cast<int>(ax5) - config::math::TRAUMA_DELTA);
    }

    inline void tick_axis_6(bool handler_exists, bool is_suffocating, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_6];
        int delta = (handler_exists * 1 + (!handler_exists) * -1) + (is_suffocating * -1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_7(bool frame_valid, bool is_suffocating, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_7];
        const bool loop_complete = frame_valid && !is_suffocating;
        int delta = (loop_complete * 1) + ((!loop_complete) * -1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_8(bool is_suffocating, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_8];
        int delta = (is_suffocating * -1) + ((!is_suffocating) * 1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void tick_axis_9(bool is_context_clean, int mask = 1) {
        Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_9];
        int delta = (is_context_clean * 1) + ((!is_context_clean) * -1);
        int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
        ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
    }

    inline void sunyata_breathe() {
        Axis& sunyata = genome::current_dna.tensor_axes[config::math::AXIS_ID_9];

        unsigned short sigma_d = 0;
        for (Byte i = 0; i < config::math::DRAWER_COUNT; ++i) {
            Axis& d = genome::current_dna.indriya_drawers[i];
            sigma_d += citta_select(d > 0, d, -d);
        }

        short sigma_t = 0;
        for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
            const Axis val = genome::current_dna.tensor_axes[i];
            sigma_t += citta_select(val > 0, val, -val);
        }

        sunyata = axis_clamp(static_cast<int>(sunyata) + citta_select(sigma_d > 0, -1, 1));
        const signed char manas_pressure = (signed char)citta_select(sigma_t > 0, -1, 1);
        sunyata = axis_clamp(static_cast<int>(sunyata) + manas_pressure);

        const signed char gravity_pull = static_cast<signed char>(
            static_cast<int>(sunyata) >> config::math::GRAVITY_SHIFT
        );
        for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
            Axis& ax = genome::current_dna.tensor_axes[i];
            int skip_mask = (i == config::math::AXIS_ID_9);
            int nxt_ax = axis_clamp(static_cast<int>(ax) + gravity_pull);
            ax = static_cast<Axis>((ax * skip_mask) + (nxt_ax * (!skip_mask)));
        }
    }

    inline void tension_tick(
        bool frame_valid,
        bool handler_exists,
        bool is_suffocating,
        bool is_context_clean)
    {
        int active_pillars = 0;
        for (unsigned i = 0; i < config::math::INVARIANT_PILLARS; ++i) {
            active_pillars += (genome::current_dna.invariant_pillars[i] > 0);
        }

        constexpr int dormant_count = config::math::AXIS_COUNT - config::math::INSTINCT_COUNT;
        int safe_inv_div = (config::math::INVARIANT_PILLARS * (config::math::INVARIANT_PILLARS > 0)) + (1 * (config::math::INVARIANT_PILLARS <= 0));
        const int woken = (active_pillars * dormant_count / safe_inv_div) * (config::math::INVARIANT_PILLARS > 0);

        const bool gate_awake     = (woken >= config::math::DORMANT_SLOT_GATE);
        const bool isolate_awake  = (woken >= config::math::DORMANT_SLOT_ISOLATE);
        const bool loop_awake     = (woken >= config::math::DORMANT_SLOT_LOOP);
        const bool determ_awake   = (woken >= config::math::DORMANT_SLOT_DETERM);
        const bool explicit_awake = (woken >= config::math::DORMANT_SLOT_EXPLICIT);
        const bool gravity_awake  = (woken >= config::math::DORMANT_SLOT_GRAVITY);
        const bool mapping_awake  = (woken >= config::math::DORMANT_SLOT_MAPPING);

        tick_axis_0(static_cast<Weight>(
            genome::current_dna.shunyata_void[config::math::VOID_OFFSET_EMO_WEIGHT]));
        tick_axis_8(is_suffocating);
        tick_axis_9(is_context_clean);

        tick_axis_4(frame_valid, gate_awake);
        tick_axis_3(handler_exists, isolate_awake);
        tick_axis_7(frame_valid, is_suffocating, loop_awake);
        tick_axis_1(frame_valid, determ_awake);
        tick_axis_2(handler_exists, explicit_awake);
        tick_axis_5(gravity_awake);
        tick_axis_6(handler_exists, is_suffocating, mapping_awake);

        sunyata_breathe();
    }

    inline Byte tension_imbalance() {
        unsigned total = 0;
        for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
            Axis t = genome::current_dna.tensor_axes[i];
            unsigned diff = (unsigned)citta_select(t > 0, t, -t);
            total += diff;
        }
        unsigned safe_clamped = (unsigned)citta_select_ull(total <= config::math::TENSION_MAX, total, config::math::TENSION_MAX);
        return static_cast<Byte>(safe_clamped);
    }

    inline void on_birth() {
        for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
            genome::current_dna.tensor_axes[i] = static_cast<Axis>(0);
        }
    }

    inline void on_frame_admitted() {
        Axis& srotra = genome::current_dna.indriya_drawers[config::math::SROTRA_DRAWER_ID];
        srotra = axis_clamp(static_cast<int>(srotra) + config::math::TENSION_INC_MANAS);
    }

    inline void on_frame_rejected() {
        Axis& kaya = genome::current_dna.indriya_drawers[config::math::KAYA_DRAWER_ID];
        kaya = axis_clamp(static_cast<int>(kaya) - config::math::TENSION_INC_VEDANA);
    }

    inline void on_orphan_intent() {
        Axis& caksu = genome::current_dna.indriya_drawers[config::math::CAKSU_DRAWER_ID];
        caksu = axis_clamp(static_cast<int>(caksu) - config::math::TENSION_INC_VEDANA);
    }

    inline void on_buffer_overflow() {
        Axis& kaya = genome::current_dna.indriya_drawers[config::math::KAYA_DRAWER_ID];
        kaya = axis_clamp(static_cast<int>(kaya) - config::math::TENSION_INC_KAYA);
    }

    inline void on_context_update() {
        Axis& manas_emo = genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID];
        manas_emo = axis_clamp(static_cast<int>(manas_emo) + config::math::PUNISH_MANAS);
    }

    inline void on_emotional_storm_passed() {
        shunyata::pheromone::emit_tension_rebound();
        for (Byte i = 0; i < config::math::DRAWER_COUNT; ++i) {
            genome::current_dna.indriya_drawers[i] = 0;
        }
    }

    inline void on_pheromone_familiar() {
        Axis& ghrana = genome::current_dna.indriya_drawers[config::math::GHRANA_DRAWER_ID];
        ghrana = axis_clamp(static_cast<int>(ghrana) + config::math::TENSION_INC_DNA);
    }

    inline void on_pheromone_hostile() {
        Axis& ghrana = genome::current_dna.indriya_drawers[config::math::GHRANA_DRAWER_ID];
        ghrana = axis_clamp(static_cast<int>(ghrana) - config::math::TENSION_INC_DNA);
    }

    inline void on_topological_resonance() {
        Axis& jihva = genome::current_dna.indriya_drawers[config::math::JIHVA_DRAWER_ID];
        jihva = axis_clamp(static_cast<int>(jihva) + config::math::TENSION_INC_DNA);
    }

    inline void on_topological_trauma() {
        Axis& jihva = genome::current_dna.indriya_drawers[config::math::JIHVA_DRAWER_ID];
        jihva = axis_clamp(static_cast<int>(jihva) - config::math::TENSION_INC_DNA);
    }

    inline void on_vikalpa_friction(Byte raw_tension) {
        Axis& manas_drawer = genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID];
        manas_drawer = axis_clamp(static_cast<int>(manas_drawer) - static_cast<int>(raw_tension));
    }

} // namespace tension
} // namespace zen
