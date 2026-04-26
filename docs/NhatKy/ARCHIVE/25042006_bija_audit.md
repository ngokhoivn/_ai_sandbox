# BÁO CÁO THẨM ĐỊNH (AUDIT LOG): SỰ KIỆN LỘT VỎ BIJA (25/04/2006)

Sau khi Tạng BIJA được ép phẳng từ các file `.hpp` ẩn danh thành một khối thực thi tĩnh `kaya_alaya_bija.cpp`, Máy chém Naraka đã phát hiện 17 vi phạm cốt lõi. Để **tuyệt đối tránh ảo giác LLM**, toàn bộ mã nguồn gây án được đổ trực tiếp vào đây để làm bằng chứng vật lý.

## 1. VI PHẠM AXIOM 51 (INV-A51-001) TRONG MAYA YANTRA (JSMN)
Khu vực này cố tình dùng phép nhân Logic `(bool) * integer` để né lệnh `if` nhưng vi phạm quy chuẩn Toán học Tĩnh.

```cpp
// Dòng 74: (action == ...) là biểu thức logic, cấm nhân trực tiếp
uint32_t node_type = (action == ACT_OPEN_OBJ) * TENSION_OBJECT + (action == ACT_OPEN_ARR) * TENSION_ARRAY;

// Dòng 79: Phải dùng citta_select()
parser->toksuper = (parser->toknext - 1) * is_open + parser->toksuper * (1 - is_open);

// Dòng 81:
int32_t parent_index = parser->toksuper * is_close + (-1) * (1 - is_close);

// Dòng 87:
parent_tok->end = parser->pos * is_close + parent_tok->end * (1 - is_close);

// Dòng 89:
parser->toksuper = parent_tok->parent * is_close + parser->toksuper * (1 - is_close);
```
**Hướng giải phẫu:** Bắt buộc phải thay thế toàn bộ bằng `citta_select(is_open, true_val, false_val)` từ thư viện Toán Tĩnh Q16.

---

## 2. VI PHẠM ZERO-BRANCHING (INV-CORE-108) TRONG SMRITI CHAKRA
Khu vực này vẫn giữ nguyên cấu trúc lặp và rẽ nhánh truyền thống của SQLite Pager, đi ngược lại lý tưởng O(1) Tensegrity.

```cpp
// Dòng 126: Lệnh if rẽ nhánh trong vòng lặp tìm Cache Hit
for(uint32_t i = 0; i < CACHE_MAX; ++i) {
    if(CacheRing[i].pgno == pgno && CacheRing[i].nRef > 0) { // VI PHẠM
        CacheRing[i].nRef++;
        *ppPage = &CacheRing[i];
        return 0;
    }
}

// Dòng 134: Lệnh if rẽ nhánh tìm Cache Miss (Slot trống)
for(uint32_t i = 0; i < CACHE_MAX; ++i) {
    if(CacheRing[i].nRef == 0) { // VI PHẠM
        CacheRing[i].pgno = pgno;
        CacheRing[i].nRef = 1;
        CacheRing[i].isDirty = false;
        
        for(uint32_t b = 0; b < PAGE_SIZE; ++b){
            CacheRing[i].aData[b] = EEPROM_ARENA[pgno - 1][b];
        }
        *ppPage = &CacheRing[i];
        return 0;
    }
}

// Dòng 151: Kiểm tra Dirty Page rẽ nhánh
if (!pPg->isDirty) { // VI PHẠM
    pPg->isDirty = true;
    if(wal_count < CACHE_MAX) { // VI PHẠM
        for(uint32_t b = 0; b < PAGE_SIZE; ++b){
            WAL_Shadow[wal_count][b] = pPg->aData[b];
        }
        wal_count++;
    }
}

// Dòng 165: Duyệt mảng commit có rẽ nhánh
for(uint32_t i = 0; i < CACHE_MAX; ++i) {
    if(CacheRing[i].isDirty && CacheRing[i].nRef > 0) { // VI PHẠM
        uint32_t target_pg = CacheRing[i].pgno;
        for(uint32_t b = 0; b < PAGE_SIZE; ++b){
            EEPROM_ARENA[target_pg - 1][b] = CacheRing[i].aData[b];
        }
        CacheRing[i].isDirty = false;
    }
}

// Dòng 178: Giải phóng Ref rẽ nhánh
if(pPg && pPg->nRef > 0) { // VI PHẠM
    pPg->nRef--;
}
```
**Hướng giải phẫu:** Thuật toán duyệt Pager bắt buộc phải quét TẤT CẢ các slot, và dùng mặt nạ logic (masking) để chỉ lưu đè dữ liệu lên con trỏ đích nếu slot hợp lệ, KHÔNG ĐƯỢC return sớm (Zero-Branching LRU).

---

## 3. VI PHẠM ZERO-BRANCHING (INV-CORE-108) TRONG BODHI TARU
Bộ phân mảnh B-Tree sử dụng lệnh if/else để tránh tràn trang.

```cpp
// Dòng 205: Check lỗi từ Pager
int rc = pPager->getPage(next_pgno, &dbPage);
if(rc != 0) return -1; // VI PHẠM

// Dòng 217: Check tràn Cell
if(pPage->nCell >= MAX_CELLS_PER_PAGE) { // VI PHẠM
    return -1; 
}

// Dòng 235: Balance check
if(pPage->nCell < MAX_CELLS_PER_PAGE) return 0; // VI PHẠM

// Dòng 239: Check lỗi Allocate đệ quy
if(allocateBtreePage(&newSibling, &siblingPgno) != 0) return -1; // VI PHẠM
```
**Hướng giải phẫu:** B-Tree tĩnh không có khái niệm lỗi Allocation (vì bộ nhớ đã đóng khung tĩnh). Thuật toán Split Node phải biến thành một phép nội suy tĩnh, chia đều data ra làm 2 mảng thông qua Matrix Indexing. 

---
**Kết luận:** Ta sẽ sử dụng toàn bộ kiến thức về Fixed-point Bitwise & Citta Select để mài mòn hoàn toàn 17 vết nứt này. Mọi lệnh If/Else sẽ trở thành Array Indexing và Toán tử Masking O(1)!
