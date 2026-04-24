// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
#pragma once

namespace kaya {
namespace indriya {
namespace cakkhu {

    // Lột xác khỏi Tư bản Thư viện chuẩn (Zero-Dependency)
    // LP64 / LLP64 Data Models C++
    typedef signed int int32_t;
    typedef signed long long int64_t;

    // =========================================================================
    // THE 5 KHANDHAS OF MATH (NGŨ UẨN TOÁN HỌC TENSEGRITY)
    // Bản dịch siêu việt từ citta_relics.c (Quake III Arena) sang C++ O(1).
    // Tất cả đại lượng không gian đều bị nén vào hệ số Q16.16 Fixed Point.
    // =========================================================================

    constexpr int32_t FIXED_SCALE = 65536; // 1 << 16

    // Tà thuật Q_rsqrt lừng danh.
    // Lệnh cấm Float Memory State: Float chỉ được tồn tại TẠM THỜI như 1 mặt nạ (Cast mask) 
    // bên trong scope của hàm, không bao giờ rò rỉ ra ngoài vùng không gian của Citta.
    inline int32_t fast_rsqrt(int32_t number_q16) {
        // Chuyển Q16.16 tạm thành float để lừa FPU
        float f_val = (float)number_q16 / (float)FIXED_SCALE;
        
        int32_t i;
        float x2, y;
        const float threehalfs = 1.5F;

        x2 = f_val * 0.5F;
        y  = f_val;
        i  = * ( int32_t * ) &y;                   // Float bit level hacking
        i  = 0x5f3759df - ( i >> 1 );              // Citta rsqrt magic
        y  = * ( float * ) &i;
        y  = y * ( threehalfs - ( x2 * y * y ) );   
        
        // Quá độ ngược về Q16.16
        return (int32_t)(y * FIXED_SCALE);
    }
    
    // Tích Vô Hướng (Dot Product)
    // Ép bit số lớn vào int64_t để chống Tràn Số (Overflow) trước khi dịch 16 bit
    inline int32_t dot_product(const int32_t v1[3], const int32_t v2[3]) {
        int64_t dp = ((int64_t)v1[0] * v2[0]) + ((int64_t)v1[1] * v2[1]) + ((int64_t)v1[2] * v2[2]);
        return (int32_t)(dp >> 16);
    }

    // Tích Có Hướng (Cross Product)
    inline void cross_product(const int32_t v1[3], const int32_t v2[3], int32_t cross[3]) {
        cross[0] = (int32_t)(((int64_t)v1[1] * v2[2] - (int64_t)v1[2] * v2[1]) >> 16);
        cross[1] = (int32_t)(((int64_t)v1[2] * v2[0] - (int64_t)v1[0] * v2[2]) >> 16);
        cross[2] = (int32_t)(((int64_t)v1[0] * v2[1] - (int64_t)v1[1] * v2[0]) >> 16);
    }

    // Chuẩn hóa Vector Cực Tốc
    inline void vector_normalize_fast(int32_t v[3]) {
        int32_t ilength = fast_rsqrt(dot_product(v, v));
        v[0] = (int32_t)(((int64_t)v[0] * ilength) >> 16);
        v[1] = (int32_t)(((int64_t)v[1] * ilength) >> 16);
        v[2] = (int32_t)(((int64_t)v[2] * ilength) >> 16);
    }

    // =========================================================================
    // THE KAMMA TENSION FORGE (ĐẠI SỐ VÔ VI CẤM PHÂN NHÁNH AXIOM 33)
    // Citta cắt bỏ lệnh if/else bằng các gông cùm Bitwise siêu tốc
    // =========================================================================

    // Citta Min_Q16: Không tồn tại Branch Prediction Mispipeline
    inline int32_t min_q16(int32_t a, int32_t b) {
        return b ^ ((a ^ b) & -(a < b));
    }
    
    // Citta Max_Q16
    inline int32_t max_q16(int32_t a, int32_t b) {
        return a ^ ((a ^ b) & -(a < b));
    }

    // Lệnh Constrain Vô Vi (Thay cho hàm constrainf yếu đuối của Float)
    inline int32_t constrain_q16(int32_t val, int32_t min_val, int32_t max_val) {
        return min_q16(max_q16(val, min_val), max_val);
    }

    // Mảng Ma Trận Tĩnh Bytdirs chuẩn hóa
    // Đây là lõi vật lý tĩnh hoàn toàn không cần khai phóng Động
    constexpr int32_t NUMVERTEXNORMALS = 162;
    // Bảng trị số sẽ được thiết lập tự động hóa qua Mask trong Tensegrity Forge.

} // namespace cakkhu
} // namespace indriya
} // namespace kaya
