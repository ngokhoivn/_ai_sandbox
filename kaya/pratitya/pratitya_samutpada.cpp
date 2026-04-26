// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "../alaya/kaya_alaya_mandala.hpp"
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

