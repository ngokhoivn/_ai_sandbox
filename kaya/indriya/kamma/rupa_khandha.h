// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 
#ifndef RUPA_KHANDHA_H
#define RUPA_KHANDHA_H

// ☸️ CẮT ĐỨT STD LỤC CĂN (BARE METAL TYPEDEFS)
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long size_t;
typedef int int32_t;

// ☸️ TRẠNG THÁI TỬ VONG (THAY THẾ EXIT/PRINTF)
#define KAYA_FATAL_OOM 1
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char alaya_rupa_karma_fatal;
#ifdef __cplusplus
}
#endif
#define rupa_karma_fatal alaya_rupa_karma_fatal

// ☸️ [KINH TẠNG] AXIOM 17: RŪPA-KHANDHA (SẮC UẨN) 
// Bể Phóng Thích Dung Tích Cố Định - Pháp Môn Chống Lại Tràn Bộ Nhớ (Zero-Heap)

#define KAYA_MAHABHUTA_SIZE (50 * 1024 * 1024) // 50 Megabytes cho Tứ Đại (Đất, Nước, Lửa, Gió)
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char alaya_rupa_arena[];
extern unsigned long alaya_karma_offset;
#ifdef __cplusplus
}
#endif
#define kaya_rūpa_arena alaya_rupa_arena
#define kaya_karma_offset alaya_karma_offset

// ☸️ Lục Căn Tiếp Xúc (Upādāna - Nhiếp Thủ): 
// Hàm phân bổ mù lòa: Chỉ tiến lên, không bao giờ thu hồi luyến tiếc (Zero GC).
// Cuộc đời của một Vikalpa (Tensor) là một mũi tên Kịp Thời (O(1)).
static inline void* kaya_upadana(size_t size_in_bytes) {
    // Ép kiểu đệm padding 16-bytes (Thiền Định SIMD/GGML tương lai)
    size_t aligned_size = (size_in_bytes + 15) & ~15; 

    // Thuật toán Bitwise O(1) - Zero Branching Mask
    // Nếu (kaya_karma_offset + aligned_size > KAYA_MAHABHUTA_SIZE), is_overflow = 1, else 0.
    uint32_t is_overflow = (kaya_karma_offset + aligned_size > KAYA_MAHABHUTA_SIZE);
    
    // Rót nghiệp lực tử vong (Nếu overflow, fatal = 1, vĩnh viễn không lùi)
    rupa_karma_fatal |= is_overflow;

    // valid_mask: Nếu is_overflow = 0 -> mask = 0xFFFFFFFF (All 1).
    // Nếu is_overflow = 1 -> mask = 0x00000000 (All 0).
    size_t valid_mask = (size_t)(-(1 - is_overflow));

    // Cấp phát mù lòa O(1). Nếu tràn, ptr = NULL (0).
    void* ptr = (void*)((size_t)&kaya_rūpa_arena[kaya_karma_offset] & valid_mask);
    
    // Tịnh tiến offset O(1). Nếu tràn, cộng thêm 0.
    kaya_karma_offset += (aligned_size & valid_mask);

    return ptr;
}

// ☸️ Cảnh Giới Diệt Đế (Nirodha): 
// Reset toàn bộ Mảng Sắc Uẩn sau mỗi Sát-na (Action Frame)
static inline void kaya_nirodha() {
    kaya_karma_offset = 0;
}

#endif
