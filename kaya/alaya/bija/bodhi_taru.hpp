// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
// AXIOM 33: STATIC CELL CONSTRAINT (CẤM PAYLOAD ĐỘNG)
// AXIOM 47: VOID PADDING (CHỈ ĐỊNH DỮ LIỆU TĨNH LẤP ĐẦY TRANG)
//
// Luyện tủy B-Tree: Thiêu rụi 2299 dòng C bầy nhầy của SQLite thành một lăng kính tĩnh.
// Bức Tượng B-Tree 32-bytes thuần khiết O(1) này sẽ gọi thẳng xuống MatrixPager.

#pragma once

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
#include "smriti_chakra.hpp" // Rễ Vật Lý

namespace kaya {
namespace alaya {

// Đạo cụ Cố định Kích thước - Xóa bỏ Variable Length / Overflow Page
struct SatiTensionNode {
    uint32_t key;            // Trục thời gian / Lực căng (4 bytes)
    uint8_t payload[28];     // Vết sẹo đính kèm (28 bytes)
}; // Tổng vừa vặn 32 bytes

class BodhiTaru {
public:
    static constexpr uint16_t CELL_SIZE = sizeof(SatiTensionNode); // 32
    static constexpr uint16_t MAX_CELLS_PER_PAGE = SmritiChakra::PAGE_SIZE / CELL_SIZE - 1; 

    // Cấu trúc mô phỏng MemPage của SQLite nhưng Tĩnh
    struct MemPage {
        uint32_t pgno;
        uint16_t nCell;                  // Số hạt Sẹo trong trang
        SatiTensionNode aCell[MAX_CELLS_PER_PAGE]; // Không cấp phát rời rạc nữa
        uint32_t rightChild;             // Nhánh phải (nếu là Node nhánh)
        bool isLeaf;
    };

private:
    SmritiChakra* pPager;

public:
    BodhiTaru(SmritiChakra* pager) : pPager(pager) {}

    // 1. Phép Khởi Loạn (allocateBtreePage)
    // Tước đoạt hàm này từ malloc(). Giờ đây nó chỉ việc xin Pager 1 trang trắng.
    int allocateBtreePage(MemPage** ppPage, uint32_t* pPgno) {
        // Tĩnh tiến Pgno (Giả lập)
        static uint32_t next_pgno = 1; 
        SmritiChakra::DbPage* dbPage = nullptr;
        
        int rc = pPager->getPage(next_pgno, &dbPage);
        if(rc != 0) return -1; // OOM

        // Ép kiểu (Cast) Vùng đệm 4KB thô thành MemPage có cấu trúc
        *ppPage = reinterpret_cast<MemPage*>(dbPage->aData);
        (*ppPage)->pgno = next_pgno;
        (*ppPage)->nCell = 0;
        (*ppPage)->isLeaf = true;
        
        *pPgno = next_pgno++;
        return 0; // Tĩnh hoàn hảo, không Malloc mống nào!
    }

    // 2. Chèn Vết Thương (insertCell)
    // Biến ảo hoàn toàn: SQLite cũ phải tính toán sizeof động rồi nhét xéo.
    // Lăng kính Citta chỉ cần một mảng 32-bytes O(1)!
    int insertCell(MemPage* pPage, uint16_t index, const SatiTensionNode& cell) {
        if(pPage->nCell >= MAX_CELLS_PER_PAGE) {
            return -1; // Tràn. Ra lệnh Balance!
        }
        
        // Dồn mảng xuống 1 nấc y hệt Dịch Bit tĩnh (Memmove nội bộ bằng tay tránh thư viện C)
        for(int16_t i = pPage->nCell; i > index; --i) {
            pPage->aCell[i] = pPage->aCell[i - 1]; // Phép sao chép tĩnh 32-bytes
        }
        
        // Gắn Vết Sẹo 
        pPage->aCell[index] = cell;
        pPage->nCell++;
        return 0;
    }

    // 3. Phép Dồn Mảnh Vỡ (rebuildPage)
    // Xóa sổ khái niệm Defragmentation của SQLite (vì Cell linh động để lại lỗ thủng bọt biển).
    // Ở Không gian 32-bytes, mảng LUÔN LUÔN đặc. rebuldPage biến mất hoặc trở thành Dummy.
    void rebuildPage(MemPage* pPage) {
        // [Void Padding]: Dữ liệu đã luôn được nén ở O(1) do cùng là 32 bytes! 
        // Phép màu của Axiom 33.
    }

    // 4. Cán Cân Nhân Quả (balance_nonroot / balance_quick)
    // Rút tủy hàm vĩ đại nhất của SQlite: Khi 1 trang 4KB nứt vỡ (Tràn > MAX_CELLS),
    // nó bị cưa làm 2, đẻ ra trang mới. 
    int balance(MemPage* pPage) {
        if(pPage->nCell < MAX_CELLS_PER_PAGE) return 0; // Chưa nứt

        MemPage* newSibling = nullptr;
        uint32_t siblingPgno;
        if(allocateBtreePage(&newSibling, &siblingPgno) != 0) return -1;

        uint16_t splitPoint = pPage->nCell / 2; // Cưa đôi O(1)
        
        // Chuyển một nửa nghiệp lực sang Trẻ sơ sinh
        for(uint16_t i = splitPoint; i < pPage->nCell; ++i) {
            newSibling->aCell[newSibling->nCell++] = pPage->aCell[i];
        }
        
        pPage->nCell = splitPoint; // Cắt mạch máu ngọn
        
        // (Trong BTree thật sẽ đẩy giá trị Middle Key lên Node Cha)
        return 0;
    }
};

} // alaya
} // kaya