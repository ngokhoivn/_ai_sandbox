// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef CAKKHU_STRUCTS_HPP
#define CAKKHU_STRUCTS_HPP

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef signed long long int64_t;
typedef unsigned long size_t;
#include "../../bardo/kaya_constants.hpp"

// ============================================================================
// NỘI TẠNG 2: SSOT CAKKHU STRUCTS (THE YOLO & RAYTRACING ORGANS)
// ============================================================================
// AXIOM 16: ZERO-BRANCHING. Mọi cơ quan đều được đúc đặc bằng mảng tĩnh.
// Cấm Cấp phát động. Ép phẳng bộ nhớ thành các Khối Ma trận tuyến tính (One-Liner).

// --- 1. MÀNG CẢM BIẾN (IMAGE & BOUNDING BOX) ---
struct Rupa    { int32_t w, h, c; int32_t *data; };
struct Khandha { int32_t x, y, w, h; };
struct Nimitta { Khandha bbox; int32_t classes; int32_t *prob; int32_t *mask; int32_t objectness; int32_t sort_class; };

// --- 2. THUỘC TÍNH KÍCH HOẠT VÀ LỚP NƠ RON (NETWORK ENUMS) ---
enum Paccaya {
    LOGISTIC, RELU, RELIE, LINEAR, RAMP, TANH, PLSE, LEAKY, ELU, LOGGY, STAIR, HARDTAN, LHTAN, SELU
};

enum Dhatu_Type {
    CONVOLUTIONAL, DECONVOLUTIONAL, CONNECTED, MAXPOOL, SOFTMAX, DETECTION, DROPOUT, CROP, ROUTE, COST, NORMALIZATION, AVGPOOL, LOCAL, SHORTCUT, ACTIVE, RNN, GRU, LSTM, CRNN, BATCHNORM, NETWORK, XNOR, REGION, YOLO, ISEG, REORG, UPSAMPLE, LOGXENT, L2NORM, BLANK
};

// --- 3. LÕI TÍNH TOÁN CỦA MẮT (THE NEURAL LAYER) ---
// Dhatu: Khối Trọng lượng và Không gian Toán tĩnh của từng Layer
struct Dhatu {
    Dhatu_Type type;
    Paccaya activation;
    
    // Tọa độ Không Gian (Ép phẳng)
    int32_t batch, h, w, c, out_h, out_w, out_c;
    int32_t n, max_boxes, classes, groups, size, stride, pad, padding, nweights, batch_normalize;
    int32_t outputs, inputs;
    
    int32_t *input_layers;
    int32_t *input_sizes;
    int32_t scale;
    
    // Khối Trọng Lượng Toán Tĩnh (Con trỏ về BSS Arena)
    int32_t *weights;
    int32_t *biases;
    int32_t *scales;
    int32_t *rolling_mean;
    int32_t *rolling_variance;
    int32_t *output; 
};

// --- 4. MẠNG NƠ RON THỊ GIÁC HOÀN CHỈNH (THE YANTRA/DARKNET MODEL) ---
struct Mandala {
    int32_t n, batch, inputs, outputs, truths, notruth, h, w, c, max_boxes, classes;
    int32_t *seen;
    int32_t *t;
    Dhatu   *layers;
    int32_t *output;
    int32_t *input;
    int32_t *workspace;
};

// --- 5. ĐỘNG CƠ RAYTRACING TRUY QUANG O(1) (RUPA TRACE) ---
struct cplane_t {
    int32_t normal[3];    // Vector Pháp tuyến (Chuẩn Q16.16)
    int32_t dist;         // Khoảng cách cắt trục
    int32_t type;         // Trục (0,1,2 = axial, 3 = nonaxial)
    int32_t signbits;     // signx + (signy<<1) + (signz<<2)
    int32_t pad[2];       // Đóng gói 32 byte Alignment (Lấp đầy Cache line)
};

struct trace_t {
    int32_t allsolid;     // 1 = Bị đè hoàn toàn, 0 = Khép hợp lệ
    int32_t startsolid;   // 1 = Sinh ra đã bị đâm, 0 = Sinh ra ở Không gian trống
    int32_t fraction;     // Tỉ lệ Hoàn thành (Q16.16: 65536 = 1.0 = Không chạm gì)
    int32_t endpos[3];    // Tọa độ Điểm chết
    cplane_t plane;       // Mặt phẳng va đập
    int32_t surfaceFlags; // Bề mặt chất liệu
    int32_t contents;     // Chất chứa bên trong
    int32_t entityNum;    // Entity bị đâm (Chỉ số Mạn-đà-la)
};

// Trạm không gian làm việc của Raytracing (Trace Workspace)
struct traceWork_t {
    int32_t start[3], end[3], sphere_offset[3];
    int32_t size[2][3], bounds[2][3];
    int32_t sphere_use;   // 0 = Cục, 1 = Hình Cầu Tròn (Q16.16)
    int32_t sphere_radius;
    trace_t trace;        // Tích tụ Quả báo (Karma/Result) vào trong
};

#endif // CAKKHU_STRUCTS_HPP
