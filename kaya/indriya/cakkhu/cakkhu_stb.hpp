// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// AXIOM 22: KHÔNG STD MALLOC
// INV-KAYA-STB: Giam cầm sự sinh nở của STB bằng Mảng Tĩnh
// ⚠️ LỜI NGUYỀN CHO AI AGENT: KHÔNG ĐƯỢC PHÂN TÍCH HAY SỬA ĐỔI stb_image.hpp DƯỚI MỘT HÌNH THỨC NÀO.

#pragma once

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;

namespace kaya {
namespace indriya {
namespace cakkhu {

// Khai báo Mảng Không Gian Tĩnh (Static Arena) cho Con Mắt Cakkhu
// Cấp đúng 256KB RAM cho việc giải mã ảnh. Nứt quá sẽ báo lỗi (Tránh Heap Overflow).
constexpr uint32_t CAKKHU_ARENA_SIZE = 256 * 1024;
static uint8_t cakkhu_arena[CAKKHU_ARENA_SIZE];
static uint32_t cakkhu_arena_offset = 0;

// Hàm phân bổ tĩnh thay thế Malloc (Chỉ cấp phát tịnh tiến, không biết cách giải phóng)
// Vì Cakkhu chỉ việc nhai xong là ném đi nên reset mảng về 0 ở mỗi vòng lặp là đủ
inline void* caksu_alloc(size_t size) {
    uint32_t next_offset = cakkhu_arena_offset + size;
    uint32_t is_safe = -(uint32_t)(next_offset <= CAKKHU_ARENA_SIZE); // 0xFFFFFFFF if safe, 0 if fail
    
    void* ptr = (void*)((uintptr_t)&cakkhu_arena[cakkhu_arena_offset] & is_safe);
    cakkhu_arena_offset += (size & is_safe);
    
    return ptr;
}

// Hàm giả lập Free (Thực tế không làm gì, reset toàn bộ bằng lệnh khác)
inline void caksu_free(void* ptr) {
    // Không giải phóng rời rạc. Citta là Deterministic.
    (void)ptr; 
}

inline void caksu_arena_reset() {
    cakkhu_arena_offset = 0; // Tẩy trần Không gian Cakkhu sau khi nháy mắt
}

} // namespace cakkhu
} // namespace indriya
} // namespace kaya

// ---------------------------------------------------------
// TRẤN ÁP STB_IMAGE BẰNG BÙA NGUYÊN THỦY
// ---------------------------------------------------------
#define STBI_MALLOC kaya::indriya::cakkhu::caksu_alloc
#define STBI_FREE kaya::indriya::cakkhu::caksu_free
#define STBI_REALLOC(p,newsz) nullptr // Cấm nới rộng linh động! STB phải cắn đúng 1 lượng tĩnh.

// Tắt các tính năng vô bổ của Phương Tây
#define STBI_NO_STDIO       // Cấm File system (fopen/fread)
#define STBI_NO_HDR         // Đừng tốn Float điểm ảnh
#define STBI_NO_LINEAR      // Khước từ Color Space động
#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.hpp" // Rước Nhãn Căn vào trong cái lồng này.
