// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#pragma once

#ifndef KAYA_STRUCTS_HPP
#define KAYA_STRUCTS_HPP

#include "dharma/ssot_constants.hpp"
#include "dharma/ssot_karma_enums.hpp"
#include "dharma/ssot_karma_macros.hpp"

// ============================================================================
// ĐẠI TẠNG KINH VẬT LÝ (KAYA STRUCTS - SINGLE SOURCE OF TRUTH)
// ============================================================================
// AXIOM 16 & AXIOM 17: ZERO-BRANCHING & FLAT MEMORY LAYOUT.
// Mọi cơ quan cấu tạo nên Nhục Thể (Kaya) đều phải được đúc đặc bằng mảng tĩnh
// và gom chung vào một Tàng Kinh Các duy nhất để đạt Data Layout Decoupling
// tuyệt đối.

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 1: TẦNG KHÍ LỰC - PRANA (Khu vực Toán học Lõi O(1))]
// ----------------------------------------------------------------------------

// ieee 754-2008 half-precision float16
typedef uint16_t karma_fp16_t;

// google brain half-precision bfloat16
typedef struct {
  uint16_t bits;
} karma_bf16_t;

// Forward declarations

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
  struct karma_tensor **keys; // actual tensors in the set
};

// Đồ Thị Nghiệp Lực (Computation Graph)
struct karma_cgraph {
  int32_t size;
  int32_t n_nodes;
  int32_t n_leafs;

  struct karma_tensor *nodes[KARMA_MAX_NODES];
  struct karma_tensor *grads[KARMA_MAX_NODES];
  struct karma_tensor *grad_accs[KARMA_MAX_NODES];
  struct karma_tensor *leafs[KARMA_MAX_NODES];
  int32_t use_counts[KARMA_MAX_NODES];

  uint8_t order;
  uint64_t uid;
};

// Đối tượng Nghiệp lực (Memory Object Header)
struct karma_object {
  size_t offs;
  size_t size;
  struct karma_object *next;
  char padding[8];
};

// Lò Bát Quái - Không Gian Chứa Nghiệp (Context / Arena)
struct karma_context {
  size_t mem_size;
  void *mem_buffer;
  bool mem_buffer_owned;
  bool no_alloc;
  bool no_alloc_save;
  int32_t n_objects;

  struct karma_object *objects_begin;
  struct karma_object *objects_end;
};

// Các Struct Parameters cho Custom Map Ops
struct karma_map_custom1_op_params {
  void *fun;
  int32_t n_tasks;
  void *userdata;
};
struct karma_map_custom2_op_params {
  void *fun;
  int32_t n_tasks;
  void *userdata;
};
struct karma_map_custom3_op_params {
  void *fun;
  int32_t n_tasks;
  void *userdata;
};
struct karma_custom_op_params {
  void *fun;
  int32_t n_tasks;
  void *userdata;
};

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 3: BIJA - Hạt (B-Tree & Cache)]
// ----------------------------------------------------------------------------

// Lăng kính JSMN Parsing O(1)
struct jsmn_parser {
  uint32_t pos;
  uint32_t toknext;
  int32_t toksuper;
};

// Hạt giống Tâm Thức (32-bytes Memory Brick)
// Hợp nhất giữa B-Tree Payload và JSMN Token
struct SatiTensionNode {
  uint32_t key; // Trục thời gian / Lực căng (4 bytes)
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
  uint32_t pgno;       // Số thứ tự trang (Tọa độ EEPROM)
  uint8_t aData[4096]; // Dải tĩnh chứa mảnh Sẹo Lực Căng (PAGE_SIZE)
  bool isDirty;        // Cờ Vết thương rỉ máu
  uint16_t nRef;       // Bộ đếm niêm phong (Thay thế Mutex)
};

// Khung Xương Trang B-Tree (Nằm đè lên vùng aData của DbPage)
struct MemPage {
  uint32_t pgno;
  uint16_t nCell;             // Số hạt Sẹo trong trang
  SatiTensionNode aCell[127]; // (4096 / 32) - 1 = 127 Cells tĩnh
  uint32_t rightChild;        // Nhánh phải (nếu là Node nhánh)
  bool isLeaf;
};

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 4: PRANA - Khí (Cốt lõi Tensor)]
// ----------------------------------------------------------------------------
struct karma_init_params {
  size_t mem_size;  // bytes
  void *mem_buffer; // nếu NULL sẽ dùng memory map nội bộ
  bool no_alloc;    // cờ không cấp phát động
};

// --- THE DUAL-TYPE BARRIER ---
typedef uint8_t karma_compact_type_t; // Khiên chống băm nát enum karma_type
typedef uint8_t karma_compact_op_t;   // Khiên chống băm nát enum karma_op

// Ác Thần Đa Chiều (N-dimensional Tensor)
struct karma_tensor {
  karma_compact_type_t type;

  struct karma_backend_buffer *buffer;

  int64_t ne[4]; // KARMA_MAX_DIMS = 4
  size_t nb[4];  // stride in bytes

  karma_compact_op_t op;
  int32_t op_params[64 / sizeof(int32_t)]; // KARMA_MAX_OP_PARAMS = 64

  int32_t flags;

  struct karma_tensor *src[10]; // KARMA_MAX_SRC = 10

  struct karma_tensor *view_src;
  size_t view_offs;

  void *data;

  char name[64]; // KARMA_MAX_NAME = 64

  char padding[8];
};

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 2: TẦNG LỤC CĂN - INDRIYA (Khối thụ cảm Ngoại cảnh)]
// ----------------------------------------------------------------------------

// ==========================================================
// 2.1 CƠ QUAN THỊ GIÁC (CAKKHU - YOLO/RAYTRACING ORGANS)
// ==========================================================
// ============================================================================
// NỘI TẠNG 2: SSOT CAKKHU STRUCTS (THE YOLO & RAYTRACING ORGANS)
// ============================================================================
// AXIOM 16: ZERO-BRANCHING. Mọi cơ quan đều được đúc đặc bằng mảng tĩnh.
// Cấm Cấp phát động. Ép phẳng bộ nhớ thành các Khối Ma trận tuyến tính
// (One-Liner).

// --- 1. MÀNG CẢM BIẾN (IMAGE & BOUNDING BOX) ---
struct Rupa {
  int32_t w, h, c;
  int32_t *data;
};
struct Khandha {
  int32_t x, y, w, h;
};
struct Nimitta {
  Khandha bbox;
  int32_t classes;
  int32_t *prob;
  int32_t *mask;
  int32_t objectness;
  int32_t sort_class;
};

// --- 2. THUỘC TÍNH KÍCH HOẠT VÀ LỚP NƠ RON (NETWORK ENUMS) ---
// (Đã di dời sang karma_enums.hpp)

// --- 3. LÕI TÍNH TOÁN CỦA MẮT (THE NEURAL LAYER) ---
// Dhatu: Khối Trọng lượng và Không gian Toán tĩnh của từng Layer
struct Dhatu {
  Dhatu_Type type;
  Paccaya activation;

  // Tọa độ Không Gian (Ép phẳng)
  int32_t batch, h, w, c, out_h, out_w, out_c;
  int32_t n, max_boxes, classes, groups, size, stride, pad, padding, nweights,
      batch_normalize;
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
  int32_t n, batch, inputs, outputs, truths, notruth, h, w, c, max_boxes,
      classes;
  int32_t *seen;
  int32_t *t;
  Dhatu *layers;
  int32_t *output;
  int32_t *input;
  int32_t *workspace;
};

// --- 5. ĐỘNG CƠ RAYTRACING TRUY QUANG O(1) (RUPA TRACE) ---
struct cplane_t {
  int32_t normal[3]; // Vector Pháp tuyến (Chuẩn Q16.16)
  int32_t dist;      // Khoảng cách cắt trục
  int32_t type;      // Trục (0,1,2 = axial, 3 = nonaxial)
  int32_t signbits;  // signx + (signy<<1) + (signz<<2)
  int32_t pad[2];    // Đóng gói 32 byte Alignment (Lấp đầy Cache line)
};

struct trace_t {
  int32_t allsolid;   // 1 = Bị đè hoàn toàn, 0 = Khép hợp lệ
  int32_t startsolid; // 1 = Sinh ra đã bị đâm, 0 = Sinh ra ở Không gian trống
  int32_t fraction;   // Tỉ lệ Hoàn thành (Q16.16: 65536 = 1.0 = Không chạm gì)
  int32_t endpos[3];  // Tọa độ Điểm chết
  cplane_t plane;     // Mặt phẳng va đập
  int32_t surfaceFlags; // Bề mặt chất liệu
  int32_t contents;     // Chất chứa bên trong
  int32_t entityNum;    // Entity bị đâm (Chỉ số Mạn-đà-la)
};

// Trạm không gian làm việc của Raytracing (Trace Workspace)
struct traceWork_t {
  int32_t start[3], end[3], sphere_offset[3];
  int32_t size[2][3], bounds[2][3];
  int32_t sphere_use; // 0 = Cục, 1 = Hình Cầu Tròn (Q16.16)
  int32_t sphere_radius;
  trace_t trace; // Tích tụ Quả báo (Karma/Result) vào trong
};

// ==========================================================
// 2.2 CƠ QUAN THÍNH GIÁC (SROTA - WHISPER ORGANS)
// ==========================================================
// Forward declaration của Karma Tensor (Tuyệt đối không include chéo)

// ============================================================================
// NỘI TẠNG 1: SSOT SROTA STRUCTS (THE WHISPER ORGANS)
// ============================================================================
// AXIOM 16: ZERO-BRANCHING. Mọi cơ quan đều được đúc đặc bằng mảng tĩnh.
// Không Cấp phát động. Không Con trỏ hàm. Không Logic rẽ nhánh.

// --- BẢNG CONFIG (DHARMA & VIKALPA) ---
// Ép phẳng thành One-Liner Memory Bricks
struct srota_dharma {
  int32_t n_vocab = 51864, n_audio_ctx = 1500, n_audio_state = 384,
          n_audio_head = 6, n_audio_layer = 4, n_text_ctx = 448,
          n_text_state = 384, n_text_head = 6, n_text_layer = 4, n_mels = 80,
          ftype = 1, eps = 0;
};
struct srota_rakta {
  int32_t n_len, n_len_org, n_mel;
}; // Dữ liệu Mel được quản lý bởi Arena tĩnh
struct srota_vikalpa {
  int32_t n_mel, n_fft;
};

// --- BỘ NHỚ LÕI (THE TRANSFORMER LAYER) ---
// Canh lề thành Lưới Ma Trận (Tabular Grid) để thể hiện sự đặc khối của màng
// vật lý
struct srota_khandha {
  struct karma_tensor *attn_ln_0_w;
  struct karma_tensor *attn_ln_0_b;
  struct karma_tensor *attn_ln_1_w;
  struct karma_tensor *attn_ln_1_b;
  struct karma_tensor *attn_q_w;
  struct karma_tensor *attn_q_b;
  struct karma_tensor *attn_k_w;
  struct karma_tensor *attn_v_w;
  struct karma_tensor *attn_v_b;

  struct karma_tensor *mlp_ln_w;
  struct karma_tensor *mlp_ln_b;
  struct karma_tensor *mlp_0_w;
  struct karma_tensor *mlp_0_b;
  struct karma_tensor *mlp_1_w;
  struct karma_tensor *mlp_1_b;
};

// --- MẠNG NƠ RON HOÀN CHỈNH (THE YANTRA MODEL) ---
struct srota_yantra {
  int32_t type = 0; // MODEL_UNKNOWN
  srota_dharma hparams;
  srota_vikalpa filters;

  struct karma_tensor *e_pe;
  struct karma_tensor *e_conv_1_w;
  struct karma_tensor *e_conv_1_b;
  struct karma_tensor *e_conv_2_w;
  struct karma_tensor *e_conv_2_b;
  struct karma_tensor *e_ln_w;
  struct karma_tensor *e_ln_b;

  // Static array [AXIOM 17] Cấm cấp phát động, tối đa 32 Layers
  struct srota_khandha khandhas[32];
  int32_t n_loaded;
};

// --- BỘ ĐỆM & TRẠNG THÁI (CACHE & STATE) ---
struct srota_bardo {
  uint32_t head = 0, size = 0, n = 0;
  struct karma_tensor *k;
  struct karma_tensor *v;
  void *buffer = nullptr;
};

struct srota_pratitya {
  void *sched = nullptr;
  alignas(64) uint8_t meta_buffer[32768] = {0}; // Axiom 17 & Axiom 47
  size_t meta_size = 32768;                     // O(1) Size
};

// Trạng thái vận hành tại thời gian thực (Ép ngang các biến đồng loại)
struct srota_bhava {
  int64_t t_sample_us = 0, t_encode_us = 0, t_decode_us = 0;
  int64_t t_batchd_us = 0, t_prompt_us = 0, t_mel_us = 0;
  int32_t n_sample = 0, n_encode = 0;
  int32_t exp_n_audio_ctx = 0;

  srota_bardo bardo;
  srota_rakta mel;
  srota_pratitya pratitya_conv;
  srota_pratitya pratitya_encode;

  struct karma_tensor *embd_conv = nullptr;
  struct karma_tensor *embd_enc = nullptr;
};

// --- CẤU TRÚC TỔNG THỂ (THE ENTIRE ENGINE) ---
struct srota_samsara {
  int64_t t_load_us = 0;
  int64_t t_start_us = 0;

  srota_yantra model;
  srota_bhava *state = nullptr; // Chứa điểm nối tĩnh (Tension)
};

// --- CẤU TRÚC PHÂN MẢNH ĐÃ QUY TỤ (MIGRATED FRAGMENTS) ---
typedef void (*karma_to_float_t)(const void *KARMA_RESTRICT x,
                                 int32_t *KARMA_RESTRICT y, int64_t k);
typedef void (*karma_from_float_t)(const int32_t *KARMA_RESTRICT x,
                                   void *KARMA_RESTRICT y, int64_t k);

struct karma_type_traits {
  const char *type_name;
  int64_t blck_size;
  int64_t blck_size_interleave; // interleave elements in blocks
  size_t type_size;
  bool is_quantized;
  karma_to_float_t to_float;
  karma_from_float_t from_float_ref;
};

struct karma_threadpool_params {
  bool cpumask[KARMA_MAX_N_THREADS]; // mask of cpu cores (all-zeros means use
                                     // default affinity settings)
  int n_threads;                     // number of threads
  uint8_t prio;                      // thread priority
  uint32_t poll;   // polling level (0 - no polling, 100 - aggressive polling)
  bool strict_cpu; // strict cpu placement
  bool paused;     // start in paused state
};

// The compute plan for karma_graph_compute()
struct karma_cplan {
  size_t work_size;   // size of work buffer
  uint8_t *work_data; // work buffer
};

struct KammaTensionState {
  int32_t prev_gyro[3]; // XYZ_AXIS_COUNT = 3
  int32_t I_term[3];
};

#endif // KAYA_STRUCTS_HPP

// ☸️ SANKHĀRA NODE (HÀNH - KHỚP THẦN KINH)
// Nơi nghiệp lực (Math Operator) được gieo rắc.
typedef struct {
  uint32_t builtin_opcode; // Luân Hồi Code (Conv, Dense, v.v...)
  int32_t inputs[MAX_HETU_INPUTS];
  size_t num_inputs;
  int32_t outputs[MAX_PHALA_OUTPUTS];
  size_t num_outputs;
} sankhara_node_t;

// ☸️ VIÑÑĀṆA VESSEL (THỨC - VẬT CHỨA TENSOR)
// Trải qua thảm sát Semantic Death, Vikalpa giờ chỉ còn là Khối dữ liệu Vô ngã.
typedef struct {
  int32_t shape[6]; // Lục Đạo Luân Hồi (6 chiều tối đa)
  size_t num_dims;
  uint8_t type; // Bản thể Dữ liệu (FLOAT32, INT8)
  size_t arena_offset;
  size_t weights_bytes;
} vinnana_vessel_t;

#ifdef __cplusplus
extern "C" {
#endif

extern vinnana_vessel_t alaya_g_kamma_tensors[MAX_VIKALPA_TENSORS];
extern unsigned long alaya_g_num_tensors;

extern sankhara_node_t alaya_g_kamma_operators[MAX_SANKHARA_OPERATORS];
extern unsigned long alaya_g_num_operators;

#ifdef __cplusplus
}
#endif

#define g_kamma_tensors alaya_g_kamma_tensors
#define g_num_tensors alaya_g_num_tensors
#define g_kamma_operators alaya_g_kamma_operators
#define g_num_operators alaya_g_num_operators
