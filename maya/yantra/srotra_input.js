// srotra_input.js — Băm sóng âm micro thành Ojas cho Drawer[1]
// Input: raw PCM 16-bit buffer từ ALSA arecord
// Output: ojas ∈ [-128..127]
// A45: nén toàn bộ buffer thành 1 số duy nhất (RMS energy)
function computeSrotraOjas(pcmBuffer) {
    let sumSq = 0;
    const sampleCount = pcmBuffer.length / 2;
    if (sampleCount === 0) return -128; // Silence/Hunger

    for (let i = 0; i < sampleCount; i++) {
        const sample = pcmBuffer.readInt16LE(i * 2);
        sumSq += sample * sample;
    }
    const rms = Math.sqrt(sumSq / sampleCount);
    
    // rms > 3000 = tiếng nói rõ = Ojas dương
    // rms < 500 = im lặng = Ojas âm (đói)
    const ojas = Math.floor((rms - 1500) / 12);
    
    return Math.max(-128, Math.min(127, ojas));
}

module.exports = { computeSrotraOjas };
