// flesh_reactor.js
// Tuân thủ Đạo luật Kyosei G-F-R-h (Tầng 4: Heal / Reducers)
// Nhiệm vụ: Hấp thụ DTO, tính toán Delta Lực Căng/Im lặng, Cập nhật FRACTAL_GRAPH và Experience. Trả về Phán Xét (có thay đổi Lớn không).

module.exports = function Janma_Mamsa_Pratikriya(deps) {
    const { physiology, experience } = deps;
    // semanticDictionary and karmicLaw are injected in deps, but currently unused in this basic heuristic.
    
    /**
     * Hàm Reducer cho Nhịp Tim (Heartbeat). 
     * Chịu trách nhiệm tiêu hóa Tensegrity và kiểm duyệt Cảm Xúc (Gate Động Kinh).
     * @param {Object} state - Trạng thái Node (Từ FRACTAL_GRAPH)
     * @param {Object} dto - DTO (Axes, Drawers, Nuance, Coords)
     * @param {Object} globalContext - latestECG, lastSpokenECG
     * @returns { {newState, shouldRender} }
     */
    function healHeartbeat(state, dto, globalContext) {
        const axes = dto.dna.axes;
        const drawers = dto.dna.drawers;
        const nuanceState = dto.dna.nuanceState;

        const totalTension = physiology.computeTotalTension(axes);
        const prevTension = globalContext.latestECG ? globalContext.latestECG.totalTension : null;

        globalContext.latestECG = { axes, drawers, totalTension, nuanceState, timestamp: Date.now() };

        const omega = axes[8];
        const experienceBase = physiology.computeExperienceBase(experience.getExperienceSnapshot().totalDelta);
        const silenceThreshold = physiology.computeSilenceThreshold(omega, experienceBase);
        
        let shouldRender = false;
        let baseName = state.baseName || 'WAIT';
        let nuance = '';

        // Kiểm duyệt Rung động Tánh Không
        const delta = prevTension !== null ? Math.abs(totalTension - prevTension) : Infinity;
        if (delta > silenceThreshold || prevTension === null) {
            state.totalTension = totalTension;
            shouldRender = true; // Rung động đủ lớn -> Đập màn hình
        }

        // Kiểm duyệt Ngôn từ (Gate chống Động Kinh Kỹ Thuật Số)
        if (globalContext.lastSpokenECG !== null) {
            const deltaSpeak = physiology.computeDeltaTension(totalTension, globalContext.lastSpokenECG.totalTension);
            if (deltaSpeak > silenceThreshold) {
                // Mở Miệng Tâm linh
                let dominantAxis = 0;
                let maxVal = -1;
                for (let i = 0; i < dto.dna.axes.length; i++) {
                    const val = Math.abs(dto.dna.axes[i]);
                    if (val > maxVal) {
                        maxVal = val;
                        dominantAxis = i;
                    }
                }
                baseName = `TENSEGRITY_A${dominantAxis}`; 
                
                experience.accumulateExperience(deltaSpeak, baseName);
                globalContext.lastSpokenECG = { ...globalContext.latestECG };
                state.baseName = baseName;
            }
        } else {
            // Lần đầu mở miệng
            globalContext.lastSpokenECG = { ...globalContext.latestECG };
        }

        return { newState: state, shouldRender };
    }

    return { healHeartbeat };
};
