// karma_router.js
// Tuân thủ Đạo luật Kyosei G-F-R-h (Tầng 3: Router)
// Nhiệm vụ: Dựa vào DOMAIN và OPCODE, tra theo độ phức tạp O(1) để lấy Hàm Reducer tĩnh.
// CẤM: Rẽ nhánh if/else phân tích logic màng.

module.exports = function Janma_Karma_Marga(deps) {
    const { karmicLaw, fleshReactor } = deps;
    const { DOMAIN, OPCODE } = karmicLaw;
    const { healHeartbeat } = fleshReactor;

    const ROUTING_MATRIX = {
        [DOMAIN.NUCLEUS]: {
            [OPCODE.WARN_ORPHAN_HANDLER]: (state, dto, ctx) => healNucleusWarning(state, dto, ctx, 'WARN_ORPHAN_HANDLER'),
            [OPCODE.WARN_BUFFER_FULL]: (state, dto, ctx) => healNucleusWarning(state, dto, ctx, 'WARN_BUFFER_FULL'),
            [OPCODE.SYSTEM_ACK]: (state, dto, ctx) => healNucleusAck(state, dto, ctx)
        },
        [DOMAIN.PHEROMONE]: {
            [OPCODE.PHEROMONE_HEARTBEAT]: healHeartbeat,
            [OPCODE.PHEROMONE_WARNING]: (state, dto, ctx) => {
                const axisId = dto.raw[2];
                const weight = dto.raw[3];
                return { newState: state, shouldRender: false, customLog: `[TENSEGRITY] 🚨 CẢNH BÁO: Trục Lực Căng ${axisId} có nguy cơ suy kiệt! (Lực kéo: ${weight})` };
            },
            [OPCODE.PHEROMONE_REBOUND]: (state, dto, ctx) => {
                return { newState: state, shouldRender: false, customLog: `[TENSEGRITY] ⚡ Bão cảm xúc đi qua, Đại Căn tự điều chỉnh căng võng!` };
            }
        },
        [DOMAIN.PHYSIOLOGY]: {
            'DEFAULT': (state, dto, ctx) => healPhysiology(state, dto, ctx)
        },
        [DOMAIN.SENSE_PATTERN]: {
            'DEFAULT': (state, dto, ctx) => healSensePattern(state, dto, ctx)
        }
    };

    // --- CÁC REDUCER PHỤ LƯU TRỮ TẠM ---
    function healNucleusWarning(state, dto, ctx, reasonName) {
        return { newState: state, shouldRender: true, customLog: `[SYSTEM] F0 signal: ${reasonName} (0x${dto.opcode.toString(16)})` };
    }

    function healNucleusAck(state, dto, ctx) {
        if (global.pendingAckResolve) {
            global.pendingAckResolve();
            global.pendingAckResolve = null;
        }
        return { newState: state, shouldRender: true, customLog: `[SYSTEM] F0 signal: SYSTEM_ACK` };
    }

    function healPhysiology(state, dto, ctx) {
        // Sẽ dịch chuyển logic translateEmotion từ màng cũ sang heal
        return { newState: state, shouldRender: true, isLegacyPhysiology: true };
    }

    function healSensePattern(state, dto, ctx) {
        return { newState: state, shouldRender: true, isLegacySense: true };
    }

    function healDefault(state, dto, ctx) {
        const domainStr = String(dto.domain);
        const stateStr = String(dto.opcode);
        // Nếu Echo từ firewall (VD: SENSES 129), dto.opcode có thể là category (0) hoặc raw payload.
        // Vì cấm semantic JSON, mọi Echo chưa xác định đều gán tên gốc tĩnh mờ:
        const alias = 'ECHO_PULSE';
        state.baseName = alias;
        return { newState: state, shouldRender: true, isLegacyDefault: true };
    }

    function dispatch(state, dto, globalContext) {
        const domainRouter = ROUTING_MATRIX[dto.domain];
        let reducer = domainRouter ? (domainRouter[dto.opcode] || domainRouter['DEFAULT']) : null;
        
        if (!reducer) {
            reducer = healDefault;
        }

        return reducer(state, dto, globalContext);
    }

    return { dispatch };
};
