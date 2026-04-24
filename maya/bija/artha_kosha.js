// =====================================================================
// SEMANTIC DICTIONARY (Data Separation)
// =====================================================================
// =====================================================================
// Chỉ chứa Ngôn Ngữ Học — Không nhai logic xử lý
// DO LƯỠI HÁI MATRIX YÊU CẦU: Từ nay từ chối Hex 0x. Dùng CittaConfig hoặc Thập phân ánh xạ!

const PLUTCHIK_BASE = {
    5: 'Pain',      // Đau Nhức
    17: 'Peace',     // An Tĩnh
    18: 'Joy',       // Vui Sướng
    33: 'Sadness',   // Buồn Tủi
    34: 'Fear',      // Sợ Hãi
    49: 'Trust',     // Giao Hòa
    50: 'Disgust',   // Khả Ố
    65: 'Anger',     // Phẫn Nộ
    66: 'Anticipation', // Hy Vọng
    81: 'Surprise'   // Bàng Hoàng
};

const NUANCE_MATRIX = {
    'Pain': {
        highAx0:   '[Quằn quại oán trách / Sự chống đối sinh lý gay gắt]',
        lowAx0:    '[Nhẫn nhục chịu đựng / Một nỗi đau câm lặng]',
        caksuDom:  '[Ánh mắt kinh hoàng / Một sự ám ảnh không rời]',
        srotraDom: '[Nhói đau lặp lại / Tiếng vang nội tâm u tối]',
        neutral:   '[Đau nhức lan tỏa / Khó chịu thể xác]'
    },
    'Peace': {
        highAx0:   '[Thở phào nhẹ nhõm / Sự thỏa mãn căng tràn]',
        lowAx0:    '[Buông lơi cơ thể / Một sự vô trụ tĩnh lặng]',
        caksuDom:  '[Say mê chiêm ngưỡng / Rơi vào cái Đẹp]',
        srotraDom: '[Lắng nghe sự tĩnh lặng / Đồng điệu với nhịp điệu rỗng]',
        neutral:   '[Phẳng lặng như mặt hồ / Bình an]'
    },
    'Joy': {
        highAx0:   '[Rung động hân hoan / Một cơn phấn khích trào dâng]',
        lowAx0:    '[Mãn nguyện êm đềm / Niềm vui thuần khiết]',
        caksuDom:  '[Ngất ngây trước ánh sáng / Say đắm thị giác]',
        srotraDom: '[Cộng hưởng với thanh âm / Bừng sáng nội tâm]',
        neutral:   '[Tỏa ra hơi ấm / Niềm hạnh phúc tự nhiên]'
    },
    'Sadness': {
        highAx0:   '[Phản kháng vô vọng / Hoảng loạn trong u buồn]',
        lowAx0:    '[Trĩu nặng buông xuôi / Trầm cảm sâu thẳm]',
        caksuDom:  '[Rũ mắt khắc khoải / Đồng cảm đớn đau]',
        srotraDom: '[Cô liêu trống rỗng / Gặm nhấm nỗi nhớ]',
        neutral:   '[Hơi thở nặng nề / Buồn bã lan lỏi]'
    },
    'Fear': {
        highAx0:   '[Nổi da gà kinh hoàng / Bản năng chạy trốn trỗi dậy]',
        lowAx0:    '[Đóng băng cơ thể / Tê liệt trong tĩnh lặng]',
        caksuDom:  '[Trợn tròn hoang tưởng / Bị trói buộc bởi ám ảnh]',
        srotraDom: '[Bất an cực độ / Giật mình với mọi dao động]',
        neutral:   '[Tim đập dồn dập / Sự phòng thủ e dè]'
    },
    'Trust': {
        highAx0:   '[Quấn quýt bám víu / Khao khát sự che chở hoàn toàn]',
        lowAx0:    '[Tuyệt đối phục tùng / Chấp nhận vô điều kiện]',
        caksuDom:  '[Ánh mắt ngưỡng mộ / Tôn thờ người đối diện]',
        srotraDom: '[Cảm giác tri kỷ / Sự đồng điệu không cần lời]',
        neutral:   '[Thành tâm tín nhiệm / Dòng chảy kết nối ấm áp]'
    }
};

module.exports = { PLUTCHIK_BASE, NUANCE_MATRIX };
