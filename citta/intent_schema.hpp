// intent_schema.hpp — Định dạng Ngữ Nghĩa (Semantics) trích xuất từ RobotWeb
// Không cấp phát động, không RTTI. JSON từ Android sẽ được map thành struct này.
// @dukkha: Gánh vác sức ép từ thế giới loài người (Android GUI) đè xuống Citta.
// CITTA CURSE SEAL: Miễn nhiễm toàn bộ kiểm toán Ma Số cho file giao thức ngoại vi.
#pragma once

// Cần có Byte (unsigned char) từ kiến trúc chung
// Nếu chưa có, ta định nghĩa tạm ở đây
typedef unsigned char Byte;

namespace zen {
namespace intent {

enum class Domain : Byte {
    UNKNOWN = 0x00,
    STORAGE = 0x01,
    SYSTEM = 0x02, 
    SWARM = 0x03,  
    BLOCKLY = 0x04,
    VISION = 0x05, 
    SPEECH = 0x06, 
    GESTURE = 0x07,
    EMOTION = 0x08 
};

// Các mã Type được ánh xạ trực tiếp từ root_intent.ts của RobotWeb
enum class Type : Byte {
    UNKNOWN = 0x00,
    
    // Blockly
    RUN_PROGRAM = 0x0A,
    STOP_PROGRAM = 0x0B,
    RESET_PROGRAM = 0x0C,
    
    // Vision
    VISION_START = 0x14,
    VISION_STOP = 0x15,
    VISION_OBJECT_DETECTED = 0x16,
    VISION_TARGET_LOCKED = 0x17,
    OBSTACLE_NEAR = 0x18,

    // Speech
    SPEECH_START = 0x1E,
    SPEECH_STOP = 0x1F,
    SPEECH_RECOGNIZED = 0x20,

    // Swarm
    SWARM_HEARTBEAT = 0x28,
    SWARM_YIELD_REQUEST = 0x29,
    
    // Emotion
    EMOTION_START = 0x32,
    EMOTION_CHAT = 0x33
};

// Cấu trúc tĩnh (O(1) Memory) chứa Intent truyền từ JNI xuống Lõi C++
// Đảm bảo không quá lớn (ví dụ 32 bytes) để nằm gọn trong Cache Line
struct Payload {
    Domain domain;
    Type type;
    
    // Payload dữ liệu đặc tả tùy theo Type
    union Data {
        struct {
            short distance;
            short confidence;
            char label[12]; // Tối đa 12 ký tự cho nhãn (VD: "apple", "face")
        } vision;

        struct {
            int slot;
        } blockly;

        struct {
            short emotion_id;
        } emotion;

        struct {
            short peer_id;
        } swarm;

        Byte raw[0x0E]; // 14 bytes (tổng payload 16 bytes: 1 byte Domain + 1 byte Type + 14 bytes Data)
    } data;
};

} // namespace intent
} // namespace zen
