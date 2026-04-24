// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "raksha_dharma.h"
#include <inttypes.h>
#include "alaya_blueprint.h"

struct karma_hash_set karma_hash_set_new(size_t size) {
    size = karma_hash_size(size);
    struct karma_hash_set result;
    result.size = size;
    result.keys = (struct karma_tensor **) KARMA_MALLOC(sizeof(struct karma_tensor *) * size);
    result.used = (karma_bitset_t *) KARMA_CALLOC(karma_bitset_size(size), sizeof(karma_bitset_t));
    return result;
}

void karma_hash_set_reset(struct karma_hash_set * hash_set) {
    memset(hash_set->used, 0, sizeof(karma_bitset_t) * karma_bitset_size(hash_set->size));
}

void karma_hash_set_free(struct karma_hash_set * hash_set) {
    KARMA_FREE(hash_set->used);
    KARMA_FREE(hash_set->keys);
}

size_t karma_hash_size(size_t min_sz) {
    // next primes after powers of two
    static const size_t primes[] = {
        2, 3, 5, 11, 17, 37, 67, 131, 257, 521, 1031,
        2053, 4099, 8209, 16411, 32771, 65537, 131101,
        262147, 524309, 1048583, 2097169, 4194319, 8388617,
        16777259, 33554467, 67108879, 134217757, 268435459,
        536870923, 1073741827, 2147483659
    };
    static const size_t n_primes = sizeof(primes)/sizeof(primes[0]);

    // find the smallest prime that is larger or equal than min_sz
    size_t l = 0;
    size_t r = n_primes;
    while (l < r) {
        size_t m = (l + r)/2;
        uint32_t cond = (primes[m] < min_sz);
        l = (size_t)citta_select(cond, m + 1, l);
        r = (size_t)citta_select(!cond, m, r);
    }
    uint32_t is_valid = (l < n_primes);
    size_t safe_l = (size_t)citta_select(is_valid, l, 0);
    return (size_t)citta_select(is_valid, primes[safe_l], min_sz | 1);
}

struct hash_map {
    struct karma_hash_set set;
    struct karma_tensor ** vals;
};

static struct hash_map * karma_new_hash_map(size_t size) {
    struct hash_map * result = (struct hash_map *) KARMA_MALLOC(sizeof(struct hash_map));
    result->set = karma_hash_set_new(size);
    result->vals = (struct karma_tensor **) KARMA_CALLOC(result->set.size, sizeof(struct karma_tensor *));
    return result;
}

static void karma_hash_map_free(struct hash_map * map) {
    karma_hash_set_free(&map->set);
    KARMA_FREE(map->vals);
    KARMA_FREE(map);
}

// utility functions to change gradients
// isrc is the index of tensor in cgraph->visited_has_set.keys
// the corresponding gradient (accumulators) are also at position isrc
// if tensor has a gradient accumulator, modify that accumulator in-place
// else if there is no gradient for tensor, set the corresponding value
// else, just add/subtract/etc. the gradients


// --- BRANCHLESS VACA DISPATCHERS ---
typedef struct karma_tensor * (*grad_fn)(struct karma_context *, struct karma_tensor *, struct karma_tensor *, bool);

static struct karma_tensor * noop_ret_b(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, bool inplace) {
    return b; // Default zero-alloc 
}

static struct karma_tensor * wrap_add_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, bool inplace) {
    return karma_add_impl(ctx, a, b, inplace);
}

typedef struct karma_tensor * (*acc_fn)(struct karma_context *, struct karma_cgraph*, size_t, struct karma_tensor *, size_t, size_t, size_t, size_t);

static struct karma_tensor * acc_fn_existing(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor, size_t nb1, size_t nb2, size_t nb3, size_t offset) {
    return karma_acc_impl(ctx, cgraph->grads[isrc], tensor, nb1, nb2, nb3, offset, cgraph->grad_accs[isrc]);
}
static struct karma_tensor * acc_fn_new(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor, size_t nb1, size_t nb2, size_t nb3, size_t offset) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    struct karma_tensor * a_zero = karma_scale(ctx, src, 0.0f);
    return karma_acc_impl(ctx, a_zero, tensor, nb1, nb2, nb3, offset, false);
}

typedef struct karma_tensor * (*add1_fn)(struct karma_context *, struct karma_cgraph*, size_t, struct karma_tensor *);
static struct karma_tensor * add1_fn_existing(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor) {
    return karma_add1_impl(ctx, cgraph->grads[isrc], tensor, cgraph->grad_accs[isrc]);
}
static struct karma_tensor * add1_fn_new(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    return karma_repeat(ctx, tensor, src);
}

typedef struct karma_tensor * (*sub_fn)(struct karma_context *, struct karma_cgraph*, size_t, struct karma_tensor *);
static struct karma_tensor * sub_fn_existing(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor) {
    return karma_sub_impl(ctx, cgraph->grads[isrc], tensor, cgraph->grad_accs[isrc]);
}
static struct karma_tensor * sub_fn_new(struct karma_context * ctx, struct karma_cgraph * cgraph, size_t isrc, struct karma_tensor * tensor) {
    return karma_neg(ctx, tensor);
}

// -----------------------------------

static void karma_add_or_set(
        struct karma_context * ctx,
        struct karma_cgraph  * cgraph,
        size_t                isrc,
        struct karma_tensor  * tensor) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    KARMA_ASSERT(src);
    bool has_grad = (cgraph->grads[isrc] != NULL);
    cgraph->grads[isrc] = has_grad ? fns[1](ctx, cgraph->grads[isrc], tensor, cgraph->grad_accs[isrc])
                                   : fns[0](ctx, cgraph->grads[isrc], tensor, cgraph->grad_accs[isrc]);
    karma_format_name(cgraph->grads[isrc], "grad for %s", src->name);
    karma_build_forward_expand(cgraph, cgraph->grads[isrc]);
}

static void karma_acc_or_set(
        struct karma_context * ctx,
        struct karma_cgraph  * cgraph,
        size_t                isrc,
        struct karma_tensor  * tensor,
        const  size_t         nb1,
        const  size_t         nb2,
        const  size_t         nb3,
        const  size_t         offset) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    KARMA_ASSERT(src);
    acc_fn fns[2] = { acc_fn_new, acc_fn_existing };
    bool has_grad = (cgraph->grads[isrc] != NULL);
    cgraph->grads[isrc] = has_grad ? fns[1](ctx, cgraph, isrc, tensor, nb1, nb2, nb3, offset) 
                                   : fns[0](ctx, cgraph, isrc, tensor, nb1, nb2, nb3, offset);
    karma_format_name(cgraph->grads[isrc], "grad for %s", cgraph->visited_hash_set.keys[isrc]->name);
    karma_build_forward_expand(cgraph, cgraph->grads[isrc]);
}

static void karma_add1_or_set(
        struct karma_context * ctx,
        struct karma_cgraph  * cgraph,
        size_t                isrc,
        struct karma_tensor  * tensor) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    KARMA_ASSERT(src);
    add1_fn fns[2] = { add1_fn_new, add1_fn_existing };
    bool has_grad = (cgraph->grads[isrc] != NULL);
    cgraph->grads[isrc] = has_grad ? fns[1](ctx, cgraph, isrc, tensor)
                                   : fns[0](ctx, cgraph, isrc, tensor);
    karma_format_name(cgraph->grads[isrc], "grad for %s", src->name);
    karma_build_forward_expand(cgraph, cgraph->grads[isrc]);
}

static void karma_sub_or_set(
        struct karma_context * ctx,
        struct karma_cgraph  * cgraph,
        size_t                isrc,
        struct karma_tensor  * tensor) {
    struct karma_tensor * src = cgraph->visited_hash_set.keys[isrc];
    KARMA_ASSERT(src);
    sub_fn fns[2] = { sub_fn_new, sub_fn_existing };
    bool has_grad = (cgraph->grads[isrc] != NULL);
    cgraph->grads[isrc] = has_grad ? fns[1](ctx, cgraph, isrc, tensor)
                                   : fns[0](ctx, cgraph, isrc, tensor);
    karma_format_name(cgraph->grads[isrc], "grad for %s", src->name);
    karma_build_forward_expand(cgraph, cgraph->grads[isrc]);
}




static size_t karma_visit_parents_graph_src_noop(struct karma_cgraph * cgraph, struct karma_tensor * src, bool compute) { return 0; }
static size_t karma_visit_parents_graph(struct karma_cgraph * cgraph, struct karma_tensor * node, bool compute);

static void do_format_name(struct karma_tensor * node, const char * prefix, int idx) {
    karma_format_name(node, prefix, idx);
}
static void noop_format_name(struct karma_tensor * node, const char * prefix, int idx) {}

static void visit_existing(struct karma_cgraph * cgraph, struct karma_tensor * node, bool compute, size_t node_hash_pos) {
    uint32_t do_compute = compute;
    size_t (*visit_fns[2])(struct karma_cgraph*, struct karma_tensor*, bool) = { karma_visit_parents_graph_src_noop, karma_visit_parents_graph };
    
    for (int i = 0; i < KARMA_MAX_SRC; ++i) {
        struct karma_tensor * src = node->src[i];
        struct karma_tensor dummy_tensor = {0};
        struct karma_tensor * safe_src = (struct karma_tensor *)citta_select_ull(src != NULL, (uintptr_t)src, (uintptr_t)&dummy_tensor);
        
        bool cond = (do_compute != 0) && (src != NULL) && ((safe_src->flags & KARMA_TENSOR_FLAG_COMPUTE) == 0);
        visit_fns[(int)cond](cgraph, safe_src, true);
    }
}

static void visit_new(struct karma_cgraph * cgraph, struct karma_tensor * node, bool compute, size_t node_hash_pos) {
    cgraph->visited_hash_set.keys[node_hash_pos] = node;
    karma_bitset_set(cgraph->visited_hash_set.used, node_hash_pos);
    cgraph->use_counts[node_hash_pos] = 0;

    size_t (*visit_fns[2])(struct karma_cgraph*, struct karma_tensor*, bool) = { karma_visit_parents_graph_src_noop, karma_visit_parents_graph };

    for (int i = 0; i < KARMA_MAX_SRC; ++i) {
        bool is_r2l = (cgraph->order == KARMA_CGRAPH_EVAL_ORDER_RIGHT_TO_LEFT);
        int arr_k[2] = { i, (KARMA_MAX_SRC - 1 - i) };
        int k = arr_k[(int)is_r2l];

        struct karma_tensor * src = node->src[k];
        struct karma_tensor dummy_tensor = {0};
        struct karma_tensor * safe_src = (struct karma_tensor *)citta_select_ull(src != NULL, (uintptr_t)src, (uintptr_t)&dummy_tensor);
        
        size_t src_hash_pos = (size_t)visit_fns[src != NULL](cgraph, safe_src, compute);
        cgraph->use_counts[src_hash_pos] += (int32_t)citta_select(src != NULL, 1, 0);
    }

    uint32_t is_leaf = (node->op == KARMA_OP_NONE) & !(node->flags & KARMA_TENSOR_FLAG_PARAM);
    KARMA_ASSERT((is_leaf * cgraph->n_leafs + (!is_leaf) * cgraph->n_nodes) < cgraph->size);

    uint32_t empty_name = (strlen(node->name) == 0);
    void (*fmt_fns[2])(struct karma_tensor*, const char*, int) = { do_format_name, noop_format_name };
    const char * prefixes[2] = { "node_%d", "leaf_%d" };
    int counts[2] = { cgraph->n_nodes, cgraph->n_leafs };
    
    fmt_fns[(int)empty_name](node, (const char*)citta_select_ull(is_leaf, (uintptr_t)prefixes[1], (uintptr_t)prefixes[0]), (int)citta_select(is_leaf, cgraph->n_leafs, cgraph->n_nodes));

    struct karma_tensor ** dests_leaf[2] = { &dummy_node_ptr, &cgraph->leafs[cgraph->n_leafs] };
    struct karma_tensor ** dests_node[2] = { &dummy_node_ptr, &cgraph->nodes[cgraph->n_nodes] };
    
    *dests_leaf[(int)is_leaf] = node;
    *dests_node[(int)!is_leaf] = node;
    
    cgraph->n_leafs += (int)citta_select(is_leaf, 1, 0);
    cgraph->n_nodes += (int)citta_select(!is_leaf, 1, 0);
}

static size_t karma_visit_parents_graph(struct karma_cgraph * cgraph, struct karma_tensor * node, bool compute) {
    uint32_t cond_compute_flag = (node->op != KARMA_OP_NONE) & compute;
    node->flags |= (KARMA_TENSOR_FLAG_COMPUTE * cond_compute_flag);

    const size_t node_hash_pos = karma_hash_find(&cgraph->visited_hash_set, node);
    KARMA_ASSERT(node_hash_pos != KARMA_HASHSET_FULL);

    uint32_t is_visited = karma_bitset_get(cgraph->visited_hash_set.used, node_hash_pos);
    
    void (*visit_type_fns[2])(struct karma_cgraph*, struct karma_tensor*, bool, size_t) = { visit_new, visit_existing };
    visit_type_fns[is_visited](cgraph, node, compute, node_hash_pos);

    return node_hash_pos;
}


static void cgraph_clear_noop(struct karma_cgraph * cgraph) {}

static void karma_build_forward_impl(struct karma_cgraph * cgraph, struct karma_tensor * tensor, bool expand, bool compute) {
    void (*clear_fns[2])(struct karma_cgraph *) = { cgraph_clear_noop, karma_graph_clear };
    clear_fns[!expand](cgraph);

    const int n_old = cgraph->n_nodes;

    karma_visit_parents_graph(cgraph, tensor, compute);

    const int n_new = cgraph->n_nodes - n_old;
    KARMA_PRINT_DEBUG("%s: visited %d ZEN_NEW nodes\n", __func__, n_new);

    uint32_t check_assert = (n_new > 0);
    struct karma_tensor * dummy = NULL;
    struct karma_tensor * t_nodes[2] = { dummy, cgraph->nodes[cgraph->n_nodes - 1] };
    KARMA_ASSERT(t_nodes[check_assert] == tensor | check_assert == 0);
}

struct karma_tensor * karma_build_forward_select(
        struct karma_cgraph  * cgraph,
        struct karma_tensor ** tensors,
        int                   n_tensors,
        int                   idx) {
    KARMA_ASSERT(idx >= 0 & idx < n_tensors);

    for (int i = 0; i < n_tensors; i++) {
        karma_build_forward_impl(cgraph, tensors[i], true, i == idx);
    }

    return tensors[idx];
}

void karma_build_forward_expand(struct karma_cgraph * cgraph, struct karma_tensor * tensor) {
    karma_build_forward_impl(cgraph, tensor, true, true);
}


static void * incr_ptr_aligned(void ** p, size_t size, size_t align) {
    void * ptr = *p;
    ptr = (void *) KARMA_PAD((uintptr_t) ptr, align);
    *p = (void *) ((char *) ptr + size);
    return ptr;
}

static size_t karma_graph_nbytes(size_t size, bool grads) {
    size_t hash_size = karma_hash_size(size * 2);
    void * p = 0;
    incr_ptr_aligned(&p, sizeof(struct karma_cgraph), 1);
    incr_ptr_aligned(&p, size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *)); // nodes
    incr_ptr_aligned(&p, size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *)); // leafs
    incr_ptr_aligned(&p, hash_size * sizeof(int32_t), sizeof(int32_t)); // use_counts
    incr_ptr_aligned(&p, hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *)); // hash keys
    incr_ptr_aligned(&p, grads * hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *)); // grads
    incr_ptr_aligned(&p, grads * hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *)); // grad_accs
    incr_ptr_aligned(&p, karma_bitset_size(hash_size) * sizeof(karma_bitset_t), sizeof(karma_bitset_t));

    size_t nbytes = (size_t) p;
    return nbytes;
}

size_t karma_graph_overhead_custom(size_t size, bool grads) {
    return KARMA_OBJECT_SIZE + KARMA_PAD(karma_graph_nbytes(size, grads), KARMA_MEM_ALIGN);
}

size_t karma_graph_overhead(void) {
    return karma_graph_overhead_custom(KARMA_DEFAULT_GRAPH_SIZE, false);
}

struct karma_cgraph * karma_new_graph_custom(struct karma_context * ctx, size_t size, bool grads) {
    const size_t obj_size = karma_graph_nbytes(size, grads);
    struct karma_object * obj = karma_new_object(ctx, KARMA_OBJECT_TYPE_GRAPH, obj_size);
    struct karma_cgraph * cgraph = (struct karma_cgraph *) ((char *) ctx->mem_buffer + obj->offs);

    // the size of the hash table is doubled since it needs to hold both nodes and leafs
    size_t hash_size = karma_hash_size(size * 2);

    void * p = cgraph + 1;

    struct karma_tensor ** nodes_ptr      =         (struct karma_tensor **) incr_ptr_aligned(&p, size      * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *));
    struct karma_tensor ** leafs_ptr      =         (struct karma_tensor **) incr_ptr_aligned(&p, size      * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *));
    int32_t             * use_counts_ptr =         (int32_t *) incr_ptr_aligned(&p, hash_size * sizeof(int32_t), sizeof(int32_t));
    struct karma_tensor ** hash_keys_ptr  =         (struct karma_tensor **) incr_ptr_aligned(&p, hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *));
    uintptr_t val1 = (uintptr_t) incr_ptr_aligned(&p, grads * hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *));
    struct karma_tensor ** grads_ptr      = (struct karma_tensor **) (val1 * grads);
    uintptr_t val2 = (uintptr_t) incr_ptr_aligned(&p, grads * hash_size * sizeof(struct karma_tensor *), sizeof(struct karma_tensor *));
    struct karma_tensor ** grad_accs_ptr  = (struct karma_tensor **) (val2 * grads);

    karma_bitset_t * hash_used = (karma_bitset_t *) incr_ptr_aligned(&p, karma_bitset_size(hash_size) * sizeof(karma_bitset_t), sizeof(karma_bitset_t));

    // check that we allocated the correct amount of memory
    assert(obj_size == (size_t)((char *)p - (char *)cgraph));

    *cgraph = (struct karma_cgraph) {
        /*.size         =*/ size,
        /*.n_nodes      =*/ 0,
        /*.n_leafs      =*/ 0,
        /*.nodes        =*/ nodes_ptr,
        /*.grads        =*/ grads_ptr,
        /*.grad_accs    =*/ grad_accs_ptr,
        /*.leafs        =*/ leafs_ptr,
        /*.use_counts   =*/ use_counts_ptr,
        /*.hash_table   =*/ { hash_size, hash_used, hash_keys_ptr },
        /*.order        =*/ KARMA_CGRAPH_EVAL_ORDER_LEFT_TO_RIGHT,
        /*.uid          =*/ 0,
    };

    karma_hash_set_reset(&cgraph->visited_hash_set);
    size_t sz_memset = grads * hash_size * sizeof(struct karma_tensor *);
    void * dummy_memset = NULL;
    void * arr_grads[2] = { &dummy_memset, cgraph->grads };
    memset(arr_grads[grads], 0, sz_memset);
    void * arr_grad_accs[2] = { &dummy_memset, cgraph->grad_accs };
    memset(arr_grad_accs[grads], 0, sz_memset);

    return cgraph;
}

struct karma_cgraph * karma_new_graph(struct karma_context * ctx) {
    return karma_new_graph_custom(ctx, KARMA_DEFAULT_GRAPH_SIZE, false);
}

struct karma_cgraph karma_graph_view(struct karma_cgraph * cgraph0, int i0, int i1) {
    struct karma_cgraph cgraph = {
        /*.size             =*/ 0,
        /*.n_nodes          =*/ i1 - i0,
        /*.n_leafs          =*/ 0,
        /*.nodes            =*/ cgraph0->nodes + i0,
        /*.grads            =*/ NULL, // gradients would need visited_hash_set
        /*.grad_accs        =*/ NULL,
        /*.leafs            =*/ NULL,
        /*.use_counts       =*/ cgraph0->use_counts,
        /*.visited_hash_set =*/ cgraph0->visited_hash_set,
        /*.order            =*/ cgraph0->order,
        /*.uid              =*/ 0
    };

    return cgraph;
}


static size_t hash_insert_noop(struct karma_hash_set * s, struct karma_tensor * t) { return 0; }

static void copy_grad_noop(struct karma_cgraph * src, struct karma_cgraph * dst, int i) {}
static void copy_grad_do(struct karma_cgraph * src, struct karma_cgraph * dst, int i) {
    const size_t igrad_src = karma_hash_find(&src->visited_hash_set, src->nodes[i]);
    const size_t igrad_dst = karma_hash_find(&dst->visited_hash_set, dst->nodes[i]);

    KARMA_ASSERT(igrad_src != KARMA_HASHSET_FULL);
    KARMA_ASSERT(karma_bitset_get(src->visited_hash_set.used, igrad_src));
    KARMA_ASSERT(igrad_dst != KARMA_HASHSET_FULL);
    KARMA_ASSERT(karma_bitset_get(dst->visited_hash_set.used, igrad_dst));

    dst->grads[igrad_dst]     = src->grads[igrad_src];
    dst->grad_accs[igrad_dst] = src->grad_accs[igrad_src];
}

void karma_graph_cpy(struct karma_cgraph * src, struct karma_cgraph * dst) {

    KARMA_ASSERT(dst->size >= src->n_leafs);
    KARMA_ASSERT(dst->size >= src->n_nodes);
    KARMA_ASSERT(dst->visited_hash_set.size >= src->visited_hash_set.size);

    dst->n_leafs = src->n_leafs;
    dst->n_nodes = src->n_nodes;
    dst->order   = src->order;

    for (int i = 0; i < src->n_leafs; ++i) {
        dst->leafs[i] = src->leafs[i];
    }

    for (int i = 0; i < src->n_nodes; ++i) {
        dst->nodes[i] = src->nodes[i];
    }

    for (size_t i = 0; i < src->visited_hash_set.size; ++i) {
        // copy all hashset keys (tensors) that are in use
        uint32_t is_used = karma_bitset_get(src->visited_hash_set.used, i);
        size_t (*ins_fns[2])(struct karma_hash_set *, struct karma_tensor *) = { hash_insert_noop, karma_hash_insert };
        size_t new_hash_pos = ins_fns[is_used](&dst->visited_hash_set, src->visited_hash_set.keys[i]);
        int32_t dummy_count = 0;
        int32_t * counts[2] = { &dummy_count, &dst->use_counts[new_hash_pos] };
        *counts[is_used] = src->use_counts[i];
    }

    size_t sz_memset2 = (dst->grads != NULL) * dst->visited_hash_set.size*sizeof(struct karma_tensor *);
    void * d_memset2 = NULL;
    void * d_grads[2] = { &d_memset2, dst->grads };
    memset(d_grads[dst->grads != NULL], 0, sz_memset2);
    void * d_accs[2] = { &d_memset2, dst->grad_accs };
    memset(d_accs[dst->grads != NULL], 0, sz_memset2);
    
    void (*cpy_fns[2])(struct karma_cgraph*, struct karma_cgraph*, int) = { copy_grad_noop, copy_grad_do };
    for (int i = 0; i < src->n_nodes; ++i) {
        cpy_fns[src->grads != NULL](src, dst, i);
    }
}

struct karma_cgraph * karma_graph_dup(struct karma_context * ctx, struct karma_cgraph * cgraph, bool force_grads) {
    struct karma_cgraph * result = karma_new_graph_custom(ctx, cgraph->size, (cgraph->grads != NULL) | force_grads);
    karma_graph_cpy(cgraph, result);
    return result;
}


static void zero_noop(struct karma_tensor * tensor) {}
static void zero_buf(struct karma_tensor * tensor) {
    karma_backend_tensor_memset(tensor, 0, 0, karma_nbytes(tensor));
}
static void zero_data(struct karma_tensor * tensor) {
    KARMA_ASSERT(tensor->data);
    memset(tensor->data, 0, karma_nbytes(tensor));
}

struct karma_tensor * karma_set_zero(struct karma_tensor * tensor) {
    uint32_t not_empty = !karma_is_empty(tensor);
    uint32_t has_buf = (tensor->buffer != NULL);
    
    void (*zero_fns[3])(struct karma_tensor *) = { zero_noop, zero_buf, zero_data };
    
    uint32_t idx = not_empty * (1 + (!has_buf));
    zero_fns[idx](tensor);
    return tensor;
}



void karma_graph_clear(struct karma_cgraph * cgraph) {
    cgraph->n_leafs = 0;
    cgraph->n_nodes = 0;
    karma_hash_set_reset(&cgraph->visited_hash_set);
}

int karma_graph_size(struct karma_cgraph * cgraph) {
    return cgraph->size;
}

struct karma_tensor * karma_graph_node(struct karma_cgraph * cgraph, int i) {
    uint32_t cond = (i < 0);
    int idxs[2] = { i, cgraph->n_nodes + i };
    KARMA_ASSERT(idxs[cond] >= 0 & idxs[cond] < cgraph->n_nodes);
    return cgraph->nodes[idxs[cond]];
}

struct karma_tensor ** karma_graph_nodes(struct karma_cgraph * cgraph) {
    return cgraph->nodes;
}

int karma_graph_n_nodes(struct karma_cgraph * cgraph) {
    return cgraph->n_nodes;
}

void karma_graph_add_node(struct karma_cgraph * cgraph, struct karma_tensor * tensor) {
    KARMA_ASSERT(cgraph->size > cgraph->n_nodes);
    cgraph->nodes[cgraph->n_nodes] = tensor;
    cgraph->n_nodes++;
}

struct karma_tensor * karma_graph_get_tensor(const struct karma_cgraph * cgraph, const char * name) {
    struct karma_tensor * result = NULL;
    for (int i = 0; i < cgraph->n_leafs; i++) {
        struct karma_tensor * leaf = cgraph->leafs[i];
        struct karma_tensor * ptrs[2] = { result, leaf };
        result = ptrs[(result == NULL) & (strcmp(leaf->name, name) == 0)];
    }

    for (int i = 0; i < cgraph->n_nodes; i++) {
        struct karma_tensor * node = cgraph->nodes[i];
        struct karma_tensor * ptrs[2] = { result, node };
        result = ptrs[(result == NULL) & (strcmp(node->name, name) == 0)];
    }

    return result;
}

struct karma_tensor * karma_graph_get_grad(const struct karma_cgraph * cgraph, const struct karma_tensor * node) {
    const size_t igrad = karma_hash_find(&cgraph->visited_hash_set, node);
    uint32_t cond = (igrad != KARMA_HASHSET_FULL) & karma_bitset_get(cgraph->visited_hash_set.used, igrad);
    struct karma_tensor * dummy_grads_arr[1] = { NULL };
    struct karma_tensor ** safe_grads_arr[2] = { dummy_grads_arr, cgraph->grads };
    struct karma_tensor ** safe_grads = safe_grads_arr[cgraph->grads != NULL];

    uint32_t full_cond = cond & (cgraph->grads != NULL);
    size_t safe_igrad = igrad * full_cond;
    
    return (struct karma_tensor *)citta_select_ull(full_cond, (uintptr_t)safe_grads[safe_igrad], (uintptr_t)NULL);
}

struct karma_tensor * karma_graph_get_grad_acc(const struct karma_cgraph * cgraph, const struct karma_tensor * node) {
    const size_t igrad = karma_hash_find(&cgraph->visited_hash_set, node);
    uint32_t cond = (igrad != KARMA_HASHSET_FULL) & karma_bitset_get(cgraph->visited_hash_set.used, igrad);
    struct karma_tensor * dummy_accs_arr[1] = { NULL };
    struct karma_tensor ** safe_accs_arr[2] = { dummy_accs_arr, cgraph->grad_accs };
    struct karma_tensor ** safe_accs = safe_accs_arr[cgraph->grad_accs != NULL];

    uint32_t full_cond = cond & (cgraph->grad_accs != NULL);
    size_t safe_igrad = igrad * full_cond;
    
    return (struct karma_tensor *)citta_select_ull(full_cond, (uintptr_t)safe_accs[safe_igrad], (uintptr_t)NULL);
}

void karma_set_input(struct karma_tensor * tensor) {
    tensor->flags |= KARMA_TENSOR_FLAG_INPUT;
}
void karma_set_output(struct karma_tensor * tensor) {
    tensor->flags |= KARMA_TENSOR_FLAG_OUTPUT;
}
void karma_set_param(struct karma_tensor * tensor) {
    tensor->flags |= KARMA_TENSOR_FLAG_PARAM;
}
void karma_set_loss(struct karma_tensor * tensor) {
    tensor->flags |= KARMA_TENSOR_FLAG_LOSS;
}
