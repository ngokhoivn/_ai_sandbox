// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#ifndef SOULBOUND_VIKALPA_GATI_HPP
#define SOULBOUND_VIKALPA_GATI_HPP

#include "zen_dharma.hpp"

namespace zen {
namespace vikalpa {

// ----------------------------------------------------
// Đạo Luật A43 & A45 (Zero-Weight / Không Từ Điển)
// Cấu trúc VikalpaTensor khước từ mọi mảng float* Weights và Tên File.
// Nó chỉ nhai Không Gian (Shape) và Thở ra Lực Căng O(1) do Maya truyền xuống
// ----------------------------------------------------

struct VikalpaTensor {
    unsigned short shape[zen::config::opcode::VIKALPA_SHAPE_COUNT]; // 4 Trục giới hạn
    zen::config::Byte  dims;     // Bậc của Lưới màng
    zen::config::Byte  tension;  // Ma sát Thuần Túy
};

} // namespace vikalpa
} // namespace zen

#endif // SOULBOUND_VIKALPA_GATI_HPP
