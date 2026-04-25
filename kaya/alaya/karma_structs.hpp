// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef KARMA_STRUCTS_HPP
#define KARMA_STRUCTS_HPP

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef signed long long int64_t;
typedef unsigned long size_t;

// Forward declarations
struct karma_tensor;

// ============================================================================
// NỘI TẠNG 3: SSOT KARMA STRUCTS (THE TENSOR & MATH ORGANS)
// ============================================================================
// Đang trong quá trình Merge từ các phân vùng (1) Sankhara và (2) Mandala.

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 1: SANKHARA - Hành]
// ----------------------------------------------------------------------------
// Anicca Santi - Vijnana Thiti (Bộ lọc tịnh chỉ sự biến thiên)
struct AniccaSanti {
    int32_t vijnana_thiti; // Thức trú (Last Value)
    int32_t tapas;         // Hệ số khổ hạnh (Alpha Q16.16)
    int32_t is_arisen;     // Trạng thái khởi sinh (Mask O(1))
};

// Citta Rupa - Kalapa Samuha (Bắt khối Không gian)
struct RupaKalapa {
    int32_t pathavi_min; // Biên địa dưới
    int32_t pathavi_max; // Biên địa trên
    int32_t bala;        // Lực lượng (Mass)
};


// ----------------------------------------------------------------------------
// [PHÂN VÙNG 2: ALAYA MANDALA - Cửa ngõ Master]
// ----------------------------------------------------------------------------
// Tập hợp Băm (HashSet) để dò tìm Tensor O(1)
struct karma_hash_set {
    size_t size;
    struct karma_tensor ** keys; // actual tensors in the set
};

// Đồ Thị Nghiệp Lực (Computation Graph)
struct karma_cgraph {
    int32_t size;
    int32_t n_nodes;
    int32_t n_leafs;
    
    struct karma_tensor ** nodes;     // tensors with data that can change
    struct karma_tensor ** grads;     // outputs of these are the gradients
    struct karma_tensor ** grad_accs; // accumulators for node gradients
    struct karma_tensor ** leafs;     // tensors with constant data
    
    struct karma_hash_set visited_hash_set;
};

// Đối tượng Nghiệp lực (Memory Object Header)
struct karma_object {
    size_t offs;
    size_t size;
    struct karma_object * next;
    char padding[8];
};

// Lò Bát Quái - Không Gian Chứa Nghiệp (Context / Arena)
struct karma_context {
    size_t mem_size;
    void * mem_buffer;
    bool   mem_buffer_owned;
    bool   no_alloc;
    bool   no_alloc_save;
    int32_t n_objects;
    
    struct karma_object * objects_begin;
    struct karma_object * objects_end;
};

// Các Struct Parameters cho Custom Map Ops
struct karma_map_custom1_op_params { void * fun; int32_t n_tasks; void * userdata; };
struct karma_map_custom2_op_params { void * fun; int32_t n_tasks; void * userdata; };
struct karma_map_custom3_op_params { void * fun; int32_t n_tasks; void * userdata; };
struct karma_custom_op_params      { void * fun; int32_t n_tasks; void * userdata; };

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 3: BIJA - Hạt (B-Tree & Cache)]
// ----------------------------------------------------------------------------

// Lăng kính JSMN Parsing O(1)
struct jsmn_parser { uint32_t pos; uint32_t toknext; int32_t toksuper; };

// Hạt giống Tâm Thức (32-bytes Memory Brick)
// Hợp nhất giữa B-Tree Payload và JSMN Token
struct SatiTensionNode {
    uint32_t key;            // Trục thời gian / Lực căng (4 bytes)
    union {
        uint8_t payload[28]; // Raw payload cho B-Tree
        struct {             // Ngữ nghĩa JSMN Token (5 * 4 = 20 bytes)
            int32_t type;
            int32_t start;
            int32_t end;
            int32_t size;
            int32_t parent;
        } jsmn;
    };
};

// Trang Ký Ức Vật Lý (Smriti Chakra Page - 4096 bytes + Header)
struct DbPage {
    uint32_t pgno;           // Số thứ tự trang (Tọa độ EEPROM)
    uint8_t aData[4096];     // Dải tĩnh chứa mảnh Sẹo Lực Căng (PAGE_SIZE)
    bool isDirty;            // Cờ Vết thương rỉ máu
    uint16_t nRef;           // Bộ đếm niêm phong (Thay thế Mutex)
};

// Khung Xương Trang B-Tree (Nằm đè lên vùng aData của DbPage)
struct MemPage {
    uint32_t pgno;
    uint16_t nCell;          // Số hạt Sẹo trong trang
    SatiTensionNode aCell[127]; // (4096 / 32) - 1 = 127 Cells tĩnh
    uint32_t rightChild;     // Nhánh phải (nếu là Node nhánh)
    bool isLeaf;
};

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 4: PRANA - Khí (Cốt lõi Tensor)]
// ----------------------------------------------------------------------------
struct karma_init_params {
    size_t mem_size;   // bytes
    void * mem_buffer; // nếu NULL sẽ dùng memory map nội bộ
    bool   no_alloc;   // cờ không cấp phát động
};

// Ác Thần Đa Chiều (N-dimensional Tensor)
struct karma_tensor {
    uint8_t type;

    struct karma_backend_buffer * buffer;

    int64_t ne[4]; // KARMA_MAX_DIMS = 4
    size_t  nb[4]; // stride in bytes

    uint8_t op;
    int32_t op_params[64 / sizeof(int32_t)]; // KARMA_MAX_OP_PARAMS = 64

    int32_t flags;

    struct karma_tensor * src[10]; // KARMA_MAX_SRC = 10

    struct karma_tensor * view_src;
    size_t               view_offs;

    void * data;

    char name[64]; // KARMA_MAX_NAME = 64

    char padding[8];
};

#endif // KARMA_STRUCTS_HPP
