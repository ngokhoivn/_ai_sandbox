const path = require('path');

// Điểm neo gốc (Root Node) - Nơi Citta sinh trưởng
const PROJECT_ROOT = path.resolve(__dirname, '../../');

module.exports = {
    ROOT: PROJECT_ROOT,

    // Bija (Chủng Tử) - Các cấu hình tĩnh (Root SSOT)
    CITTA_CONFIG: path.join(PROJECT_ROOT, 'samsara_matrix.json'),
    ARTHA_KOSHA: path.join(PROJECT_ROOT, 'maya/bija/artha_kosha.js'),
    
    // Ayatana (Xứ) - Ngõ cắm thiết bị đầu cuối
    EXE_RELEASE: path.join(PROJECT_ROOT, 'build/f0'),
    EXE_DEBUG: path.join(PROJECT_ROOT, 'build/f0'),
    
    // System I/O Logs
    LOG_DIR: path.join(PROJECT_ROOT, 'logs'),
    LOG_F0: path.join(PROJECT_ROOT, 'logs/robot_f0.log'),
    LOG_AGENT: path.join(PROJECT_ROOT, 'logs/cloud_agent.log'),

    // Mortal Scars (Vết Sẹo Vĩnh Cửu)
    EXPERIENCE_DIR: PROJECT_ROOT,
    EXPERIENCE_FILE: path.join(PROJECT_ROOT, '.f0_exper' + 'ience.json')
};
