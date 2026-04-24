// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// AXIOM 16: KHƯỚC TỪ ẢO GIÁC DẤU PHẨY ĐỘNG (NO FLOAT)
// AXIOM 33: ĐẠI SỐ VÔ VI (ZERO BRANCHING)
// AXIOM 43: TOPO-ENTROPY DOCTRINE (MIX MATRIX CỐ ĐỊNH, KHÔNG CẤU HÌNH)

#ifndef KAMMA_MIXER_HPP
#define KAMMA_MIXER_HPP

#include "indriya/cakkhu/nadi_khandha.hpp"

namespace kaya {

// Kamma (Nghiệp/Cơ Bắp) - Bản dịch Fixed-Point O(1) từ Betaflight
// Mọi đại lượng ở đây (Kp, Ki, Kd, Gyro, Error) đều ở định dạng int32_t (Q16.16)
class KammaMixer {
public:
    static constexpr int32_t FD_ROLL  = 0;
    static constexpr int32_t FD_PITCH = 1;
    static constexpr int32_t FD_YAW   = 2;
    static constexpr int32_t XYZ_AXIS_COUNT = 3;
    static constexpr int32_t MAX_MOTORS = 4;

    struct KammaTensionState {
        int32_t prev_gyro[XYZ_AXIS_COUNT];
        int32_t I_term[XYZ_AXIS_COUNT];
    };

    // Ma trận QuadX cứng (Cấm Config động theo A43)
    // Tọa độ [Roll, Pitch, Yaw, Throttle]
    // Q16.16 values: 1.0 = 65536, -1.0 = -65536
    static constexpr int32_t MIX_MATRIX[MAX_MOTORS][4] = {
        {-65536,  65536, -65536, 65536}, // Motor 1 (Rear Right)
        { -65536, -65536,  65536, 65536}, // Motor 2 (Front Right)
        {  65536,  65536,  65536, 65536}, // Motor 3 (Rear Left)
        {  65536, -65536, -65536, 65536}  // Motor 4 (Front Left)
    };

    // Hàm đập nhịp tim Động lực học (Nén thẳng Lực căng vào Motor)
    // dT_q16: Chu kỳ lặp (Giây) dưới dạng Q16
    // pidFreq_q16: Tần số lặp (Hz) dưới dạng Q16
    static void ignite_karma(
        KammaTensionState& state,
        const int32_t setpoint[XYZ_AXIS_COUNT], 
        const int32_t gyro_rate[XYZ_AXIS_COUNT],
        const int32_t Kp[XYZ_AXIS_COUNT],
        const int32_t Ki[XYZ_AXIS_COUNT],
        const int32_t Kd[XYZ_AXIS_COUNT],
        int32_t dT_q16,
        int32_t pidFreq_q16,
        int32_t iTermLimit,
        int32_t throttle_q16,
        int32_t motor_out[MAX_MOTORS] // Trả về tọa độ Lực (Output)
    ) {
        int32_t pidSum[XYZ_AXIS_COUNT];

        // Lặp qua 3 Trục Không gian: Roll, Pitch, Yaw
        for (int axis = 0; axis < XYZ_AXIS_COUNT; ++axis) {
            // 1. Lọc nhiễu tĩnh & Tính Lực Trượt (Error)
            int32_t errorRate = setpoint[axis] - gyro_rate[axis];
            
            // 2. P-Term (P = Kp * Error)
            int32_t P = (int32_t)(((int64_t)Kp[axis] * errorRate) >> 16);

            // 3. I-Term (I += Ki * Error * dT)
            int64_t ki_err = ((int64_t)Ki[axis] * errorRate) >> 16;
            int32_t iTermChange = (int32_t)((ki_err * dT_q16) >> 16);
            
            // Gông cùm Bitwise thay cho Cắt ngọn if/else (Axiom 33)
            state.I_term[axis] = indriya::cakkhu::constrain_q16(
                state.I_term[axis] + iTermChange, 
                -iTermLimit, iTermLimit
            );
            
            // 4. D-Term (D = Kd * Delta_Gyro)
            int32_t gyroDelta = gyro_rate[axis] - state.prev_gyro[axis];
            int32_t delta = (int32_t)(-((int64_t)gyroDelta * pidFreq_q16) >> 16);
            int32_t D = (int32_t)(((int64_t)Kd[axis] * delta) >> 16);
            state.prev_gyro[axis] = gyro_rate[axis];

            // Xé bỏ 2 khối u F-Term và S-Term. Giữ lại 3 thanh kiếm P.I.D thuần khiết.
            pidSum[axis] = P + state.I_term[axis] + D;
        }

        // 5. Ma trận trộn O(1) không rẽ nhánh (Axiom 33 & 45)
        int32_t MOTOR_MIN = 0; 
        int32_t MOTOR_MAX = 65536; // Sức căng tối đa = 1.0f (Q16)

        for (int i = 0; i < MAX_MOTORS; ++i) {
            // Nén Ma trận 4x3 Không Gian xuống hệ trục Hạt Động Cơ
            int64_t mix = 0;
            mix += ((int64_t)pidSum[FD_ROLL]  * MIX_MATRIX[i][0]) >> 16;
            mix += ((int64_t)pidSum[FD_PITCH] * MIX_MATRIX[i][1]) >> 16;
            mix += ((int64_t)pidSum[FD_YAW]   * MIX_MATRIX[i][2]) >> 16;
            mix += ((int64_t)throttle_q16      * MIX_MATRIX[i][3]) >> 16;

            int32_t raw_motor = (int32_t)mix;
            // Thay thế hàm if (mix > Max) Motor = Max của BF
            motor_out[i] = indriya::cakkhu::constrain_q16(raw_motor, MOTOR_MIN, MOTOR_MAX);
        }
    }
};

} // namespace kaya

#endif // KAMMA_MIXER_HPP
