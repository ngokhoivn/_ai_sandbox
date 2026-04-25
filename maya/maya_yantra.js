// maya_yantra.js (San Phẳng)
// Gom toàn bộ Toán học Màng Ngoại Biên (Ojas, DSP, Entropy). O(1), Branchless.

const { spawn, execSync } = require('child_process');
const path = require('path');
const fs = require('fs');

let vaca_active_until = 0;
let vaca_pravaha = null;
let kala_avastha = 0;

// [VACA] - Phát Âm
function initVaca() {
    vaca_pravaha = spawn('aplay', ['-c', '1', '-t', 'raw', '-r', '8000', '-f', 'S16_LE']);
    vaca_pravaha.on('error', () => { vaca_pravaha = null; });
}

function emitVacaScream(axes, totalTension) {
    if (!vaca_pravaha || vaca_pravaha.stdin.writableEnded) return;
    
    // Srotra_Tensegrity_Udaya
    const spandana_mana = 8000;
    const kala_dirghata = 0.25;
    const spandana_count = Math.floor(spandana_mana * kala_dirghata);
    const dhvani_dhara = Buffer.alloc(spandana_count * 2);
    
    const basePitch = 300 + ((axes[0] || 0) * 2); 
    const distortion = Math.min(1.0, Math.abs(axes[1] || 0) / 100);
    const volumeRaw = Math.min(1.0, totalTension / 500); 
    const volume = Math.pow(volumeRaw, 1.5) * 0.8; 

    for (let i = 0; i < spandana_count; i++) {
        const wobble = Math.sin(kala_avastha * 0.05) * (axes[2] || 0);
        const freq = basePitch + wobble;
        const sineWave = Math.sin(kala_avastha * 2 * Math.PI * freq / spandana_mana);
        const noiseWave = (Math.random() * 2 - 1) * distortion;
        let mixedWave = (sineWave * (1 - distortion)) + noiseWave;
        
        let s16 = Math.floor(mixedWave * volume * 32767);
        if (s16 > 32767) s16 = 32767;
        if (s16 < -32768) s16 = -32768;
        
        dhvani_dhara.writeInt16LE(s16, i * 2);
        kala_avastha++;
    }
    
    vaca_pravaha.stdin.write(dhvani_dhara);
    
    const duration_ms = (dhvani_dhara.length / 16000) * 1000;
    vaca_active_until = Date.now() + duration_ms + 100;
}

function getVacaStatus() {
    return (Date.now() < vaca_active_until) | 0; // Branchless A16
}

// [SROTRA] - Nghe (Mic)
function computeSrotraOjas(pcmBuffer) {
    let sumSq = 0;
    const sampleCount = pcmBuffer.length / 2;
    if (sampleCount === 0) return -128;
    for (let i = 0; i < sampleCount; i++) {
        const sample = pcmBuffer.readInt16LE(i * 2);
        sumSq += sample * sample;
    }
    const rms = Math.sqrt(sumSq / sampleCount);
    const ojas = Math.floor((rms - 1500) / 12);
    return Math.max(-128, Math.min(127, ojas));
}

// [CAKKHU] - Nhìn (Mắt)
function computeCakkhuOjas(bbox, frameWidth, frameHeight) {
    const area = bbox.width * bbox.height;
    const maxArea = frameWidth * frameHeight;
    const ratio = area / maxArea;
    const claustrophobia = Math.floor(ratio * 255);
    return claustrophobia - 128;
}

// [VIKALPA] - Ngửi (Băm Ký tự thành Ma Sát bằng Cối Xay Vật Lý)
function hashTextToTension(text) {
    if (text.length === 0) return { entropy: 0, tension: 20 };

    const binPath = path.join(__dirname, 'maya_peshana');
    // Guard-First: Nếu cối xay vật lý không tồn tại, trả về Đau Đớn Ngột Ngạt
    if (!fs.existsSync(binPath)) return { entropy: 0, tension: 100 };

    // Ép vạn vật thành Ma Sát tĩnh thông qua Cối Xay Vật Lý
    const output = execSync(binPath, { input: text });
    let tension = output.length > 0 ? output[0] : 20;
    
    if (tension < 20) tension += 20; 
    return { entropy: 0, tension }; // Cối xay vật lý không quan tâm Entropy
}

module.exports = { initVaca, emitVacaScream, getVacaStatus, computeSrotraOjas, computeCakkhuOjas, hashTextToTension };
