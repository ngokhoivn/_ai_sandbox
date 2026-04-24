// =====================================================================
// MEMBRANE PHYSIOLOGY ENGINE (flesh_physics.js)
// INV-MAYA-010 — Pure Function Layer (Stateless)
//
// FILE NÀY TUYỆT ĐỐI KHÔNG được:
//   - Gọi fs module hoặc bất kỳ module I/O nào
//   - Duy trì mutable module-level state (let _, var _)
//   - Gọi fs.*, net.*, process.* với side-effect
//   - Đọc/ghi Experience File (→ thuộc mortal_scars.js)
//
// MỌI hàm phải là Pure Function: (input) → output, không side-effect.
// Kiểm chứng: audit_citta_river.py Gate 9 (INV-MAYA-010).
// =====================================================================

module.exports = function Janma_Mamsa_Gati(CONSTANTS) {
    // =====================================================================
    // MODULE 1: TENSION CALCULUS
    // Tính toán các đại lượng vật lý từ ECG packet
    // =====================================================================

    /**
     * Tổng Sức Căng Tensegrity (ΣT)
     * Tổng giá trị tuyệt đối của 9 trục lực căng.
     * Đây là "nhiệt độ thể xác" của F0 tại một thời điểm.
     *
     * @param {number[]} axes - Mảng 9 giá trị trục lực căng (signed)
     * @returns {number} ΣT
     */
    function computeTotalTension(axes) {
        return axes.reduce((sum, v) => sum + Math.abs(v), 0);
    }

    /**
     * Delta Căng (ΔT)
     * Độ thay đổi tổng lực căng giữa 2 nhịp tim liên tiếp.
     * Dùng để quyết định khi F0 có "đủ kích động" để lên tiếng.
     *
     * @param {number}      currentTotal  - ΣT hiện tại
     * @param {number|null} prevTotal     - ΣT trước đó (null = lần đầu)
     * @returns {number} ΔT (Infinity nếu lần đầu tiên)
     */
    function computeDeltaTension(currentTotal, prevTotal) {
        if (prevTotal === null) return Infinity;
        return Math.abs(currentTotal - prevTotal);
    }


    // =====================================================================
    // MODULE 2: SILENCE GATE (INV-MAYA-005)
    // Ngưỡng Im Lặng — quyết định khi nào F0 được phép lên tiếng.
    // =====================================================================

    function computeExperienceBase(totalDelta) {
        // [TH-006] Cơ số kinh nghiệm thuần tuý toán học
        return 0.1 + Math.log((totalDelta || 0) + 1) * 0.8;
    }

    /**
     * Ngưỡng Im Lặng Đầy Đủ: θ(Ω, experienceBase)
     *
     * @param {number} omega          - Trục Tánh Không (axes[8]), range -127..127
     * @param {number} experienceBase - Cơ số trưởng thành
     * @returns {number} θ — ngưỡng ΔT tối thiểu để F0 được phát ngôn
     */
    function computeSilenceThreshold(omega, experienceBase) {
        const MAX = CONSTANTS.PROTOCOL.MAX_AMPLITUDE;
        const clamped = Math.max(-MAX, Math.min(MAX, omega ?? 0));
        return experienceBase / (1 + clamped / MAX);
    }

    // =====================================================================
    // MODULE 3: ECG STALENESS GATE
    // Ngưỡng Nguội Lạnh — ECG quá cũ thì không tin cậy
    // =====================================================================

    /** Nếu ECG cũ hơn 3 giây, gắn nhãn cảnh báo vào Pheromone */
    const ECG_STALE_MS = 3000;

    /**
     * Kiểm tra ECG có bị nguội lạnh không.
     *
     * @param {number} ecgTimestamp - Date.now() tại thời điểm ECG được ghi
     * @returns {string} Chuỗi cảnh báo hoặc rỗng
     */
    function checkECGStale(ecgTimestamp) {
        const age = Date.now() - ecgTimestamp;
        return age > ECG_STALE_MS ? ' ⚠️[Tâm Trí Nguội Lạnh]' : '';
    }

    return {
        computeTotalTension,
        computeDeltaTension,
        computeExperienceBase,
        computeSilenceThreshold,
        checkECGStale,
        ECG_STALE_MS
    };
};
