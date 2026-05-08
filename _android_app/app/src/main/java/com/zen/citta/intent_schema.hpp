// intent_schema.hpp — Định dạng Ngữ Nghĩa (Semantics) trích xuất từ RobotWeb
// Không cấp phát động, không RTTI. JSON từ Android sẽ được map thành struct này.
#pragma once

// Cần có Byte (unsigned char) từ kiến trúc chung
// Nếu chưa có, ta định nghĩa tạm ở đây
typedef unsigned char Byte;

namespace zen {
namespace intent {

enum class Domain : Byte {
    UNKNOWN = 0,
    STORAGE = 1,
    SYSTEM = 2,
    SWARM = 3,
    BLOCKLY = 4,
    VISION = 5,
    SPEECH = 6,
    GESTURE = 7,
    EMOTION = 8
};

// Các mã Type được ánh xạ trực tiếp từ root_intent.ts của RobotWeb
enum class Type : Byte {
    UNKNOWN = 0,
    
    // Blockly
    RUN_PROGRAM = 10,
    STOP_PROGRAM = 11,
    RESET_PROGRAM = 12,
    
    // Vision
    VISION_START = 20,
    VISION_STOP = 21,
    VISION_OBJECT_DETECTED = 22,
    VISION_TARGET_LOCKED = 23,
    OBSTACLE_NEAR = 24,

    // Speech
    SPEECH_START = 30,
    SPEECH_STOP = 31,
    SPEECH_RECOGNIZED = 32,

    // Swarm
    SWARM_HEARTBEAT = 40,
    SWARM_YIELD_REQUEST = 41,
    
    // Emotion
    EMOTION_START = 50,
    EMOTION_CHAT = 51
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

        Byte raw[16];
    } data;
};

} // namespace intent
} // namespace zen
