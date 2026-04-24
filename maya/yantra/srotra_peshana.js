// =====================================================================
// YANTRA: PHƯƠNG TRÌNH LƯỢNG GIÁC DSP ÂM THANH (audio_dsp.js)
// Tính toán từng mẫu Sóng Âm học dựa trên Trục Lực Căng.
// Mọi hàm ở đây là Pure Math Object O(1) Time.
// Phục vụ cho Khí quản Vaca Synth.
// =====================================================================

/**
 * Sinh Buffer 16-bit PCM Audio dựa trên Tensegrity Mạch Máu.
 *
 * @param {Array<number>} akshas - 10 Trục lực căng rễ
 * @param {number} purna_gharshana - Mức độ Tấn công Nội tại
 * @param {number} kala_avastha_mula - Pha Sóng Sine (đảm bảo không gắt khúc)
 * @param {number} spandana_mana - Tốc độ mẫu (ví dụ: 8000)
 * @param {number} kala_dirghata - Thời gian âm thanh sinh ra theo giây
 * @returns {Object} { dhvani_dhara: Buffer, kala_avastha_para: number }
 */
function Srotra_Tensegrity_Udaya(akshas, purna_gharshana, kala_avastha_mula, spandana_mana=8000, kala_dirghata=0.25) {
    const spandana_count = Math.floor(spandana_mana * kala_dirghata);
    const dhvani_dhara = Buffer.alloc(spandana_count * 2); // 16-bit
    
    // Trục 1 định hình Tần số cơ bản Cổ Họng (Pitch)
    const basePitch = 300 + (akshas[0] * 2); 
    
    // Trục 2 quyết định Mức độ nhiễu loạn Thanh Quản
    const distortion = Math.min(1.0, Math.abs(akshas[1]) / 100);
    
    // Khống chế Âm lượng bởi Cảm giác Đau chung
    const volumeRaw = Math.min(1.0, purna_gharshana / 500); 
    const volume = Math.pow(volumeRaw, 1.5) * 0.8; 

    let kala_avastha = kala_avastha_mula;
    for (let i = 0; i < spandana_count; i++) {
        // Tần số rặn thắt (Frequency Modulation) 
        const wobble = Math.sin(kala_avastha * 0.05) * (akshas[2] || 0);
        const freq = basePitch + wobble;

        // Xây dựng sóng Sine
        const sineWave = Math.sin(kala_avastha * 2 * Math.PI * freq / spandana_mana);
        
        // Nhiễu loạn lạo xạo Tensegrity (White noise)
        const noiseWave = (Math.random() * 2 - 1) * distortion;
        
        // Hòa trộn
        let mixedWave = (sineWave * (1 - distortion)) + noiseWave;
        
        // Khuếch đại, cắt ngưỡng chân thực
        let s16 = Math.floor(mixedWave * volume * 32767);
        if (s16 > 32767) s16 = 32767;
        if (s16 < -32768) s16 = -32768;
        
        dhvani_dhara.writeInt16LE(s16, i * 2);
        kala_avastha++;
    }

    return { dhvani_dhara, kala_avastha_para: kala_avastha };
}

module.exports = {
    Srotra_Tensegrity_Udaya
};
