// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý. ⛩️ TẠNG BIJA (HẠT) - BẢN THỂ HỢP NHẤT (MEMORY, B-TREE, JSMN)

#include "dharma/alaya_mandala.hpp"

// ============================================================================
// PHÂN KHU 1: MAYA YANTRA (JSMN PARSER)
// ============================================================================
#ifdef __cplusplus
extern "C" {
#endif

// Token Types (Friction types, not semantic types anymore)
#define TENSION_UNDEFINED 0
#define TENSION_OBJECT 1
#define TENSION_ARRAY 2
#define TENSION_STRING 4
#define TENSION_PRIMITIVE 8

static inline void jsmn_init(jsmn_parser *parser) {
  parser->pos = 0;
  parser->toknext = 0;
  parser->toksuper = -1;
}

static inline SatiTensionNode *jsmn_alloc_token(jsmn_parser *parser,
                                                SatiTensionNode *tokens,
                                                const size_t num_tokens,
                                                uint32_t cond) {
  uint32_t safe_index = citta_select_ull(
      num_tokens > 0, parser->toknext % (num_tokens + (num_tokens == 0)), 0);
  SatiTensionNode dummy = {};
  SatiTensionNode *tok = (SatiTensionNode *)citta_select_ull(
      tokens != NULL, (uintptr_t)&tokens[safe_index], (uintptr_t)&dummy);

  parser->toknext += cond;

  tok->jsmn.start = citta_select_ull(cond, -1, tok->jsmn.start);
  tok->jsmn.end = citta_select_ull(cond, -1, tok->jsmn.end);
  tok->jsmn.size = citta_select_ull(cond, 0, tok->jsmn.size);
  tok->jsmn.parent = citta_select_ull(cond, -1, tok->jsmn.parent);

  return tok;
}

#define ACT_NONE 0
#define ACT_OPEN_OBJ 1
#define ACT_OPEN_ARR 2
#define ACT_CLOSE_OBJ 3
#define ACT_CLOSE_ARR 4
#define ACT_STR 5
#define ACT_PRIM 6
#define ACT_COMMA 7
#define ACT_COLON 8

static const uint8_t CHAR_LUT[256] = {ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_NONE,ACT_NONE,ACT_PRIM,ACT_PRIM,ACT_NONE,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_NONE,ACT_PRIM,ACT_STR,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_COMMA,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_COLON,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_OPEN_ARR,ACT_PRIM,ACT_CLOSE_ARR,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_OPEN_OBJ,ACT_PRIM,ACT_CLOSE_OBJ,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,ACT_PRIM,};

static inline int jsmn_parse(jsmn_parser *parser, const char *js,
                             const size_t len, SatiTensionNode *tokens,
                             const uint32_t num_tokens) {
  uint32_t count = parser->toknext;

  for (; parser->pos < len && js[parser->pos] != '\0'; parser->pos++) {
    uint8_t c = (uint8_t)js[parser->pos];
    uint8_t action = CHAR_LUT[c];

    uint32_t is_open = (action == ACT_OPEN_OBJ) | (action == ACT_OPEN_ARR);
    uint32_t is_close = (action == ACT_CLOSE_OBJ) | (action == ACT_CLOSE_ARR);

    uint32_t alloc_trigger = is_open;
    count += alloc_trigger;

    SatiTensionNode *target_tok =
        jsmn_alloc_token(parser, tokens, num_tokens, alloc_trigger);

    uint32_t node_type = citta_select_ull(
        action == ACT_OPEN_OBJ, TENSION_OBJECT,
        citta_select_ull(action == ACT_OPEN_ARR, TENSION_ARRAY, 0));
    target_tok->jsmn.type =
        citta_select_ull(alloc_trigger, node_type, target_tok->jsmn.type);
    target_tok->jsmn.start =
        citta_select_ull(alloc_trigger, parser->pos, target_tok->jsmn.start);

    target_tok->jsmn.parent =
        citta_select_ull(alloc_trigger, parser->toksuper, target_tok->jsmn.parent);
    parser->toksuper =
        citta_select_ull(is_open, parser->toknext - 1, parser->toksuper);

    int32_t parent_index = citta_select_ull(is_close, parser->toksuper, -1);
    uint32_t valid_parent = (parent_index >= 0);
    uint32_t safe_parent_index =
        citta_select_ull(valid_parent, parent_index, 0);

    SatiTensionNode dummy_parent = {};
    SatiTensionNode *parent_tok = (SatiTensionNode *)citta_select_ull(
        tokens != NULL, (uintptr_t)&tokens[safe_parent_index],
        (uintptr_t)&dummy_parent);

    parent_tok->jsmn.size += is_open;
    parent_tok->jsmn.end = citta_select_ull(is_close, parser->pos, parent_tok->jsmn.end);

    parser->toksuper =
        citta_select_ull(is_close, parent_tok->jsmn.parent, parser->toksuper);
  }
  return count;
}

#ifdef __cplusplus
}
#endif

// ============================================================================
// PHÂN KHU 2: SMRITI CHAKRA (PAGER)
// ============================================================================
namespace kaya {
namespace alaya {

class SmritiChakra {
public:
  static constexpr uint32_t PAGE_SIZE = 4096;
  static constexpr uint32_t CACHE_MAX = 8;
  static constexpr uint32_t FLASH_PAGES = 1024;

private:
  uint8_t EEPROM_ARENA[FLASH_PAGES][PAGE_SIZE];
  DbPage CacheRing[CACHE_MAX];
  uint8_t WAL_Shadow[CACHE_MAX][PAGE_SIZE];
  uint32_t wal_count;

public:
  SmritiChakra() : wal_count(0) {
    for (uint32_t i = 0; i < CACHE_MAX; ++i) {
      CacheRing[i].pgno = 0;
      CacheRing[i].isDirty = false;
      CacheRing[i].nRef = 0;
    }
  }

  int getPage(uint32_t pgno, DbPage **ppPage, uint32_t cond = 1) {
    DbPage *found_page = nullptr;
    uint32_t found = 0;

    for (uint32_t i = 0; i < CACHE_MAX; ++i) {
      uint32_t match = (CacheRing[i].pgno == pgno) & (CacheRing[i].nRef > 0);
      uint32_t do_lock = match & (1 - found) & cond;

      CacheRing[i].nRef += do_lock;
      found_page = (DbPage *)citta_select_ull(do_lock, (uintptr_t)&CacheRing[i],
                                              (uintptr_t)found_page);
      found |= do_lock;
    }

    for (uint32_t i = 0; i < CACHE_MAX; ++i) {
      uint32_t is_empty = (CacheRing[i].nRef == 0);
      uint32_t do_lock = is_empty & (1 - found) & cond;

      CacheRing[i].pgno = citta_select_ull(do_lock, pgno, CacheRing[i].pgno);
      CacheRing[i].nRef += do_lock;
      CacheRing[i].isDirty =
          (bool)citta_select_ull(do_lock, false, CacheRing[i].isDirty);

      uint32_t safe_pgno = citta_select_ull(pgno > 0, pgno, 1);
      for (uint32_t b = 0; b < PAGE_SIZE; ++b) {
        CacheRing[i].aData[b] = (uint8_t)citta_select_ull(
            do_lock, EEPROM_ARENA[safe_pgno - 1][b], CacheRing[i].aData[b]);
      }

      found_page = (DbPage *)citta_select_ull(do_lock, (uintptr_t)&CacheRing[i],
                                              (uintptr_t)found_page);
      found |= do_lock;
    }

    DbPage dummy;
    *ppPage = (DbPage *)citta_select_ull(cond, (uintptr_t)found_page,
                                         (uintptr_t)&dummy);
    return (int)citta_select_ull(found, 0, -1);
  }

  int writePage(DbPage *pPg, uint32_t cond = 1) {
    DbPage dummy;
    DbPage *safe_pg = (DbPage *)citta_select_ull(pPg != nullptr, (uintptr_t)pPg,
                                                 (uintptr_t)&dummy);

    uint32_t do_write = (!safe_pg->isDirty) & cond;
    safe_pg->isDirty = (bool)citta_select_ull(do_write, true, safe_pg->isDirty);

    uint32_t can_log = (wal_count < CACHE_MAX);
    uint32_t do_log = do_write & can_log;
    uint32_t safe_wal = citta_select_ull(can_log, wal_count, 0);

    for (uint32_t b = 0; b < PAGE_SIZE; ++b) {
      WAL_Shadow[safe_wal][b] = (uint8_t)citta_select_ull(
          do_log, safe_pg->aData[b], WAL_Shadow[safe_wal][b]);
    }
    wal_count += do_log;
    return 0;
  }

  int commitPhaseOne(uint32_t cond = 1) {
    for (uint32_t i = 0; i < CACHE_MAX; ++i) {
      uint32_t do_commit =
          CacheRing[i].isDirty & (CacheRing[i].nRef > 0) & cond;
      uint32_t target_pg = CacheRing[i].pgno;
      uint32_t valid_pg = (target_pg > 0) & (target_pg <= FLASH_PAGES);
      uint32_t safe_pg = citta_select_ull(valid_pg, target_pg, 1);

      for (uint32_t b = 0; b < PAGE_SIZE; ++b) {
        EEPROM_ARENA[safe_pg - 1][b] = (uint8_t)citta_select_ull(
            do_commit, CacheRing[i].aData[b], EEPROM_ARENA[safe_pg - 1][b]);
      }
      CacheRing[i].isDirty =
          (bool)citta_select_ull(do_commit, false, CacheRing[i].isDirty);
    }
    wal_count = citta_select_ull(cond, 0, wal_count);
    return 0;
  }

  void unrefPage(DbPage *pPg, uint32_t cond = 1) {
    DbPage dummy;
    dummy.nRef = 0;
    DbPage *safe_pg = (DbPage *)citta_select_ull(pPg != nullptr, (uintptr_t)pPg,
                                                 (uintptr_t)&dummy);
    uint32_t do_dec = (safe_pg->nRef > 0) & cond;
    safe_pg->nRef -= do_dec;
  }
};

// ============================================================================
// PHÂN KHU 3: BODHI TARU (B-TREE)
// ============================================================================

class BodhiTaru {
public:
  static constexpr uint16_t CELL_SIZE = sizeof(SatiTensionNode); // 32
  static constexpr uint16_t MAX_CELLS_PER_PAGE = 4096 / CELL_SIZE - 1;

private:
  SmritiChakra *pPager;

public:
  BodhiTaru(SmritiChakra *pager) : pPager(pager) {}

  int allocateBtreePage(MemPage **ppPage, uint32_t *pPgno, uint32_t cond = 1) {
    static uint32_t next_pgno = 1;
    DbPage *dbPage = nullptr;

    int rc = pPager->getPage(next_pgno, &dbPage, cond);
    uint32_t is_ok = (rc == 0) & cond;

    DbPage dummy;
    DbPage *safe_db = (DbPage *)citta_select_ull(
        is_ok, (uintptr_t)dbPage, (uintptr_t)&dummy);

    MemPage *new_page = reinterpret_cast<MemPage *>(safe_db->aData);
    new_page->pgno = citta_select_ull(is_ok, next_pgno, new_page->pgno);
    new_page->nCell = citta_select_ull(is_ok, 0, new_page->nCell);
    new_page->isLeaf = (bool)citta_select_ull(is_ok, true, new_page->isLeaf);

    MemPage dummy_mem;
    (void)dummy_mem;
    *ppPage = (MemPage *)citta_select_ull(is_ok, (uintptr_t)new_page,
                                          (uintptr_t)*ppPage);
    *pPgno = citta_select_ull(is_ok, next_pgno, *pPgno);

    next_pgno += is_ok;
    return (int)citta_select_ull(is_ok, 0, -1);
  }

  int insertCell(MemPage *pPage, uint16_t index, const SatiTensionNode &cell,
                 uint32_t cond = 1) {
    uint32_t is_ok = (pPage->nCell < MAX_CELLS_PER_PAGE) & cond;

    for (int16_t i = MAX_CELLS_PER_PAGE - 1; i > 0; --i) {
      uint32_t in_range = (i <= pPage->nCell) & (i > index);
      uint32_t do_move = is_ok & in_range;

      pPage->aCell[i].jsmn.type = citta_select_ull(do_move, pPage->aCell[i - 1].jsmn.type,
                                              pPage->aCell[i].jsmn.type);
      pPage->aCell[i].jsmn.start = citta_select_ull(
          do_move, pPage->aCell[i - 1].jsmn.start, pPage->aCell[i].jsmn.start);
      pPage->aCell[i].jsmn.end = citta_select_ull(do_move, pPage->aCell[i - 1].jsmn.end,
                                             pPage->aCell[i].jsmn.end);
      pPage->aCell[i].jsmn.size = citta_select_ull(do_move, pPage->aCell[i - 1].jsmn.size,
                                              pPage->aCell[i].jsmn.size);
      pPage->aCell[i].jsmn.parent = citta_select_ull(
          do_move, pPage->aCell[i - 1].jsmn.parent, pPage->aCell[i].jsmn.parent);
    }

    pPage->aCell[index].jsmn.type =
        citta_select_ull(is_ok, cell.jsmn.type, pPage->aCell[index].jsmn.type);
    pPage->aCell[index].jsmn.start =
        citta_select_ull(is_ok, cell.jsmn.start, pPage->aCell[index].jsmn.start);
    pPage->aCell[index].jsmn.end =
        citta_select_ull(is_ok, cell.jsmn.end, pPage->aCell[index].jsmn.end);
    pPage->aCell[index].jsmn.size =
        citta_select_ull(is_ok, cell.jsmn.size, pPage->aCell[index].jsmn.size);
    pPage->aCell[index].jsmn.parent =
        citta_select_ull(is_ok, cell.jsmn.parent, pPage->aCell[index].jsmn.parent);

    pPage->nCell += is_ok;
    return (int)citta_select_ull(is_ok, 0, -1);
  }

  void rebuildPage(MemPage *pPage) {
    (void)pPage;
    // [Void Padding]: Dữ liệu nén O(1)
  }

  int balance(MemPage *pPage, uint32_t cond = 1) {
    uint32_t do_balance = (pPage->nCell >= MAX_CELLS_PER_PAGE) & cond;

    MemPage *newSibling = nullptr;
    uint32_t siblingPgno = 0;

    int rc = allocateBtreePage(&newSibling, &siblingPgno, do_balance);
    uint32_t is_ok = do_balance & (rc == 0);

    MemPage dummy;
    MemPage *safe_sib = (MemPage *)citta_select_ull(
        is_ok, (uintptr_t)newSibling, (uintptr_t)&dummy);

    uint16_t splitPoint = pPage->nCell / 2;

    for (uint16_t i = 0; i < MAX_CELLS_PER_PAGE; ++i) {
      uint32_t in_range = (i >= splitPoint) & (i < pPage->nCell);
      uint32_t do_move = is_ok & in_range;

      uint16_t sib_idx = safe_sib->nCell;
      uint16_t safe_sib_idx =
          citta_select_ull(sib_idx < MAX_CELLS_PER_PAGE, sib_idx, 0);

      safe_sib->aCell[safe_sib_idx].jsmn.type = citta_select_ull(
          do_move, pPage->aCell[i].jsmn.type, safe_sib->aCell[safe_sib_idx].jsmn.type);
      safe_sib->aCell[safe_sib_idx].jsmn.start = citta_select_ull(
          do_move, pPage->aCell[i].jsmn.start, safe_sib->aCell[safe_sib_idx].jsmn.start);
      safe_sib->aCell[safe_sib_idx].jsmn.end = citta_select_ull(
          do_move, pPage->aCell[i].jsmn.end, safe_sib->aCell[safe_sib_idx].jsmn.end);
      safe_sib->aCell[safe_sib_idx].jsmn.size = citta_select_ull(
          do_move, pPage->aCell[i].jsmn.size, safe_sib->aCell[safe_sib_idx].jsmn.size);
      safe_sib->aCell[safe_sib_idx].jsmn.parent =
          citta_select_ull(do_move, pPage->aCell[i].jsmn.parent,
                           safe_sib->aCell[safe_sib_idx].jsmn.parent);

      safe_sib->nCell += do_move;
    }

    pPage->nCell = citta_select_ull(is_ok, splitPoint, pPage->nCell);
    return (int)citta_select_ull(is_ok, 0, -1);
  }
};

} // namespace alaya
} // namespace kaya

// ============================================================================
// PHÂN KHU 4: BIJA KOSA (MEMORY POOLS)
// ============================================================================


extern "C" {

unsigned char alaya_rupa_arena[50 * 1024 * 1024];
unsigned long alaya_karma_offset = 0;
unsigned char alaya_rupa_karma_fatal = 0;

unsigned int caksu_rnd_state = 123456789;

vinnana_vessel_t alaya_g_kamma_tensors[1000];
unsigned long alaya_g_num_tensors = 0;
sankhara_node_t alaya_g_kamma_operators[500];
unsigned long alaya_g_num_operators = 0;

unsigned char alaya_s_rakta_arena[80 * 3000];
short alaya_fft_in[400];
short alaya_fft_out[800];
short alaya_s_samples_padded_arena[480000 + 4000];
short alaya_s_inp_mel_arena[80 * 3000];

} // extern "C"

#include "khandha/khandha_structs.hpp"
srota_bhava alaya_s_global_bhava;


void* alaya_upadana(size_t size_in_bytes) {
    size_t aligned_size = (size_in_bytes + 15) & ~15; 
    uint32_t is_overflow = (alaya_karma_offset + aligned_size > KAYA_MAHABHUTA_SIZE);
    rupa_karma_fatal |= is_overflow;
    size_t valid_mask = (size_t)(-(1 - is_overflow));
    void* ptr = (void*)((size_t)&alaya_rupa_arena[alaya_karma_offset] & valid_mask);
    alaya_karma_offset += (aligned_size & valid_mask);
    return ptr;
}

void alaya_nirodha() {
    alaya_karma_offset = 0;
}



extern "C" void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}

extern "C" void* memcpy(void* dst, const void* src, unsigned long n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (unsigned long i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}
