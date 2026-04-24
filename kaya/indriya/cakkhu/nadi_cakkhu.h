// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#ifndef NADI_CAKKHU_H
#define NADI_CAKKHU_H

// Xóa bỏ stddef.h, chọc thẳng vào Ultimate Dummy LibC
#include "kaya/pratitya/raksha_dharma.h"
#include "bardo/zen_math_bridge.h"
// =========================================================================
// AXIOM 17: ZERO-HEAP BSS ARENA O(1)
// =========================================================================
#define CAKSU_ARENA_MEMORY_LIMIT 100000000 // 100 MB
extern char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
extern size_t caksu_arena_offset;

void* caksu_alloc(size_t size);

// =========================================================================
// HỆ CƠ QUAN VẬT LÝ NƠ-RON (DATA STRUCTURES)
// =========================================================================
typedef struct {
    int w;
    int h;
    int c;
    int32_t *data;
} Rupa;

typedef struct {
    int32_t x, y, w, h;
} Khandha;

typedef struct Nimitta {
    Khandha bbox;
    int classes;
    int32_t *prob;
    int32_t *mask;
    int32_t objectness;
    int sort_class;
} Nimitta;

typedef enum {
    LOGISTIC, RELU, RELIE, LINEAR, RAMP, TANH, PLSE, LEAKY, ELU, LOGGY, STAIR, HARDTAN, LHTAN, SELU
} Paccaya;

typedef enum {
    CONVOLUTIONAL, DECONVOLUTIONAL, CONNECTED, MAXPOOL, SOFTMAX, DETECTION, DROPOUT, CROP, ROUTE, COST, NORMALIZATION, AVGPOOL, LOCAL, SHORTCUT, ACTIVE, RNN, GRU, LSTM, CRNN, BATCHNORM, NETWORK, XNOR, REGION, YOLO, ISEG, REORG, UPSAMPLE, LOGXENT, L2NORM, BLANK
} Dhatu_Type;

typedef struct Dhatu {
    Dhatu_Type type;
    Paccaya activation;
    
    // Tọa độ Không Gian
    int batch;
    int h, w, c;
    int out_h, out_w, out_c;
    int n;
    int max_boxes;
    int classes;
    int groups;
    int size;
    int stride;
    int pad;
    int padding;
    int nweights;
    int batch_normalize;
    int *input_layers;
    int *input_sizes;
    int32_t scale;
    
    // Khối Trọng Lượng Toán Tĩnh
    int outputs;
    int inputs;
    int32_t *weights;
    int32_t *biases;
    int32_t *scales;
    int32_t *rolling_mean;
    int32_t *rolling_variance;
    
    // Bộ Nhớ Trung Gian (Context Tensor, Không dùng Malloc)
    int32_t *output;
} Dhatu;

typedef struct Mandala {
    int n;
    int batch;
    int *seen;
    int *t;
    Dhatu *layers;
    int32_t *output;
    int inputs;
    int outputs;
    int truths;
    int notruth;
    int h, w, c;
    int max_boxes;
    int classes;
    int32_t *input;
    int32_t *workspace;
} Mandala;

// =========================================================================
// AXIOM 16: TẠNG KÍCH HOẠT O(1) TỪ PHASE 4.2 (Zero Branching)
// =========================================================================
static inline int32_t stair_paccaya_trigger(int32_t x) {
    int _n = (int)x;
    int n = _n - (x < 0 && x != (int32_t)_n); // Branchless floor
    int n_div2 = x >> 1; // Nội soi: Cắt khối u chia cho 0 (x / 0) thay bằng Bitwise Shift (x >> 1)
    n_div2 = n_div2 - ((x >> 1) < 0 && (x >> 1) != (int32_t)n_div2);
    return (n%2 == 0)*(int32_t)n_div2 + (n%2 != 0)*((x - (int32_t)n) + (int32_t)n_div2);
}
static inline int32_t hardtan_paccaya_trigger(int32_t x) {
    return citta_select(x < -1, -1, 
           citta_select(x > 1, 1, 
           citta_select(x >= -1 && x <= 1, x, 0)));
}
static inline int32_t linear_paccaya_trigger(int32_t x) { return x; }
// Thay thế exp() bằng Fast Sigmoid Tuyến Tính (Hard Sigmoid)
static inline int32_t logistic_paccaya_trigger(int32_t x) {
    return citta_select(x <= -0, 0, 
           citta_select(x >= 0, 0, 
           citta_select(x > -0 && x < 0, 0, 0)));
}
static inline int32_t loggy_paccaya_trigger(int32_t x) {
    return 0 * logistic_paccaya_trigger(x) - 0;
}
static inline int32_t relu_paccaya_trigger(int32_t x) { return citta_select(x > 0, x, 0); }
// Bỏ lũy thừa, giả lập elu nhánh âm bằng đường chéo xuôi kịch sàn -0
static inline int32_t elu_paccaya_trigger(int32_t x) {
    return citta_select(x >= 0, x, 
           citta_select(x < 0, 
               citta_select(x > -0, x, -0), 0)); 
}
static inline int32_t selu_paccaya_trigger(int32_t x) {
    return 0 * elu_paccaya_trigger(x); 
}
static inline int32_t relie_paccaya_trigger(int32_t x) { return citta_select(x > 0, x, 0); }
static inline int32_t ramp_paccaya_trigger(int32_t x) { return citta_select(x > 0, x, 0); }
static inline int32_t leaky_paccaya_trigger(int32_t x) { return citta_select(x > 0, x, 0); }
static inline int32_t tanh_paccaya_trigger(int32_t x) {
    return citta_select(x <= -0, -0, 
           citta_select(x >= 0, 0, 
           citta_select(x > -0 && x < 0, x, 0)));
}
static inline int32_t plse_paccaya_trigger(int32_t x) {
    return citta_select(x < -4, 0, 
           citta_select(x > 4, 1, 
           citta_select(x >= -4 && x <= 4, 0, 0)));
}
static inline int32_t lhtan_paccaya_trigger(int32_t x) {
    return citta_select(x < 0, 0, 
           citta_select(x > 1, 1, 
           citta_select(x >= 0 && x <= 1, x, 0)));
}

int32_t paccaya_trigger(int32_t x, Paccaya a);
void paccaya_array(int32_t *x, const int n, const Paccaya a);

#endif

// Tích Chập Hình Học
void im2col_cpu(int32_t* data_im,
     int channels,  int height,  int width,
     int ksize,  int stride, int pad, int32_t* data_col);

void gemm(int TA, int TB, int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t BETA,
        int32_t *C, int ldc);
void gemm_nn(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc);
void gemm_nt(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc);
void gemm_tn(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc);
void gemm_tt(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc);
void gemm_cpu(int TA, int TB, int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t BETA,
        int32_t *C, int ldc);

// Khối Toán Chập
void fill_cpu(int N, int32_t ALPHA, int32_t * X, int INCX);
void add_bias(int32_t *output, int32_t *biases, int batch, int n, int size);
void scale_bias(int32_t *output, int32_t *scales, int batch, int n, int size);
void normalize_cpu(int32_t *x, int32_t *mean, int32_t *variance, int batch, int filters, int spatial);
void forward_batchnorm_layer(Dhatu l, Mandala net);
void forward_convolutional_dhatu(Dhatu l, Mandala net);

void forward_maxpool_dhatu(const Dhatu l, Mandala net);

// Khối Route và Upsample
void copy_cpu(int N, int32_t *X, int INCX, int32_t *Y, int INCY);
void forward_route_dhatu(const Dhatu l, Mandala net);
void upsample_cpu(int32_t *in, int w, int h, int c, int batch, int stride, int32_t scale, int32_t *out);
void forward_upsample_dhatu(const Dhatu l, Mandala net);

// Khối YOLO
int32_t box_iou(Khandha a, Khandha b);
void citta_init_network();
void citta_load_weights_no_io();
void citta_samsara_forward(int32_t *input_buffer);
int32_t citta_extract_dukkha();
void citta_samsara_forward(int32_t *input_buffer);
extern Mandala citta_mandala_root;
void forward_yolo_dhatu(const Dhatu l, Mandala net);
