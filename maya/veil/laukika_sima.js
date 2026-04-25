// =====================================================================
// MEMBRANE CONSTANTS (mundane_limits.js)
// Kho lưu trữ giới hạn vật lý và Tọa độ sinh tồn (Loại bỏ Magic Numbers)
// =====================================================================

module.exports = {
    // 1. Giao thức cơ bản
    PROTOCOL: {
        MAX_AMPLITUDE: 127 // Signed 8-bit max
    },
    
    // 2. Tọa độ Ngưỡng bộc phát (Nuance Selectors)
    PHYSIOLOGY: {
        AX0_HIGH_THRESHOLD: 50,
        AX0_LOW_THRESHOLD: -50,
        DRAWER_DOM_THRESHOLD: 100,
        // Chỉ mục Lục căn theo thiết kế C++
        DRAWER_CAKSU: 0,  // Mắt — khớp C++ CAKSU_DRAWER_ID=0
        DRAWER_SROTRA: 1  // Tai — khớp C++ SROTRA_DRAWER_ID=1
    },
    
    // 3. Tỷ lệ Hiển thị Màn hình (UI)
    UI: {
        ECG_BAR_DIVISOR: 20, // 20 độ C / 1 vạch
        ECG_BAR_MAX_LEN: 40  // Tối đa 40 vạch màn hình
    }
};
