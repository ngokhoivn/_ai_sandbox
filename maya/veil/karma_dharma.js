// Ma trận Map Trạng Thái Cảm Xúc (Dữ liệu mù từ Não)
const NUANCE_STATE_MAP = {
    0: 'neutral',
    1: 'highAx0',
    2: 'lowAx0',
    3: 'caksuDom',
    4: 'srotraDom'
};

function buildFrame(domain, opcode, payloadByte = 0, categoryByte = 0, intensityByte = 0) {
    const frame = Buffer.alloc(32, 0); 
    frame[0] = domain;
    frame[1] = opcode;
    frame[2] = payloadByte;
    frame[3] = categoryByte;
    frame[4] = intensityByte;
    
    let checksum = 0;
    for (let i = 0; i < 31; i++) {
        checksum ^= frame[i];
    }
    frame[31] = checksum;
    
    return frame;
}

module.exports = function Janma_Karma_Dharma(CittaConfig) {
    const DOMAIN = CittaConfig.DOMAIN;
    const OPCODE = CittaConfig.OPCODE;
    const PHEROMONE_SIZE = CittaConfig.PHEROMONE_SIZE;
    const TOPOLOGY = CittaConfig.TOPOLOGY;

    return {
        DOMAIN, OPCODE, PHEROMONE_SIZE, TOPOLOGY, NUANCE_STATE_MAP, buildFrame
    };
};
