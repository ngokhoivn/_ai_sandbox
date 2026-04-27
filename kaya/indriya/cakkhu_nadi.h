// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#ifndef NADI_CAKKHU_H
#define NADI_CAKKHU_H
#include "bardo/kaya_constants.hpp"

// Xóa bỏ stddef.h, chọc thẳng vào Ultimate Dummy LibC
#include "bardo/zen_math_bridge.h"
#include "kaya/pratitya/pratitya_samutpada.hpp"
// =========================================================================
// AXIOM 17: ZERO-HEAP BSS ARENA O(1)
// =========================================================================
extern char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
extern size_t caksu_arena_offset;

void *caksu_alloc(size_t size);

// Toàn bộ xương tủy (Structs) đã được rút gọn và quy về Bảng Tu Thư SSOT nội
// bộ:
#include "kaya/kaya_structs.hpp"

// =========================================================================
// AXIOM 16: TOÁN CÁN BIT O(1) TỪ BÃI THỬ (Zero Branching)
// =========================================================================
static inline int32_t linear_activate(int32_t x) { return x; }

static inline int32_t relu_activate(int32_t x) {
    int32_t mask = ~(x >> 31);
    return x & mask;
}

static inline int32_t leaky_activate(int32_t x) {
    int32_t mask = x >> 31;
    return (x & ~mask) | ((x / 10) & mask);
}

static inline int32_t logistic_activate(int32_t x) {
    int32_t val = (x / 6) + 32768;
    int32_t mask1 = ~(val >> 31);
    val = val & mask1;
    int32_t mask2 = ~((65536 - val) >> 31);
    return (val & mask2) | (65536 & ~mask2);
}

// Các hàm Stub (Trả về Linear) để tương thích với mảng con trỏ Yolo
static inline int32_t relie_activate(int32_t x) { return x; }
static inline int32_t ramp_activate(int32_t x) { return x; }
static inline int32_t tanh_activate(int32_t x) { return x; }
static inline int32_t plse_activate(int32_t x) { return x; }
static inline int32_t elu_activate(int32_t x) { return x; }
static inline int32_t loggy_activate(int32_t x) { return x; }
static inline int32_t stair_activate(int32_t x) { return x; }
static inline int32_t hardtan_activate(int32_t x) { return x; }
static inline int32_t lhtan_activate(int32_t x) { return x; }
static inline int32_t selu_activate(int32_t x) { return x; }

int32_t paccaya_trigger(int32_t x, Paccaya a);
void paccaya_array(int32_t *x, const int n, const Paccaya a);

#endif

// Tích Chập Hình Học
void im2col_cpu(int32_t *data_im, int channels, int height, int width,
                int ksize, int stride, int pad, int32_t *data_col);

void gemm(int TA, int TB, int M, int N, int K, int32_t ALPHA, int32_t *A,
          int lda, int32_t *B, int ldb, int32_t BETA, int32_t *C, int ldc);
void gemm_nn(int M, int N, int K, int32_t ALPHA, int32_t *A, int lda,
             int32_t *B, int ldb, int32_t *C, int ldc);
void gemm_nt(int M, int N, int K, int32_t ALPHA, int32_t *A, int lda,
             int32_t *B, int ldb, int32_t *C, int ldc);
void gemm_tn(int M, int N, int K, int32_t ALPHA, int32_t *A, int lda,
             int32_t *B, int ldb, int32_t *C, int ldc);
void gemm_tt(int M, int N, int K, int32_t ALPHA, int32_t *A, int lda,
             int32_t *B, int ldb, int32_t *C, int ldc);
void gemm_cpu(int TA, int TB, int M, int N, int K, int32_t ALPHA, int32_t *A,
              int lda, int32_t *B, int ldb, int32_t BETA, int32_t *C, int ldc);

// Khối Toán Chập
void fill_cpu(int N, int32_t ALPHA, int32_t *X, int INCX);
void add_bias(int32_t *output, int32_t *biases, int batch, int n, int size);
void scale_bias(int32_t *output, int32_t *scales, int batch, int n, int size);
void normalize_cpu(int32_t *x, int32_t *mean, int32_t *variance, int batch,
                   int filters, int spatial);
void forward_batchnorm_layer(Dhatu l, Mandala net);
void forward_convolutional_dhatu(Dhatu l, Mandala net);

void forward_maxpool_dhatu(const Dhatu l, Mandala net);

// Khối Route và Upsample
void copy_cpu(int N, int32_t *X, int INCX, int32_t *Y, int INCY);
void forward_route_dhatu(const Dhatu l, Mandala net);
void upsample_cpu(int32_t *in, int w, int h, int c, int batch, int stride,
                  int32_t scale, int32_t *out);
void forward_upsample_dhatu(const Dhatu l, Mandala net);

// Khối YOLO
int32_t box_iou(Khandha a, Khandha b);
void citta_init_network();
void citta_load_weights_no_io();
void citta_samsara_forward(int32_t *input_buffer);
int32_t citta_extract_dukkha();
void forward_yolo_dhatu(const Dhatu l, Mandala net);

// Khối Quang Hợp Điểm Ảnh Nét (Phototropism)
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run);
void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max);
void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y);

// Khối Trường Ma Sát 2D
void citta_extract_friction_field_o1(int32_t *vision_buffer, int w, int h, int32_t *out_field_16x16);
void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, int32_t *out_friction_16x16);
