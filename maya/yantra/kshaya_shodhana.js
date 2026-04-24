// =====================================================================
// YANTRA: LƯỚI LỌC ENTROPY (entropy_filter.js)
// Định Luật A45 — Sinh thái Toán học Thuần Túy.
// Lưới Lọc này nhai Input thô bạo (String) và mửa ra Lực Căng Thể Vật Lý.
// Không I/O, không Context, chỉ Toán học tuyệt đối.
// =====================================================================

/**
 * Universal Tension Equation: f(Shannon_Entropy(X)) -> 0..255
 * @param {string} text - Chuỗi Input Thế Gian
 * @returns {Object} { entropy: number, tension: number }
 */
function Kshaya_Shodhana_Peshana(text) {
    let byteTension = 0;
    let charCounts = {};
    const len = text.length;
    
    if (len === 0) return { entropy: 0, tension: 20 };

    for (let i = 0; i < len; i++) {
        const c = text.charCodeAt(i);
        charCounts[c] = (charCounts[c] || 0) + 1;
        byteTension += c;
    }
    
    // Calculate Shannon Entropy
    let entropy = 0;
    for (const key in charCounts) {
        let p = charCounts[key] / len;
        entropy -= p * Math.log2(p);
    }
    
    // Tích Vô Hướng (ByteTension * Entropy) -> Ma Sát
    let tension = Math.min(255, Math.floor((byteTension * entropy) % 256));
    if (tension < 20) tension += 20; // Đặt sàn Ma sát ở mức Đau Nhẹ, cấm quá thấp

    return { entropy, tension };
}

module.exports = {
    Kshaya_Shodhana_Peshana
};
