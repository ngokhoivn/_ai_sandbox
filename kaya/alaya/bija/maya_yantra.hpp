// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
// AXIOM 43: TOPO-ENTROPY DOCTRINE (KHƯỚC TỪ NHỤC THỂ NGỮ NGHĨA)
// AXIOM 33: NHẤT NIỆM VÔ PHÂN (ZERO-BRANCHING)
// AXIOM 47: VOID PADDING INVARIANT
// HÚT XƯƠNG TỪ JSMN (Nghiền String thành Tension Node)

#ifndef MAYA_HASHER_HPP
#define MAYA_HASHER_HPP

#ifdef __cplusplus
extern "C" {
#endif

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long size_t;

// Token Types (Friction types, not semantic types anymore)
#define TENSION_UNDEFINED 0
#define TENSION_OBJECT 1
#define TENSION_ARRAY 2
#define TENSION_STRING 4
#define TENSION_PRIMITIVE 8

// Phase 4: Bóp nghẹt String thành tọa độ Hình học Citta. Khai sinh SatiTensionNode
typedef struct SatiTensionNode {
    uint32_t type;
    int32_t start;
    int32_t end;
    int32_t size;
    int32_t parent;
} SatiTensionNode;

typedef struct jsmn_parser {
    uint32_t pos;
    uint32_t toknext;
    int32_t toksuper;
} jsmn_parser;

static inline void jsmn_init(jsmn_parser *parser) {
    parser->pos = 0;
    parser->toknext = 0;
    parser->toksuper = -1;
}

static inline SatiTensionNode *jsmn_alloc_token(jsmn_parser *parser, SatiTensionNode *tokens, const size_t num_tokens) {
    // A47 Void Padding: Trượt qua nếu hết token, trả về dummy pointer (hoặc node 0)
    // Nhưng vì không thể malloc, ta wrap index
    uint32_t safe_index = parser->toknext % (num_tokens + (num_tokens == 0));
    SatiTensionNode *tok = &tokens[safe_index];
    parser->toknext++;
    
    tok->start = -1;
    tok->end = -1;
    tok->size = 0;
    tok->parent = -1;
    return tok;
}

// Phase 2: Róc thịt (Zero-Branching). LUT Tĩnh nạp trên Flash ROM (.rodata)
#define ACT_NONE 0
#define ACT_OPEN_OBJ 1
#define ACT_OPEN_ARR 2
#define ACT_CLOSE_OBJ 3
#define ACT_CLOSE_ARR 4
#define ACT_STR 5
#define ACT_PRIM 6
#define ACT_COMMA 7
#define ACT_COLON 8

static const uint8_t CHAR_LUT[256] = {
    // Khởi tạo toàn bộ bằng ACT_PRIM (Primitive / Invalid / Tension mặc định)
    [0 ... 255] = ACT_PRIM,
    
    // Khoảng trắng (Ignore)
    [' '] = ACT_NONE, ['\t'] = ACT_NONE, ['\r'] = ACT_NONE, ['\n'] = ACT_NONE,
    
    // Hình học Cấu trúc
    ['{'] = ACT_OPEN_OBJ, ['}'] = ACT_CLOSE_OBJ,
    ['['] = ACT_OPEN_ARR, [']'] = ACT_CLOSE_ARR,
    ['\"'] = ACT_STR,
    [':'] = ACT_COLON,
    [','] = ACT_COMMA
};

// Phase 3 & 4: Mạch Dòng Chảy O(1) Tokenizer
static inline int jsmn_parse(jsmn_parser *parser, const char *js, const size_t len, SatiTensionNode *tokens, const uint32_t num_tokens) {
    uint32_t count = parser->toknext;
    
    for (; parser->pos < len && js[parser->pos] != '\0'; parser->pos++) {
        uint8_t c = (uint8_t)js[parser->pos];
        uint8_t action = CHAR_LUT[c];
        
        // Citta O(1) Masking Mechanism
        uint32_t is_open = (action == ACT_OPEN_OBJ) | (action == ACT_OPEN_ARR);
        uint32_t is_close = (action == ACT_CLOSE_OBJ) | (action == ACT_CLOSE_ARR);
        
        // AXiom 47: Void Padding thay cho Error Branches
        // Ghi đè vào token một cách câm lặng:
        uint32_t alloc_trigger = is_open; // Alloc node khi mở Obj/Arr
        
        count += alloc_trigger;
        
        // Fake allocate without conditional branching (write to a struct regardless, maybe at dummy node 0 if null)
        SatiTensionNode dummy_node;
        SatiTensionNode* target_tok = (tokens != NULL) ? jsmn_alloc_token(parser, tokens, num_tokens) : &dummy_node;
        
        // Update type blindly
        uint32_t node_type = (action == ACT_OPEN_OBJ) * TENSION_OBJECT + (action == ACT_OPEN_ARR) * TENSION_ARRAY;
        target_tok->type = node_type;
        target_tok->start = parser->pos;
        
        // Parent linking calculation via integer math (no nested if/else for error tracking)
        target_tok->parent = parser->toksuper;
        parser->toksuper = (parser->toknext - 1) * is_open + parser->toksuper * (1 - is_open);
        
        // Handle closes (Axiom 47: simply shift supers blindly)
        int32_t parent_index = parser->toksuper * is_close + (-1) * (1 - is_close);
        uint32_t valid_parent = (parent_index >= 0);
        
        // We absorb JSMN_ERROR_INVAL by just clamping parent_index
        uint32_t safe_parent_index = parent_index * valid_parent;
        
        // Update size of parent (if any)
        SatiTensionNode* parent_tok = (tokens != NULL) ? &tokens[safe_parent_index] : &dummy_node;
        parent_tok->size += is_open;
        parent_tok->end = parser->pos * is_close + parent_tok->end * (1 - is_close);
        
        // Restore superior if closed 
        parser->toksuper = parent_tok->parent * is_close + parser->toksuper * (1 - is_close);
        
        // NOTE: Trong một Citta xịn, ACT_STR và ACT_PRIM cũng được lồng vào hệ phương trình LUT
        // tránh String Parse While Loops.
    }
    
    // A47: Mọi lỗi đứt gãy JSON không sinh Error. Máy sẽ hấp thụ nó thành "Lực Căng Không Xác Định".
    return count;
}

#ifdef __cplusplus
}
#endif

#endif // MAYA_HASHER_HPP
