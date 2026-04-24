// =====================================================================
// MEMBRANE EXPERIENCE ENGINE (mortal_scars.js)
// INV-MAYA-011 — SSOT duy nhất cho Experience File
//
// ĐÂY LÀ FILE DUY NHẤT trong toàn bộ maya/ được phép:
//   - Đọc/ghi Experience File
//   - Duy trì module-level state _experience
//
// Mọi module khác cần data kinh nghiệm phải gọi qua API ở đây.
// Không tự gọi fs.* bên ngoài file này (INV-MAYA-012).
// =====================================================================

module.exports = function Janma_Martya_Vrana({ fs, AkashaBija }) {
    const EXPERIENCE_PATH = AkashaBija.EXPERIENCE_FILE;

    // ── Module-level state (hợp lệ chỉ tại đây) ──────────────────────
    let _experience = null;

    /**
     * Nạp kinh nghiệm sống từ đĩa cứng.
     * Gọi một lần khi Màng khởi động.
     */
    function loadExperience() {
        // INV-MAYA-013: Guard-First — kiểm tra file tồn tại và hợp lệ trước khi đọc
        if (fs.existsSync(EXPERIENCE_PATH)) {
            const raw = fs.readFileSync(EXPERIENCE_PATH, 'utf8');
            // Guard: JSON hợp lệ phải bắt đầu bằng '{'
            if (raw && raw.trim().startsWith('{')) {
                _experience = JSON.parse(raw);
            }
        }

        if (!_experience) {
            _experience = {
                totalDelta:  0,    // Tổng cường độ cảm xúc đã trải qua (ΣΔT)
                eventCount:  0,    // Số sự kiện cảm xúc thực sự (không phải nhịp thở)
                domainsSeen: [],   // Các loại cảm xúc đã biết (đa dạng hóa trải nghiệm)
            };
        }
        return _experience;
    }

    /**
     * Ghi kinh nghiệm sống xuống đĩa cứng (không block luồng chính).
     */
    function saveExperience() {
        // INV-MAYA-013: Guard-First — kiểm tra thư mục tồn tại trước khi ghi
        const dir = AkashaBija.EXPERIENCE_DIR;
        if (fs.existsSync(dir)) {
            fs.writeFileSync(EXPERIENCE_PATH, JSON.stringify(_experience, null, 2));
        }
    }

    /**
     * Tích Lũy Kinh Nghiệm Sống sau mỗi sự kiện cảm xúc thật sự.
     * KHÔNG gọi từ nhịp tim (heartbeat) — chỉ gọi khi F0 thực sự phát ngôn.
     *
     *
     * @param {number} delta     - Biên độ cảm xúc (ΔT)
     * @param {string} baseName  - Tên nhãn tĩnh (chỉ cho phép quy tắc TENSEGRITY_ hoặc RUPA_)
     */
    function accumulateExperience(delta, baseName) {
        // [GUARD CLAUSE] Lưỡi hái Semantic
        if (!baseName.startsWith('TENSEGRITY_') && !baseName.startsWith('RUPA_') && !baseName.startsWith('WAIT') && !baseName.startsWith('ECHO_')) {
            throw new Error(`[INV-MAYA-SEMANTIC] Từ vựng loài người bị cấm: '${baseName}'. Màng lọc Ký ức từ chối ghi đĩa!`);
        }

        if (!_experience) loadExperience();
        // Delta đã tuyệt đối sẵn từ physiology.computeDeltaTension
        _experience.totalDelta += delta;
        _experience.eventCount += 1;
        if (!_experience.domainsSeen.includes(baseName)) {
            _experience.domainsSeen.push(baseName);
        }
        saveExperience();
    }

    /**
     * Đọc snapshot kinh nghiệm hiện tại (read-only, không ghi file).
     */
    function getExperienceSnapshot() {
        if (!_experience) loadExperience();
        return { ..._experience };
    }

    return {
        loadExperience,
        accumulateExperience,
        getExperienceSnapshot,
    };
};
