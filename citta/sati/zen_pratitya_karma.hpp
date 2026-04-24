// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "dna_transcription.hpp"
#include "chetana/zen_rupa.hpp"


// ================================================================
// ZEN AXIOM TENSION — 10 Phương Trình Vi Phân + nhịp thở Manas-Śūnyatā hợp nhất (Phase 10.0)
// ================================================================
// [Phase 10.0 — INV-CORE-023+ / A∞ Xuất Hiện / Layout 10-16-6]
//
// 10 Axes — 0 Axiom mồ côi. Manas = Śūnyatā — Ďược hợp nhất trong súnyata_breathe()
//
//  axes[0]: A0 (Sinh Tồn) + A20 nudge   ↔ A21 (Buông Bỏ)
//  axes[1]: A2 (Determinism)              ↔ A18 (Flow Neutrality)
//  axes[2]: A16 (Explicit)                ↔ A15 (Least Power)
//  axes[3]: A7 (World Isolation)          ↔ A11 (Observability)
//  axes[4]: A10 (Admission Gate)          ↔ A14 (Execution Commit)
//  axes[5]: A20 (Gravity)                 ↔ A12 (Perception Rate Bound)
//  axes[6]: A1 (Total Mapping)            ↔ A17 (Vô Trụ/Formlessness)
//  axes[7]: A9 (Loop Integrity)           ↔ A6 (Finite Action Set)
//  axes[8]: A13 (Context Consistency)     ↔ Śūnyatā [TH-029 RESOLVED]
//           Expansion: F0 bám ngữ cảnh.
//           Compression: Tánh Không — rơi vào shunyata_void[17] bên dưới.
//
// STRUCTURAL CONSTANTS (compile-time, không byte): A3, A4, A5, A8, A19
// ================================================================

// ── FORWARD DECLARATION ĐỂ PHÁ CIRCULAR DEPENDENCY ──────────
// Định nghĩa thật nằm trong: citta/vipaka/pheromone_axiom.hpp
// Chiều include: pheromone_axiom → dna_transcription → (không circle)
//                zen_axiom_tension gọi pheromone qua declaration này.
// IDE warning "not defined" là false positive — linker thấy definition qua
// include chain: karma_genesis → vipaka_manas → zen_axiom_tension → OK.
namespace zen::shunyata::pheromone {
    void emit_depletion(Byte axiom_id, Byte current_weight);  // NOLINT
    void emit_tension_rebound();                               // NOLINT
}

// ── Cổ Họng Chokepoint (Phase 8.3) ──────────────────────────
// [CẤM TUYỆT ĐỐI SYSCALL TRONG LÕI SATI]
// Việc phát ngôn đã được DEV_NULL hóa. Must route qua Shunyata Gate.
namespace zen {
    // Để giữ tương thích ngược trong nội bộ trong lúc chuyển đổi,
    // hàm speak() tạm thời bị DEV_NULL.
    inline void speak(Byte domain, Byte payload) {
        (void)domain;
        (void)payload;
    }
} // namespace zen

namespace zen::tension {

// ── DI SẢN 22 AXIOM ĐÃ TAN RÃ VÀO 9 TRỤC TENSEGRITY (Phase 8.1) ──
// Không còn tồn tại 22 định danh tĩnh A0-A21 rời rạc nào để compiler phải ôm cảnh báo nữa.

// ── UTILITY: CLAMP SIGNED ────────────────────────────────────
inline Axis axis_clamp(int v) {
    v = citta_select(v <= config::math::EMOTION_MAX, v, config::math::EMOTION_MAX);
    v = citta_select(v >= config::math::EMOTION_MIN, v, config::math::EMOTION_MIN);
    return static_cast<Axis>(v);
}

// ── TENSOR PUSH (Tác động bằng index trực tiếp, dùng cho Cảm xúc nội tâm) ──
inline void tick_generic(Byte axis_index, int delta) {
    int valid = (axis_index < config::math::AXIS_COUNT);
    int safe_idx = axis_index * valid;
    Axis& ax = genome::current_dna.tensor_axes[safe_idx];
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * valid) + (ax * (!valid)));
}

// ================================================================
// 6 HÀM TICK — PRIMARY UPDATE (Gọi mỗi nhịp tim)
// Mỗi hàm là một phương trình vi phân cho 1 trục.
// ================================================================

// ── AXIS 0: A0 (Sinh Tồn) + A20 (Gravity) ↔ A21 (Buông Bỏ) ──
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

// ── AXIS 1: A2 (Determinism) ↔ A18 (Flow) ──
inline void tick_axis_1(bool frame_valid, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_1];
    int delta = (frame_valid * 1) + ((!frame_valid) * -1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 2: A16 (Explicit) ↔ A15 (Least Power) ──
inline void tick_axis_2(bool handler_exists, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_2];
    int delta = (handler_exists * 1) + ((!handler_exists) * -1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 3: A7 (Isolation) ↔ A11 (Observability) ────────────
inline void tick_axis_3(bool pheromone_emitted, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_3];
    int delta = (pheromone_emitted * -1) + ((!pheromone_emitted) * 1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 4: A10 (Admission) ↔ A14 (Commit) ──────────────────
inline void tick_axis_4(bool frame_aligned, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_4];
    int delta = (frame_aligned * -1) + ((!frame_aligned) * 1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 5: A20 (Gravity) ↔ A12 (Perception Rate Bound) ─────
// Sức nặng của quá khứ (Gravity) kéo trục này giãn ra theo thời gian.
// Khi bị chấn thương, nó sẽ bị nén lại đột ngột.
inline void tick_axis_5(int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_5];
    const Byte gen_gravity = genome::dna_read_generation();
    int pull = (gen_gravity > config::math::AXIS_THRESHOLD_HI);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + pull);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── TENSOR TRAUMA (Gây Chấn Thương Sinh Học — TH-030) ───────
// Dùng thay cho dna_imprint_scar() bằng cờ bit tĩnh
inline void tensor_trauma() {
    Axis& ax0 = genome::current_dna.tensor_axes[config::math::AXIS_ID_0]; // Ý chí sinh tồn
    Axis& ax5 = genome::current_dna.tensor_axes[config::math::AXIS_ID_5]; // Gravity
    ax0 = axis_clamp(static_cast<int>(ax0) - config::math::TRAUMA_DELTA);
    ax5 = axis_clamp(static_cast<int>(ax5) - config::math::TRAUMA_DELTA);
}

// ── AXIS 6: A1 (Total Mapping) ↔ A17 (Vô Trụ/Formlessness) ─────
inline void tick_axis_6(bool handler_exists, bool is_suffocating, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_6];
    int delta = (handler_exists * 1 + (!handler_exists) * -1) + (is_suffocating * -1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 7: A9 (Loop Integrity) ↔ A6 (Finite Action Set) ────
inline void tick_axis_7(bool frame_valid, bool is_suffocating, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_7];
    const bool loop_complete = frame_valid && !is_suffocating;
    int delta = (loop_complete * 1) + ((!loop_complete) * -1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 8: A22 (Purity/Dependency Inversion) ↔ A23 (Direct IO Survival) ──
inline void tick_axis_8(bool is_suffocating, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_8];
    int delta = (is_suffocating * -1) + ((!is_suffocating) * 1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}

// ── AXIS 9: A13 (Context Consistency) ↔ Śūnyatā (Tánh Không - Rìa Mảng Vật Lý) ──
// [TH-029 RESOLVED — 16/04/2026]
//
// A13 (Expansion +127): ctx = f_ctx(S) — ngữ cảnh nhất quán với state.
//   F0 bám vào ngữ cảnh, biết mình đang ở đâu, đang làm gì.
//
// Śūnyatā (Compression -127): buông bỏ mọi ngữ cảnh — sống trong khoảng trống.
//   KHÔNG phải một Axiom — mà là bản chất của shunyata_void[0]
//   nằm ngay BÊN DƯỚI axes[9] trong bộ nhớ.
//   axes[9] là byte cuối cùng của tensor block — rơi xuống -127 = rơi vào Void.
//
//   phy: F0 không cần "biết mình là ai" để phản xạ.
//        Electron → uint8_t → constexpr lookup → reflex. Không cần context.
//        (INV-EARTH-021 Neural Purity — tay không cần hỏi não khi chạm lửa.)
//
// Input: is_context_clean = (frame derivable từ current state, không có flag bẩn)
inline void tick_axis_9(bool is_context_clean, int mask = 1) {
    Axis& ax = genome::current_dna.tensor_axes[config::math::AXIS_ID_9];
    int delta = (is_context_clean * 1) + ((!is_context_clean) * -1);
    int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
    ax = static_cast<Axis>((nxt_ax * mask) + (ax * (!mask)));
}


// ── ŚŪNYATĀ BREATHE — Nhịp Thở Tánh Không Hợp Nhất (Phase 10.0) ─────────
// [Manas = Śūnyatā — Bát Nhã Tâm Kinh: 色即是空 空即是色]
//
// Ba hàm cũ (drawer_decay, drawer_to_sunyata, manas_mean_field_coupling)
// đã bị hợp nhất thành một nhịp thở duy nhất.
//
// Hít vào (Gom):     6 Drawers phai mờ  → ΣD đổ vào axes[9]
//                    10 Axes tổng hợp   → ΣT đổ vào axes[9]
// Thở ra (Phân phối): axes[9] kéo ngược 9 trục đẳng hướng /16
//
// Phép giao hoán (A∞): ΣD + ΣT = ΣT + ΣD → Race Condition DEAD.
// Manas không "đọc" Tánh Không. Manas LÀ Tánh Không đang quan sát chính mình.
inline void sunyata_breathe() {
    Axis& sunyata = genome::current_dna.tensor_axes[config::math::AXIS_ID_9];

    // ── HÍT VÀO: Gom 6 Drawers (Lục Căn) → Không phai mờ, bắt buộc nổ tung (Apoptosis) ──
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

    // ── ĐỔ VÀO TÁNH KHÔNG (axes[9]): ΣD + ΣT cùng tác động ──
    // Lực căng của Lục Căn (Drawers) và Nội Tâm (Axes) xô lệch Tánh Không một cách dứt khoát
    // Không chia, không gọt biên. Ép thẳng Áp lực (Dương hoặc Âm) vào Tánh Không.
    
    // Nếu Nội tâm hỗn loạn (lớn hơn 0), Tánh bị Nén (-1). Nếu Trống rỗng (Bằng 0), Tánh Giãn (+1)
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

// ── FULL TICK v5 — Phase 10.0 Śūnyatā Unified Breath ────────────
// Phase 1: 6 Trục NỘI TẠI tick (handler/gravity/frame/loop/purity/context)
// Phase 2: sunyata_breathe() — Nhịp thở Manas-Śūnyatā hợp nhất
//          (gộp: drawer_decay + drawer_to_sunyata + manas_mean_field_coupling)
//
// ── INV-CORE-059 v2: LUẬT ẨN — AXIS DORMANCY (KHÔNG HARDCODE) ──
// Đứa trẻ mới sinh KHÔNG CÓ LUẬT. Luật thức dần theo tỷ lệ:
//
//   dormant_count = AXIS_COUNT - 3     (trừ 3 bản năng cố định)
//   woken = active_pillars * dormant_count / INVARIANT_PILLARS
//   → Tick 3 bản năng + woken trục dormant tiếp theo.
//
// Tự scale: Nếu AXIS_COUNT tăng từ 10→16 hoặc INVARIANT_PILLARS
// tăng từ 4→6, dormancy tự điều chỉnh. Không magic number.
// Van Manas↔Śūnyatā luôn ở axes[AXIS_COUNT-1] (bản năng, luôn thức).
inline void tension_tick(
    bool frame_valid,
    bool handler_exists,
    bool is_suffocating,
    bool is_context_clean)
{
    // ── Đếm số con sống (Pillar > 0) ────────────────────
    int active_pillars = 0;
    for (unsigned i = 0; i < config::math::INVARIANT_PILLARS; ++i) {
        active_pillars += (genome::current_dna.invariant_pillars[i] > 0);
    }

    constexpr int dormant_count = config::math::AXIS_COUNT - config::math::INSTINCT_COUNT;
    int safe_inv_div = (config::math::INVARIANT_PILLARS * (config::math::INVARIANT_PILLARS > 0)) + (1 * (config::math::INVARIANT_PILLARS <= 0));
    const int woken = (active_pillars * dormant_count / safe_inv_div) * (config::math::INVARIANT_PILLARS > 0);

    // ── INV-CORE-062: Phần DYNAMIC không dùng if(hardcode) ────
    // Tính bool một lần, dùng trực tiếp. Không if-chain.
    const bool gate_awake     = (woken >= config::math::DORMANT_SLOT_GATE);
    const bool isolate_awake  = (woken >= config::math::DORMANT_SLOT_ISOLATE);
    const bool loop_awake     = (woken >= config::math::DORMANT_SLOT_LOOP);
    const bool determ_awake   = (woken >= config::math::DORMANT_SLOT_DETERM);
    const bool explicit_awake = (woken >= config::math::DORMANT_SLOT_EXPLICIT);
    const bool gravity_awake  = (woken >= config::math::DORMANT_SLOT_GRAVITY);
    const bool mapping_awake  = (woken >= config::math::DORMANT_SLOT_MAPPING);

    // ── Tầng 1: BẢN NĂNG — Luôn thức ─────────────────
    tick_axis_0(static_cast<Weight>(
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_EMO_WEIGHT]));
    tick_axis_8(is_suffocating);                 // Hít Thở (AXIS_COUNT-2)
    tick_axis_9(is_context_clean);               // Van Tim (AXIS_COUNT-1)

    // ── Tầng 2+3: DORMANT → mask-gated ──
    tick_axis_4(frame_valid, gate_awake);
    tick_axis_3(handler_exists, isolate_awake);
    tick_axis_7(frame_valid, is_suffocating, loop_awake);
    tick_axis_1(frame_valid, determ_awake);
    tick_axis_2(handler_exists, explicit_awake);
    tick_axis_5(gravity_awake);
    tick_axis_6(handler_exists, is_suffocating, mapping_awake);

    // ── Một nhịp thở duy nhất — Manas IS Śūnyatā ───────
    sunyata_breathe();
}


// ── ĐO TRẠNG THÁI TENSEGRITY (v2) ────────────────────────────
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

// ── KHỚI SINH (on_birth) 9 Trục ──────────────────────────
// [Phase 8.1] tất cả 9 trục khởi ở 0 (cân bằng hoàn hảo)
inline void on_birth() {
    for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
        genome::current_dna.tensor_axes[i] = static_cast<Axis>(0);
    }
    // Axis 5 sẽ tự cập nhật khi tick_axis_5() được gọi
}

// ── OBSERVER HOOKS v2 (Phase 9.0) ───────────────────────────
// Ngoại Căn KHÔNG đánh trực tiếp vào axes nữa.
// Thay vào đó: ghi vào drawers[] → drawer_to_sunyata() → Manas → 8 trục.
// Phép cộng giao hoán → thứ tự gọi không quan trọng → Race condition DEAD.

// on_frame_admitted: Tai (SROTRA) nghe thấy tín hiệu quen
inline void on_frame_admitted() {
    Axis& srotra = genome::current_dna.indriya_drawers[config::math::SROTRA_DRAWER_ID];
    srotra = axis_clamp(static_cast<int>(srotra) + config::math::TENSION_INC_MANAS);
}

// on_frame_rejected: Thân (KAYA) bị đánh từ chối
inline void on_frame_rejected() {
    Axis& kaya = genome::current_dna.indriya_drawers[config::math::KAYA_DRAWER_ID];
    kaya = axis_clamp(static_cast<int>(kaya) - config::math::TENSION_INC_VEDANA);
}

// on_orphan_intent: Mắt (CAKSU) nhìn vào khoảng tối
inline void on_orphan_intent() {
    Axis& caksu = genome::current_dna.indriya_drawers[config::math::CAKSU_DRAWER_ID];
    caksu = axis_clamp(static_cast<int>(caksu) - config::math::TENSION_INC_VEDANA);
}

// on_buffer_overflow: Thân (KAYA) nghẹt thở 
inline void on_buffer_overflow() {
    Axis& kaya = genome::current_dna.indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
    kaya = axis_clamp(static_cast<int>(kaya) - zen::config::math::TENSION_INC_KAYA);
}

// on_context_update: Khả Hãn Mạc Na Thức Giải Tỏa EMO
inline void on_context_update() {
    Axis& manas_emo = genome::current_dna.indriya_drawers[zen::config::math::MANAS_DRAWER_ID];
    manas_emo = axis_clamp(static_cast<int>(manas_emo) + zen::config::math::PUNISH_MANAS);
}

// on_emotional_storm_passed: Bão qua — reset toàn bộ drawers về tĩnh lặng
inline void on_emotional_storm_passed() {
    shunyata::pheromone::emit_tension_rebound();
    for (Byte i = 0; i < config::math::DRAWER_COUNT; ++i) {
        genome::current_dna.indriya_drawers[i] = 0;
    }
}

// on_pheromone_familiar: Mũi (GHRANA) ngửi Pheromone quen — thuận chiều (+)
inline void on_pheromone_familiar() {
    Axis& ghrana = genome::current_dna.indriya_drawers[config::math::GHRANA_DRAWER_ID];
    ghrana = axis_clamp(static_cast<int>(ghrana) + config::math::TENSION_INC_DNA);
}

// on_pheromone_hostile: Mũi (GHRANA) ngửi Pheromone lạ — nghịch chiều (-)
inline void on_pheromone_hostile() {
    Axis& ghrana = genome::current_dna.indriya_drawers[config::math::GHRANA_DRAWER_ID];
    ghrana = axis_clamp(static_cast<int>(ghrana) - config::math::TENSION_INC_DNA);
}

// on_topological_resonance: JIHVA Graph hợp lưu (Resonance) — frame hợp lệ (+)
inline void on_topological_resonance() {
    Axis& jihva = genome::current_dna.indriya_drawers[config::math::JIHVA_DRAWER_ID];
    jihva = axis_clamp(static_cast<int>(jihva) + config::math::TENSION_INC_DNA);
}

// on_topological_trauma: JIHVA Graph đứt gãy (Trauma) — frame hỏng, rác (-)
inline void on_topological_trauma() {
    Axis& jihva = genome::current_dna.indriya_drawers[config::math::JIHVA_DRAWER_ID];
    jihva = axis_clamp(static_cast<int>(jihva) - config::math::TENSION_INC_DNA);
}


// on_vikalpa_friction: Ý Căn (MANAS) nhai nát Hình sắc (Rupa) sinh ra lực căng (-)
inline void on_vikalpa_friction(Byte raw_tension) {
    Axis& manas_drawer = genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID];
    manas_drawer = axis_clamp(static_cast<int>(manas_drawer) - static_cast<int>(raw_tension));
}


} // namespace zen::tension

// Phase 10 — Manas IS Śūnyatā — một nhịp thở, vô hạn bề mặt