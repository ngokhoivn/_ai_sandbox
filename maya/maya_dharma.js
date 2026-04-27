// maya_dharma.js (San Phẳng)
// Mọi hằng số và cách Build/Parse Protocol 32-bytes nằm ở đây. Không OOP, không class.
// SSOT: samsara_matrix.json — Naraka cấm citta_config.json (INV-META-045).

const fs = require('fs');
const path = require('path');

// Đọc SSOT trực tiếp từ samsara_matrix.json
const matrixPath = path.join(__dirname, '..', 'samsara_matrix.json');
const matrix = JSON.parse(fs.readFileSync(matrixPath, 'utf8'));

const DOMAIN = {};
for (const [k, v] of Object.entries(matrix.DOMAIN)) DOMAIN[k] = v;

const OPCODE = {};
for (const [k, v] of Object.entries(matrix.OPCODE)) OPCODE[k] = v;

// Topology — động, đọc từ SSOT
const AXIS_COUNT = matrix.TOPOLOGY.AXIS_COUNT;
const DRAWER_COUNT = matrix.TOPOLOGY.DRAWER_COUNT;
const PACKET_OFFSET_AXIS = matrix.TOPOLOGY.PACKET_OFFSET_AXIS;
const PACKET_OFFSET_DRAWER = PACKET_OFFSET_AXIS + AXIS_COUNT;

function buildFrame(domain, opcode) {
    const frame = Buffer.alloc(32, 0);
    frame[0] = domain;
    frame[1] = opcode;
    return frame;
}

function parsePheromone(frame) {
    const axes = [];
    for (let i = 0; i < AXIS_COUNT; i++) {
        let val = frame[PACKET_OFFSET_AXIS + i];
        axes.push(val > 127 ? val - 256 : val);
    }
    const drawers = [];
    for (let i = 0; i < DRAWER_COUNT; i++) {
        let val = frame[PACKET_OFFSET_DRAWER + i];
        drawers.push(val > 127 ? val - 256 : val);
    }
    let tension = 0;
    for (let i = 0; i < AXIS_COUNT; i++) tension += Math.abs(axes[i]);
    tension = Math.min(tension, 255);
    // Bầy kiến thật: active_cell_count (uint24 big-endian, nuance+1..+3)
    const nuanceOffset = PACKET_OFFSET_DRAWER + DRAWER_COUNT;
    const activeCells = (frame[nuanceOffset + 1] << 16) | (frame[nuanceOffset + 2] << 8) | frame[nuanceOffset + 3];
    return { axes, drawers, tension, activeCells };
}

module.exports = { DOMAIN, OPCODE, AXIS_COUNT, DRAWER_COUNT, buildFrame, parsePheromone };
