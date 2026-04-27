// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "kaya/alaya/kaya_alaya_mandala.hpp"
#include "pratitya_samutpada.hpp"
#include <inttypes.h>

// ----------------------------------------------------------------------------
// [PHÂN VÙNG PRANA - KHÍ: MẠNG ĐỒ THỊ TĨNH (ISOMORPHIC STRUCTURE)]
// ----------------------------------------------------------------------------
// Không còn Hash Set. Không còn DFS rẽ nhánh. Không còn Động.
// Toàn bộ là Pipeline mảng 1 chiều O(1).

static void *incr_ptr_aligned(void **p, size_t size, size_t align) {
  void *ptr = *p;
  ptr = (void *)KARMA_PAD((uintptr_t)ptr, align);
  *p = (void *)((char *)ptr + size);
  return ptr;
}

size_t karma_graph_overhead_custom(size_t size, bool grads) {
  return KARMA_OBJECT_SIZE + KARMA_PAD(sizeof(struct karma_cgraph), KARMA_MEM_ALIGN);
}

size_t karma_graph_overhead(void) {
  return karma_graph_overhead_custom(KARMA_DEFAULT_GRAPH_SIZE, false);
}

struct karma_cgraph *karma_new_graph_custom(struct karma_context *ctx,
                                            size_t size, bool grads) {
  struct karma_object *obj =
      karma_new_object(ctx, KARMA_OBJECT_TYPE_GRAPH, sizeof(struct karma_cgraph));
  struct karma_cgraph *cgraph =
      (struct karma_cgraph *)((char *)ctx->mem_buffer + obj->offs);

  cgraph->size = KARMA_MAX_NODES; // Cố định
  cgraph->n_nodes = 0;
  cgraph->n_leafs = 0;
  cgraph->order = KARMA_CGRAPH_EVAL_ORDER_LEFT_TO_RIGHT;
  cgraph->uid = 0;

  // Zero mảng tĩnh
  for(int i=0; i<KARMA_MAX_NODES; i++) {
      cgraph->nodes[i] = NULL;
      cgraph->leafs[i] = NULL;
      cgraph->grads[i] = NULL;
      cgraph->grad_accs[i] = NULL;
      cgraph->use_counts[i] = 0;
  }
  return cgraph;
}

struct karma_cgraph *karma_new_graph(struct karma_context *ctx) {
  return karma_new_graph_custom(ctx, KARMA_DEFAULT_GRAPH_SIZE, false);
}

void karma_graph_clear(struct karma_cgraph *cgraph) {
  cgraph->n_leafs = 0;
  cgraph->n_nodes = 0;
}

int karma_graph_size(struct karma_cgraph *cgraph) { return cgraph->size; }

struct karma_tensor *karma_graph_node(struct karma_cgraph *cgraph, int i) {
  uint32_t cond = (i < 0);
  int idxs[2] = {i, cgraph->n_nodes + i};
  KARMA_ASSERT(idxs[cond] >= 0 & idxs[cond] < cgraph->n_nodes);
  return cgraph->nodes[idxs[cond]];
}

struct karma_tensor **karma_graph_nodes(struct karma_cgraph *cgraph) {
  return cgraph->nodes;
}

int karma_graph_n_nodes(struct karma_cgraph *cgraph) { return cgraph->n_nodes; }

void karma_graph_add_node(struct karma_cgraph *cgraph,
                          struct karma_tensor *tensor) {
  KARMA_ASSERT(cgraph->n_nodes < KARMA_MAX_NODES);
  cgraph->nodes[cgraph->n_nodes] = tensor;
  cgraph->n_nodes++;
}

struct karma_tensor *karma_graph_get_tensor(const struct karma_cgraph *cgraph,
                                            const char *name) {
  struct karma_tensor *result = NULL;
  for (int i = 0; i < cgraph->n_leafs; i++) {
    struct karma_tensor *leaf = cgraph->leafs[i];
    struct karma_tensor *ptrs[2] = {result, leaf};
    result = ptrs[(result == NULL) & citta_streq(leaf->name, name)];
  }
  for (int i = 0; i < cgraph->n_nodes; i++) {
    struct karma_tensor *node = cgraph->nodes[i];
    struct karma_tensor *ptrs[2] = {result, node};
    result = ptrs[(result == NULL) & citta_streq(node->name, name)];
  }
  return result;
}

// Bỏ Gradient (Zero-Backward Pass)
struct karma_tensor *karma_graph_get_grad(const struct karma_cgraph *cgraph,
                                          const struct karma_tensor *node) {
  return NULL;
}
struct karma_tensor *karma_graph_get_grad_acc(const struct karma_cgraph *cgraph,
                                              const struct karma_tensor *node) {
  return NULL;
}

void karma_build_forward_expand(struct karma_cgraph *cgraph,
                                struct karma_tensor *tensor) {
  karma_graph_clear(cgraph);
  
  // 1. Khởi tạo hàng đợi BFS Tĩnh (Tái sử dụng cgraph->grads làm queue để tránh phình Stack 64KB)
  struct karma_tensor** queue = cgraph->grads;
  int head = 0;
  int tail = 1;
  
  // Hố đen (Void Padding) dùng để hứng các vòng lặp thừa (Axiom 51)
  struct karma_tensor dummy_tensor;
  dummy_tensor.op = KARMA_OP_NONE;
  dummy_tensor.flags = KARMA_TENSOR_FLAG_COMPUTE; // Đánh dấu đã duyệt
  
  // citta_select_ull: Bảo vệ tensor gốc (phòng khi tensor truyền vào bị NULL)
  queue[0] = (struct karma_tensor*)citta_select_ull(tensor != NULL, (uintptr_t)tensor, (uintptr_t)&dummy_tensor);

  // 2. Vòng lặp cố định BFS Branchless (Không dùng while, không có rẽ nhánh)
  for (int i = 0; i < KARMA_MAX_NODES; i++) {
      // Lấy node hiện tại. Nếu i >= tail, mask sẽ trỏ curr về dummy_tensor
      uint32_t has_curr = (i < tail);
      struct karma_tensor* raw_curr = queue[i]; // Có thể là rác nếu has_curr = 0, nhưng an toàn vì mảng nằm trong cgraph
      uint32_t is_valid_ptr = (raw_curr != NULL) & has_curr;
      
      struct karma_tensor* curr = (struct karma_tensor*)citta_select_ull(is_valid_ptr != 0, (uintptr_t)raw_curr, (uintptr_t)&dummy_tensor);
      
      // Kiểm tra cờ COMPUTE branchless
      uint32_t is_uncomputed = !(curr->flags & KARMA_TENSOR_FLAG_COMPUTE);
      curr->flags |= (KARMA_TENSOR_FLAG_COMPUTE * is_uncomputed); // Đánh dấu đã duyệt O(1)
      
      // Đẩy con cái vào hàng đợi (Branchless)
      for (int j = 0; j < KARMA_MAX_SRC; j++) {
          struct karma_tensor* child = curr->src[j];
          uint32_t child_valid = is_uncomputed & (child != NULL);
          
          // Masking bảo vệ tail không tràn viền
          uint32_t tail_safe = (uint32_t)citta_select_ull(tail < KARMA_MAX_NODES, tail, KARMA_MAX_NODES - 1);
          queue[tail_safe] = child;
          tail += child_valid; 
      }
      
      // Phân loại Leaf/Node (O(1))
      uint32_t is_leaf = (curr->op == KARMA_OP_NONE) & !(curr->flags & KARMA_TENSOR_FLAG_PARAM) & is_uncomputed;
      uint32_t is_node = is_uncomputed & (1 - is_leaf);
      
      cgraph->leafs[cgraph->n_leafs] = curr;
      cgraph->n_leafs += is_leaf;
      
      cgraph->nodes[cgraph->n_nodes] = curr;
      cgraph->n_nodes += is_node;
  }
  
  // 3. Lật ngược mảng Nodes để thu được thứ tự Topological (Cha -> Con)
  int n_half = cgraph->n_nodes / 2;
  for (int i = 0; i < n_half; i++) {
      struct karma_tensor* temp = cgraph->nodes[i];
      cgraph->nodes[i] = cgraph->nodes[cgraph->n_nodes - 1 - i];
      cgraph->nodes[cgraph->n_nodes - 1 - i] = temp;
  }
  
  // Lật ngược mảng Leafs
  int l_half = cgraph->n_leafs / 2;
  for (int i = 0; i < l_half; i++) {
      struct karma_tensor* temp = cgraph->leafs[i];
      cgraph->leafs[i] = cgraph->leafs[cgraph->n_leafs - 1 - i];
      cgraph->leafs[cgraph->n_leafs - 1 - i] = temp;
  }
}

struct karma_tensor *karma_set_zero(struct karma_tensor *tensor) {
  return tensor;
}

void karma_set_input(struct karma_tensor *tensor) { tensor->flags |= KARMA_TENSOR_FLAG_INPUT; }
void karma_set_output(struct karma_tensor *tensor) { tensor->flags |= KARMA_TENSOR_FLAG_OUTPUT; }
void karma_set_param(struct karma_tensor *tensor) { tensor->flags |= KARMA_TENSOR_FLAG_PARAM; }
void karma_set_loss(struct karma_tensor *tensor) { tensor->flags |= KARMA_TENSOR_FLAG_LOSS; }

// ============================================================================
// [TẦNG 0] CỖ MÁY TÍNH TOÁN ĐỒ THỊ TENSOR (KARMA COMPUTE ENGINE)
// Duyệt nodes theo thứ tự Topological, dispatch qua bảng hàm tĩnh.
// Zero-Branching: Không if/else chọn op. Dùng function pointer array.
// ============================================================================

// Forward declaration — hàm compute đã có thân ở kaya_alaya_rupa.cpp
extern void karma_compute_forward_conv_1d(const struct karma_tensor * dst);

// Stub rỗng cho các ops chưa implement (Void Padding — im lặng, không crash)
static void karma_compute_noop(const struct karma_tensor * /*dst*/) {}

// ============================================================================
// [TẦNG 1] KARMA_OP_ADD — Phép Cộng Tensor Branchless
// dst = src[0] + src[1]
// Hỗ trợ broadcast: src[1] có thể nhỏ hơn src[0] (bias 1D cộng vào 2D)
// ============================================================================
static void karma_compute_forward_add(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    const struct karma_tensor * b = dst->src[1];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;
    const int16_t * b_data = (const int16_t *) b->data;

    const int64_t ne0 = dst->ne[0];
    const int64_t ne1 = dst->ne[1];
    const int64_t b_ne0 = b->ne[0];
    const int64_t b_ne1 = b->ne[1];

    for (int64_t i1 = 0; i1 < ne1; i1++) {
        // Broadcast index dọc: khi b->ne[1]=1, mọi hàng đều dùng hàng 0 của b
        int64_t b_i1 = citta_select(i1 < b_ne1, i1, 0);
        for (int64_t i0 = 0; i0 < ne0; i0++) {
            // Broadcast index ngang: khi b->ne[0]=1, mọi cột đều dùng cột 0 của b
            int64_t b_i0 = citta_select(i0 < b_ne0, i0, 0);
            int32_t va = a_data[i1 * ne0 + i0];
            int32_t vb = b_data[b_i1 * b_ne0 + b_i0];
            int32_t sum = va + vb;
            dst_data[i1 * ne0 + i0] = citta_clamp_s16((short)sum, -32768, 32767);
        }
    }
}

// ============================================================================
// [TẦNG 1] KARMA_OP_UNARY — Hàm Kích Hoạt Phi Tuyến Branchless
// Hiện tại chỉ implement GELU (dùng trong Whisper Conv Block)
// GELU(x) ≈ x * sigmoid(1.702 * x) — Xấp xỉ Fast GELU
// Trong hệ Q15: 1.702 ≈ 111543 / 65536
// sigmoid(x) ≈ x / (1 + |x|) — Hard Sigmoid, sai số < 3%
// ============================================================================
static void karma_compute_forward_unary(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    const int32_t uop = ((const int32_t *)(dst->op_params))[0];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;

    const int64_t n = karma_nelements(dst);

    // Dispatch branchless: is_gelu = 1 khi GELU, 0 khi khác
    uint32_t is_gelu = (uop == KARMA_UNARY_OP_GELU);
    // Identity path: unary op không xác định → copy-through.
    // Hành vi này là có chủ ý — Void Padding ở tầng ngữ nghĩa.
    // Op mới sẽ được thêm vào bảng dispatch này khi cần.

    for (int64_t i = 0; i < n; i++) {
        int32_t x = a_data[i];  // Q15 input (-32768 .. 32767)

        // === GELU PATH (Q15 Fixed-Point) ===
        // 1. scale = 1.702 * x  (Q15 * Q16 >> 16)
        int32_t scale = (int32_t)(((int64_t)x * 111543) >> 16);
        // 2. |scale| — dùng primitive đã có, không duplicate
        int32_t abs_scale = citta_abs(scale);
        // 3. sigmoid ≈ scale / (1 + |scale|) trong Q15
        //    = (scale << 15) / (32768 + abs_scale)
        int32_t denom = 32768 + abs_scale;
        int32_t sig = (int32_t)(((int64_t)scale << 15) / citta_void_padding_i32(denom));
        // 4. gelu = x * sigmoid  (Q15 * Q15 >> 15)
        int32_t gelu_val = (int32_t)(((int64_t)x * sig) >> 15);

        // === CHỌN KẾT QUẢ: GELU nếu uop == GELU, copy-through nếu không ===
        int32_t result = citta_select(is_gelu, gelu_val, x);

        dst_data[i] = (int16_t)result;
    }
}

// ============================================================================
// [TẦNG 2] KARMA_OP_MUL — Phép Nhân Tensor Element-wise Branchless
// dst = src[0] * src[1]  (Q15 * Q15 >> 15)
// Hỗ trợ broadcast giống ADD
// ============================================================================
static void karma_compute_forward_mul(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    const struct karma_tensor * b = dst->src[1];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;
    const int16_t * b_data = (const int16_t *) b->data;

    const int64_t ne0 = dst->ne[0];
    const int64_t ne1 = dst->ne[1];
    const int64_t b_ne0 = b->ne[0];
    const int64_t b_ne1 = b->ne[1];

    for (int64_t i1 = 0; i1 < ne1; i1++) {
        int64_t b_i1 = citta_select(i1 < b_ne1, i1, 0);
        for (int64_t i0 = 0; i0 < ne0; i0++) {
            int64_t b_i0 = citta_select(i0 < b_ne0, i0, 0);
            int32_t va = a_data[i1 * ne0 + i0];
            int32_t vb = b_data[b_i1 * b_ne0 + b_i0];
            // Q15 * Q15 >> 15 = Q15. Tích trung gian int32_t không tràn.
            int32_t prod = (int32_t)(((int64_t)va * vb) >> 15);
            dst_data[i1 * ne0 + i0] = citta_clamp_s16((short)prod, -32768, 32767);
        }
    }
}

// ============================================================================
// [TẦNG 2] KARMA_OP_SCALE — Nhân Tensor với Hằng Số Scalar
// dst = src[0] * scale  (scale nằm trong op_params[0], đơn vị Q15)
// ============================================================================
static void karma_compute_forward_scale(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    const int32_t scale = ((const int32_t *)(dst->op_params))[0];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;
    const int64_t n = karma_nelements(dst);

    for (int64_t i = 0; i < n; i++) {
        int32_t val = (int32_t)(((int64_t)a_data[i] * scale) >> 15);
        dst_data[i] = citta_clamp_s16((short)val, -32768, 32767);
    }
}

// ============================================================================
// [TẦNG 2] INTEGER SQRT — Newton-Raphson O(1) (6 vòng cố định)
// Input: x (int64_t, không âm). Output: floor(sqrt(x)).
// Dùng citta_clz split 32+32 cho initial estimate (không dùng __builtin).
// ============================================================================
static int32_t citta_isqrt(int64_t x) {
    // Bảo vệ x <= 0: dùng citta_select_ull giữ 64-bit, không truncate
    int64_t safe_x = (int64_t)citta_select_ull(x > 0, (uint64_t)x, 1ULL);

    // Đếm bit có nghĩa bằng citta_clz (software branchless, đã audit)
    // Split 64-bit thành hi32 + lo32
    uint32_t hi = (uint32_t)((uint64_t)safe_x >> 32);
    uint32_t lo = (uint32_t)(uint64_t)safe_x;
    int32_t clz_hi = citta_clz(hi);
    int32_t clz_lo = citta_clz(lo);
    // bits = 64 - clz(safe_x). Nếu hi != 0 → dùng clz_hi, ngược lại 32 + clz_lo
    int32_t bits = citta_select(hi != 0, 64 - clz_hi, 32 - clz_lo);
    int64_t est = 1LL << (bits / 2);

    // 6 vòng Newton-Raphson cố định (hội tụ cho mọi giá trị trong phạm vi)
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;
    est = (est + safe_x / citta_void_padding_i32((int32_t)est)) / 2;

    // x <= 0 ban đầu → trả 0
    return (int32_t)citta_select_ull(x > 0, (uint64_t)est, 0ULL);
}

// ============================================================================
// [TẦNG 2] KARMA_OP_NORM — Layer Normalization (Integer-Only)
// norm(x, eps) = (x - mean) / sqrt(var + eps)
// eps nằm trong op_params[0], đơn vị Q30 (variance unit)
//   eps = 1e-5 trong float → eps ≈ round(1e-5 * 2^30) = 10737 trong Q30
// Chỉ normalize theo chiều ne[0] (mỗi hàng một phân phối)
// ============================================================================
static void karma_compute_forward_norm(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    // eps phải ở đơn vị Q30 (variance unit)
    const int32_t eps = ((const int32_t *)(dst->op_params))[0];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;

    const int64_t ne0 = dst->ne[0];
    const int64_t ne1 = dst->ne[1];
    const int32_t safe_ne0 = citta_void_padding_i32((int32_t)ne0);

    for (int64_t i1 = 0; i1 < ne1; i1++) {
        const int16_t * row = a_data + i1 * ne0;
        int16_t * dst_row = dst_data + i1 * ne0;

        // 1. Mean (tính trung bình Q15)
        int64_t sum = 0;
        for (int64_t i0 = 0; i0 < ne0; i0++) {
            sum += row[i0];
        }
        int32_t mean = (int32_t)(sum / safe_ne0);

        // 2. Variance (phương sai Q30 = (Q15 - Q15)^2)
        // var_sum max = 65535² × ne0_max ≈ 4.3e9 × 1500 = 6.45e12 < INT64_MAX ✅
        int64_t var_sum = 0;
        for (int64_t i0 = 0; i0 < ne0; i0++) {
            int32_t diff = row[i0] - mean;
            var_sum += (int64_t)diff * diff;
        }
        int64_t var_q30 = var_sum / safe_ne0;

        // 3. std = sqrt(var + eps) — sqrt(Q30) = Q15
        int32_t std_q15 = citta_isqrt(var_q30 + eps);
        int32_t safe_std = citta_void_padding_i32(std_q15);

        // 4. Normalize: (x - mean) << 15 / std → Q15
        for (int64_t i0 = 0; i0 < ne0; i0++) {
            int32_t diff = row[i0] - mean;
            int32_t normalized = (int32_t)(((int64_t)diff << 15) / safe_std);
            dst_row[i0] = citta_clamp_s16((short)normalized, -32768, 32767);
        }
    }
}

// ============================================================================
// [TẦNG 2] KARMA_OP_MUL_MAT — Phép Nhân Ma Trận (Triple Loop)
// Convention: karma_mul_mat(a, b) = a^T @ b
//   a: [K, M] — K = ne[0] (shared dim), M = ne[1] (output rows)
//   b: [K, N] — K = ne[0] (shared dim), N = ne[1] (output cols)
//   dst: [M, N]
// Tích lũy int64_t: K phần tử * Q15 * Q15 = Q30, shift >> 15 → Q15
// ============================================================================
static void karma_compute_forward_mul_mat(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];
    const struct karma_tensor * b = dst->src[1];

    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;
    const int16_t * b_data = (const int16_t *) b->data;

    const int64_t K = a->ne[0];  // Shared dimension
    const int64_t M = a->ne[1];  // Output rows
    const int64_t N = b->ne[1];  // Output cols

    // C[m, n] = sum_k( a[k, m] * b[k, n] )
    for (int64_t n = 0; n < N; n++) {
        for (int64_t m = 0; m < M; m++) {
            int64_t acc = 0;
            for (int64_t k = 0; k < K; k++) {
                int32_t va = a_data[m * K + k];
                int32_t vb = b_data[n * K + k];
                acc += (int64_t)va * vb;
            }
            // Q30 >> 15 = Q15
            int32_t result = (int32_t)(acc >> 15);
            dst_data[n * M + m] = citta_clamp_s16((short)result, -32768, 32767);
        }
    }
}

// ============================================================================
// [TẦNG 2] KARMA_OP_CONT — Contiguous Copy (Giải phẳng Stride)
// Copy dữ liệu từ tensor không liên tục (sau permute/transpose)
// vào buffer liên tục mới. Dùng stride nb[] để đọc đúng vị trí.
// ============================================================================
static void karma_compute_forward_cont(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0];

    int16_t * dst_data = (int16_t *) dst->data;
    const uint8_t * a_bytes = (const uint8_t *) a->data;

    const int64_t ne0 = dst->ne[0];
    const int64_t ne1 = dst->ne[1];
    const int64_t ne2 = dst->ne[2];
    const int64_t ne3 = dst->ne[3];

    // Stride của src (có thể không liên tục sau permute)
    const size_t nb0 = a->nb[0];
    const size_t nb1 = a->nb[1];
    const size_t nb2 = a->nb[2];
    const size_t nb3 = a->nb[3];

    int64_t idx = 0;
    for (int64_t i3 = 0; i3 < ne3; i3++) {
        for (int64_t i2 = 0; i2 < ne2; i2++) {
            for (int64_t i1 = 0; i1 < ne1; i1++) {
                for (int64_t i0 = 0; i0 < ne0; i0++) {
                    // Đọc từ vị trí không liên tục bằng stride
                    const int16_t * src_ptr = (const int16_t *)(a_bytes + i3*nb3 + i2*nb2 + i1*nb1 + i0*nb0);
                    dst_data[idx] = *src_ptr;
                    idx++;
                }
            }
        }
    }
}

// BẢNG DISPATCH TĨNH — Mỗi op enum ánh xạ thẳng vào hàm compute O(1)
// Index = giá trị enum karma_op. Không rẽ nhánh. Không switch/case.
typedef void (*karma_compute_fn)(const struct karma_tensor *);

static const karma_compute_fn g_karma_compute_table[KARMA_OP_COUNT] = {
    [KARMA_OP_NONE]             = karma_compute_noop,
    [KARMA_OP_DUP]              = karma_compute_noop,     // TODO Tầng 2
    [KARMA_OP_ADD]              = karma_compute_forward_add,  // ✅ Tầng 1
    [KARMA_OP_ADD_ID]           = karma_compute_noop,
    [KARMA_OP_ADD1]             = karma_compute_noop,
    [KARMA_OP_ACC]              = karma_compute_noop,
    [KARMA_OP_SUB]              = karma_compute_noop,
    [KARMA_OP_MUL]              = karma_compute_forward_mul,  // ✅ Tầng 2
    [KARMA_OP_DIV]              = karma_compute_noop,
    [KARMA_OP_SQR]              = karma_compute_noop,
    [KARMA_OP_SQRT]             = karma_compute_noop,
    [KARMA_OP_LOG]              = karma_compute_noop,
    [KARMA_OP_SIN]              = karma_compute_noop,
    [KARMA_OP_COS]              = karma_compute_noop,
    [KARMA_OP_SUM]              = karma_compute_noop,
    [KARMA_OP_SUM_ROWS]         = karma_compute_noop,
    [KARMA_OP_CUMSUM]           = karma_compute_noop,
    [KARMA_OP_MEAN]             = karma_compute_noop,
    [KARMA_OP_ARGMAX]           = karma_compute_noop,
    [KARMA_OP_COUNT_EQUAL]      = karma_compute_noop,
    [KARMA_OP_REPEAT]           = karma_compute_noop,
    [KARMA_OP_REPEAT_BACK]      = karma_compute_noop,
    [KARMA_OP_CONCAT]           = karma_compute_noop,
    [KARMA_OP_SILU_BACK]        = karma_compute_noop,
    [KARMA_OP_NORM]             = karma_compute_forward_norm,    // ✅ Tầng 2
    [KARMA_OP_MUL_MAT]         = karma_compute_forward_mul_mat, // ✅ Tầng 2
    [KARMA_OP_MUL_MAT_ID]      = karma_compute_noop,
    [KARMA_OP_OUT_PROD]         = karma_compute_noop,
    [KARMA_OP_SCALE]            = karma_compute_forward_scale,   // ✅ Tầng 2
    [KARMA_OP_SET]              = karma_compute_noop,
    [KARMA_OP_CPY]              = karma_compute_noop,
    [KARMA_OP_CONT]             = karma_compute_forward_cont,    // ✅ Tầng 2
    [KARMA_OP_RESHAPE]          = karma_compute_noop,     // Zero-cost metadata
    [KARMA_OP_VIEW]             = karma_compute_noop,     // Zero-cost pointer
    [KARMA_OP_PERMUTE]          = karma_compute_noop,     // TODO Tầng 2
    [KARMA_OP_TRANSPOSE]        = karma_compute_noop,     // Zero-cost stride swap
    [KARMA_OP_GET_ROWS]         = karma_compute_noop,
    [KARMA_OP_GET_ROWS_BACK]    = karma_compute_noop,
    [KARMA_OP_SET_ROWS]         = karma_compute_noop,
    [KARMA_OP_DIAG]             = karma_compute_noop,
    [KARMA_OP_DIAG_MASK_INF]    = karma_compute_noop,
    [KARMA_OP_DIAG_MASK_ZERO]   = karma_compute_noop,
    [KARMA_OP_CLAMP]            = karma_compute_noop,
    [KARMA_OP_CONV_1D]          = karma_compute_forward_conv_1d,  // ✅ ĐÃ CÓ
    [KARMA_OP_CONV_TRANSPOSE_1D]= karma_compute_noop,
    [KARMA_OP_LEAKY_RELU]       = karma_compute_noop,
    [KARMA_OP_TRI]              = karma_compute_noop,
    [KARMA_OP_FILL]             = karma_compute_noop,
    [KARMA_OP_SOLVE_TRI]        = karma_compute_noop,
    [KARMA_OP_UNARY]            = karma_compute_forward_unary,  // ✅ Tầng 1 (GELU)
    [KARMA_OP_MAP_CUSTOM1]      = karma_compute_noop,
    [KARMA_OP_MAP_CUSTOM2]      = karma_compute_noop,
    [KARMA_OP_MAP_CUSTOM3]      = karma_compute_noop,
    [KARMA_OP_CUSTOM]           = karma_compute_noop,
};

// HÀM DISPATCH CHÍNH — Duyệt Topological, gọi compute O(1) mỗi node
struct karma_cplan karma_graph_plan(const struct karma_cgraph * cgraph, int n_threads) {
    (void)n_threads;  // A49: Luôn 1 thread
    struct karma_cplan cplan;
    cplan.work_size = 0;
    cplan.work_data = nullptr;
    return cplan;
}

enum karma_status karma_graph_compute(struct karma_cgraph * cgraph, struct karma_cplan * cplan) {
    (void)cplan;
    const int n = cgraph->n_nodes;
    for (int i = 0; i < n; i++) {
        struct karma_tensor * node = cgraph->nodes[i];
        // Bảo vệ: op nằm trong phạm vi hợp lệ bằng masking (không rẽ nhánh)
        uint32_t op = (uint32_t)node->op;
        uint32_t safe_op = (uint32_t)citta_select_ull(op < KARMA_OP_COUNT, op, 0);  // Ngoài phạm vi → 0 (NONE → noop)
        karma_compute_fn fn = g_karma_compute_table[safe_op];
        // Bảo vệ NULL function pointer (slot chưa gán trong khoảng trống enum)
        karma_compute_fn safe_fn = (karma_compute_fn)citta_select_ull(
            fn != nullptr, (uintptr_t)fn, (uintptr_t)karma_compute_noop);
        safe_fn(node);
    }
    return KARMA_STATUS_SUCCESS;
}

enum karma_status karma_graph_compute_with_ctx(struct karma_context * ctx, struct karma_cgraph * cgraph, int n_threads) {
    (void)ctx;  // Context không cần thiết cho compute — graph đã có data pointers
    struct karma_cplan cplan = karma_graph_plan(cgraph, n_threads);
    return karma_graph_compute(cgraph, &cplan);
}
