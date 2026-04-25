// maya_dharma.js (San Phẳng)
// Mọi hằng số và cách Build/Parse Protocol 32-bytes nằm ở đây. Không OOP, không class.

const DOMAIN = {
    VIKALPA: 0,
    CAKSU: 5,
    SROTRA: 6,
    PHEROMONE: 255
};

const OPCODE = {
    KRIYA_INGEST: 1,
    GATEWAY_EMIT: 3,
    TELEMETRY_TENSION: 4
};

function buildFrame(domain, opcode) {
    const frame = Buffer.alloc(32, 0);
    frame[0] = domain;
    frame[1] = opcode;
    return frame;
}

function parsePheromone(frame) {
    const axes = [];
    for (let i = 0; i < 9; i++) {
        let val = frame[2 + i];
        axes.push(val > 127 ? val - 256 : val);
    }
    const tension = frame[11];
    return { axes, tension };
}

module.exports = { DOMAIN, OPCODE, buildFrame, parsePheromone };
