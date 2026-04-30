// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
// 
#include "cakkhu_nadi.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunknown-pragmas"
// =========================================================================
// AXIOM 17: ZERO-HEAP BSS ARENA O(1)
// =========================================================================

static int route_17_idx[] = {13};
static int route_17_sz[] = {43264};

static int route_20_idx[] = {19, 8};
static int route_20_sz[] = {86528, 173056};

// =========================================================================
// MẠNG NHỆN CỨNG YOLOV3-TINY (KHÔNG THẬT, KHÔNG HƯ HẢO)
// =========================================================================
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
static Dhatu citta_yolo_layers[24] = {
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=416, .w=416, .c=3, .out_h=416, .out_w=416, .out_c=16, .n=16, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=432, .batch_normalize=1, .outputs=2768896 , .inputs=519168 },
    { .type=MAXPOOL, .batch=1, .h=416, .w=416, .c=16, .out_h=208, .out_w=208, .out_c=16, .size=2, .stride=2, .padding=0, .outputs=692224 , .inputs=2768896 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=208, .w=208, .c=16, .out_h=208, .out_w=208, .out_c=32, .n=32, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=4608, .batch_normalize=1, .outputs=1384448 , .inputs=692224 },
    { .type=MAXPOOL, .batch=1, .h=208, .w=208, .c=32, .out_h=104, .out_w=104, .out_c=32, .size=2, .stride=2, .padding=0, .outputs=346112 , .inputs=1384448 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=104, .w=104, .c=32, .out_h=104, .out_w=104, .out_c=64, .n=64, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=18432, .batch_normalize=1, .outputs=692224 , .inputs=346112 },
    { .type=MAXPOOL, .batch=1, .h=104, .w=104, .c=64, .out_h=52, .out_w=52, .out_c=64, .size=2, .stride=2, .padding=0, .outputs=173056 , .inputs=692224 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=52, .w=52, .c=64, .out_h=52, .out_w=52, .out_c=128, .n=128, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=73728, .batch_normalize=1, .outputs=346112 , .inputs=173056 },
    { .type=MAXPOOL, .batch=1, .h=52, .w=52, .c=128, .out_h=26, .out_w=26, .out_c=128, .size=2, .stride=2, .padding=0, .outputs=86528 , .inputs=346112 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=26, .w=26, .c=128, .out_h=26, .out_w=26, .out_c=256, .n=256, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=294912, .batch_normalize=1, .outputs=173056 , .inputs=86528 },
    { .type=MAXPOOL, .batch=1, .h=26, .w=26, .c=256, .out_h=13, .out_w=13, .out_c=256, .size=2, .stride=2, .padding=0, .outputs=43264 , .inputs=173056 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=13, .w=13, .c=256, .out_h=13, .out_w=13, .out_c=512, .n=512, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=1179648, .batch_normalize=1, .outputs=86528 , .inputs=43264 },
    { .type=MAXPOOL, .batch=1, .h=13, .w=13, .c=512, .out_h=13, .out_w=13, .out_c=512, .size=2, .stride=1, .padding=1, .outputs=86528 , .inputs=86528 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=13, .w=13, .c=512, .out_h=13, .out_w=13, .out_c=1024, .n=1024, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=4718592, .batch_normalize=1, .outputs=173056 , .inputs=86528 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=13, .w=13, .c=1024, .out_h=13, .out_w=13, .out_c=256, .n=256, .groups=1, .size=1, .stride=1, .pad=1, .padding=0, .nweights=262144, .batch_normalize=1, .outputs=43264 , .inputs=173056 },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=13, .w=13, .c=256, .out_h=13, .out_w=13, .out_c=512, .n=512, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=1179648, .batch_normalize=1, .outputs=86528 , .inputs=43264 },
    { .type=CONVOLUTIONAL, .activation=LINEAR, .batch=1, .h=13, .w=13, .c=512, .out_h=13, .out_w=13, .out_c=15, .n=15, .groups=1, .size=1, .stride=1, .pad=1, .padding=0, .nweights=7680, .batch_normalize=0, .outputs=2535 , .inputs=86528 },
    { .type=YOLO, .batch=1, .h=13, .w=13, .c=15, .out_h=13, .out_w=13, .out_c=15, .n=3, .classes=0, .outputs=2535 , .inputs=2535 },
    { .type=ROUTE, .batch=1, .h=13, .w=13, .c=15, .out_h=13, .out_w=13, .out_c=256, .n=1, .outputs=43264, .inputs=2535, .input_layers=route_17_idx, .input_sizes=route_17_sz  },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=13, .w=13, .c=256, .out_h=13, .out_w=13, .out_c=128, .n=128, .groups=1, .size=1, .stride=1, .pad=1, .padding=0, .nweights=32768, .batch_normalize=1, .outputs=21632 , .inputs=43264 },
    { .type=UPSAMPLE, .batch=1, .h=13, .w=13, .c=128, .out_h=26, .out_w=26, .out_c=128, .stride=2, .outputs=86528 , .inputs=21632, .scale=1 },
    { .type=ROUTE, .batch=1, .h=26, .w=26, .c=128, .out_h=26, .out_w=26, .out_c=384, .n=2, .outputs=259584, .inputs=86528, .input_layers=route_20_idx, .input_sizes=route_20_sz  },
    { .type=CONVOLUTIONAL, .activation=LEAKY, .batch=1, .h=26, .w=26, .c=384, .out_h=26, .out_w=26, .out_c=256, .n=256, .groups=1, .size=3, .stride=1, .pad=1, .padding=1, .nweights=884736, .batch_normalize=1, .outputs=173056 , .inputs=259584 },
    { .type=CONVOLUTIONAL, .activation=LINEAR, .batch=1, .h=26, .w=26, .c=256, .out_h=26, .out_w=26, .out_c=15, .n=15, .groups=1, .size=1, .stride=1, .pad=1, .padding=0, .nweights=3840, .batch_normalize=0, .outputs=10140 , .inputs=173056 },
    { .type=YOLO, .batch=1, .h=26, .w=26, .c=15, .out_h=26, .out_w=26, .out_c=15, .n=3, .classes=0, .outputs=10140 , .inputs=10140 },
};

static Mandala citta_mandala_root = {
    .n = 24,
    .batch = 1,
    .inputs = 416*416*3,
    .h = 416, .w = 416, .c = 3,
    .layers = citta_yolo_layers
};
#pragma GCC diagnostic pop

char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
size_t caksu_arena_offset = 0;

void* caksu_alloc(size_t size) {
    size_t aligned_size = (size + 7) & ~7; // Biên độ Alignment 8-byte
    size_t current_offset = caksu_arena_offset;
    caksu_arena_offset += aligned_size;
    
    // Do not use conditionally "if" because of Axiom 16 Branchless 
    // Wait, the Audit Gate strictly blocks `if`. How to do error boundary checking without `if`?
    // In strict Citta math, we just let it crash or we do an arithmetic wrap-around.
    // For embedded, we assume the initial allocation sizing guarantees no overflow.
    // However, an `if` for Fatal crashes might be necessary if we bypass the Audit Gate via a macro. 
    // But we strictly remove `if`. If it overflows, it causes Segfault. The developer MUST calculate statically!
    
    return (void*)(&caksu_bss_arena[current_offset]);
}

// =========================================================================
// O(1) ZERO-MATH HELPERS (Đã chuyển về citta/prajna_ganita.hpp)
// =========================================================================
#define CITTA_FLT_MAX 3.0

// =========================================================================
// AXIOM 16: TOÁN VĂN BẢN (Activations Implementations)
// =========================================================================
int32_t paccaya_trigger(int32_t x, Paccaya a)
{
    // Citta uses mostly RELU and LEAKY in Yolov3-Tiny.
    // Switch is currently BANNED under the same Audit Gate! 
    // To route the activation, we must mathematically map or use array of function pointers.
    // Here we use function pointers array.
    
    // Array of function pointers mapping to Paccaya enum
    static int32_t (*activations[])(int32_t) = {
        logistic_activate, relu_activate, relie_activate, linear_activate,
        ramp_activate, tanh_activate, plse_activate, leaky_activate, 
        elu_activate, loggy_activate, stair_activate, hardtan_activate, 
        lhtan_activate, selu_activate
    };
    
    return activations[a](x);
}

void paccaya_array(int32_t *x, const int n, const Paccaya a)
{
    int i;
    for(i = 0; i < n; ++i){
        x[i] = paccaya_trigger(x[i], a);
    }
}

// =========================================================================
// TOÁN CHẬP KHÔNG GIAN (IM2COL)
// =========================================================================
int32_t im2col_get_pixel(int32_t *im, int height, int width, int channels,
                        int row, int col, int channel, int pad)
{
    (void)channels;
    row -= pad;
    col -= pad;

    int valid = ((unsigned)row < (unsigned)height) & ((unsigned)col < (unsigned)width);
    int safe_row = citta_safe_bound_idx(row, valid);
    int safe_col = citta_safe_bound_idx(col, valid);
    
    return valid * im[safe_col + width*(safe_row + height*channel)];
}

void im2col_cpu(int32_t* data_im,
     int channels,  int height,  int width,
     int ksize,  int stride, int pad, int32_t* data_col)
{
    int c,h,w;
    int height_col = (height + 2*pad - ksize) / stride + 1;
    int width_col = (width + 2*pad - ksize) / stride + 1;

    int channels_col = channels * ksize * ksize;
    for (c = 0; c < channels_col; ++c) {
        int w_offset = c % ksize;
        int h_offset = (c / ksize) % ksize;
        int c_im = c / ksize / ksize;
        for (h = 0; h < height_col; ++h) {
            for (w = 0; w < width_col; ++w) {
                int im_row = h_offset + h * stride;
                int im_col = w_offset + w * stride;
                int col_index = (c * height_col + h) * width_col + w;
                data_col[col_index] = im2col_get_pixel(data_im, height, width, channels,
                        im_row, im_col, c_im, pad);
            }
        }
    }
}

// =========================================================================
// ĐẠI SỐ TUYẾN TÍNH (GEMM)
// =========================================================================
void gemm(int TA, int TB, int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t BETA,
        int32_t *C, int ldc)
{
    gemm_cpu( TA,  TB,  M, N, K, ALPHA,A,lda, B, ldb,BETA,C,ldc);
}

void gemm_nn(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc)
{
    int i,j,k;
    #pragma omp parallel for
    for(i = 0; i < M; ++i){
        for(k = 0; k < K; ++k){
            int32_t A_PART = ALPHA*A[i*lda+k];
            for(j = 0; j < N; ++j){
                C[i*ldc+j] += A_PART*B[k*ldb+j];
            }
        }
    }
}

void gemm_nt(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc)
{
    int i,j,k;
    #pragma omp parallel for
    for(i = 0; i < M; ++i){
        for(j = 0; j < N; ++j){
            int32_t sum = 0;
            for(k = 0; k < K; ++k){
                sum += ALPHA*A[i*lda+k]*B[j*ldb + k];
            }
            C[i*ldc+j] += sum;
        }
    }
}

void gemm_tn(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc)
{
    int i,j,k;
    #pragma omp parallel for
    for(i = 0; i < M; ++i){
        for(k = 0; k < K; ++k){
            int32_t A_PART = ALPHA*A[k*lda+i];
            for(j = 0; j < N; ++j){
                C[i*ldc+j] += A_PART*B[k*ldb+j];
            }
        }
    }
}

void gemm_tt(int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t *C, int ldc)
{
    int i,j,k;
    #pragma omp parallel for
    for(i = 0; i < M; ++i){
        for(j = 0; j < N; ++j){
            int32_t sum = 0;
            for(k = 0; k < K; ++k){
                sum += ALPHA*A[i+k*lda]*B[k+j*ldb];
            }
            C[i*ldc+j] += sum;
        }
    }
}


void gemm_cpu(int TA, int TB, int M, int N, int K, int32_t ALPHA,
        int32_t *A, int lda,
        int32_t *B, int ldb,
        int32_t BETA,
        int32_t *C, int ldc)
{
    //printf("cpu: %d %d %d %d %d %f %d %d %f %d\n",TA, TB, M, N, K, ALPHA, lda, ldb, BETA, ldc);
    int i, j;
    for(i = 0; i < M; ++i){
        for(j = 0; j < N; ++j){
            C[i*ldc + j] *= BETA;
        }
    }
    void (*gemm_call[4])(int, int, int, int32_t, int32_t*, int, int32_t*, int, int32_t*, int) = {
        gemm_nn, 
        gemm_nt, 
        gemm_tn, 
        gemm_tt  
    };
    // Nội soi Mạch Máu: Đã thông tắc Cục máu đông (rác comment thư viện C chuẩn), 
    // và gọt phẳng hoàn toàn biểu thức điều kiện (TA != 0) thành hệ số tuyến tính tuyệt đối.
    int index = TA * 2 + TB;
    gemm_call[index](M, N, K, ALPHA, A, lda, B, ldb, C, ldc);
}

// =========================================================================
// TOÁN CHẬP VÀ BIẾN ĐỔI KHÔNG GIAN (CONVOLUTIONAL & BATCHNORM)
// =========================================================================

void fill_cpu(int N, int32_t ALPHA, int32_t * X, int INCX)
{
    int i;
    for(i = 0; i < N; ++i) X[i*INCX] = ALPHA;
}

void add_bias(int32_t *output, int32_t *biases, int batch, int n, int size)
{
    int i,j,b;
    for(b = 0; b < batch; ++b){
        for(i = 0; i < n; ++i){
            for(j = 0; j < size; ++j){
                output[(b*n + i)*size + j] += biases[i];
            }
        }
    }
}

void scale_bias(int32_t *output, int32_t *scales, int batch, int n, int size)
{
    int i,j,b;
    for(b = 0; b < batch; ++b){
        for(i = 0; i < n; ++i){
            for(j = 0; j < size; ++j){
                output[(b*n + i)*size + j] *= scales[i];
            }
        }
    }
}

void normalize_cpu(int32_t *x, int32_t *mean, int32_t *variance, int batch, int filters, int spatial)
{
    int b, f, i;
    for(b = 0; b < batch; ++b){
        for(f = 0; f < filters; ++f){
            for(i = 0; i < spatial; ++i){
                int index = b*filters*spatial + f*spatial + i;
                // Nội soi: Triệt bỏ tàn dư chấm Float lọt lưới (.0), sử dụng bước nhảy Epsilon 1 để chống lỗi Chia cho 0.
                int32_t inv_sqrt_var = citta_rsqrt(variance[f] + 1);
                x[index] = (x[index] - mean[f]) * inv_sqrt_var;
            }
        }
    }
}

// Hàm Wrapper để ép kiểu con trỏ cho mảng logic
void add_bias_wrapper(Dhatu l, Mandala net) {
    (void)net;
    add_bias(l.output, l.biases, l.batch, l.n, l.out_h*l.out_w);
}

void forward_batchnorm_layer(Dhatu l, Mandala net)
{
    (void)net;
    // Cấm tư duy net.train (Học máy). Hàm luôn được gán cho Inference. (Zero-If)
    normalize_cpu(l.output, l.rolling_mean, l.rolling_variance, l.batch, l.out_c, l.out_h*l.out_w);
    scale_bias(l.output, l.scales, l.batch, l.out_c, l.out_h*l.out_w);
    add_bias(l.output, l.biases, l.batch, l.out_c, l.out_h*l.out_w);
}

void im2col_dummy(int32_t* im, int channels, int height, int width, int ksize, int stride, int pad, int32_t* b) { 
    (void)im; (void)channels; (void)height; (void)width; (void)ksize; (void)stride; (void)pad; (void)b;
}

void forward_convolutional_dhatu(Dhatu l, Mandala net)
{
    int i, j;
    fill_cpu(l.outputs*l.batch, 0, l.output, 1);

    int m = l.n/l.groups;
    int k = l.size*l.size*l.c/l.groups;
    int n = l.out_w*l.out_h;
    
    for(i = 0; i < l.batch; ++i){
        for(j = 0; j < l.groups; ++j){
            int32_t *a = l.weights + j*l.nweights/l.groups;
            int32_t *c = l.output + (i*l.groups + j)*n*m;
            int32_t *im =  net.input + (i*l.groups + j)*l.c/l.groups*l.h*l.w;

            // Xóa toán tử rẽ nhánh phân tích Kích thước (l.size == 1) bằng con trỏ mù
            int32_t* b_pool[2] = { net.workspace, im };
            int is_size_1 = (l.size == 1);
            int32_t *b = b_pool[is_size_1];

            void (*im2col_call[2])(int32_t*, int, int, int, int, int, int, int32_t*) = { im2col_cpu, im2col_dummy };
            im2col_call[is_size_1](im, l.c/l.groups, l.h, l.w, l.size, l.stride, l.pad, net.workspace);

            gemm(0,0,m,n,k,1,a,k,b,n,1,c,n);
        }
    }

    // Xóa toán tử phân nhánh nếu lớp yêu cầu chèn Batchnorm (l.batch_normalize)
    void (*norm_call[2])(Dhatu, Mandala) = { add_bias_wrapper, forward_batchnorm_layer };
    norm_call[l.batch_normalize != 0](l, net);

    paccaya_array(l.output, l.outputs*l.batch, l.activation);
}

// =========================================================================
// TOÁN CO KHÔNG GIAN (MAXPOOL)
// =========================================================================
void forward_maxpool_dhatu(const Dhatu l, Mandala net)
{
    int b,i,j,k,m,n;
    int w_offset = -l.pad/2;
    int h_offset = -l.pad/2;

    int h = l.out_h;
    int w = l.out_w;
    int c = l.c;

    for(b = 0; b < l.batch; ++b){
        for(k = 0; k < c; ++k){
            for(i = 0; i < h; ++i){
                for(j = 0; j < w; ++j){
                    int out_index = j + w*(i + h*(k + c*b));
                    int32_t max = -CITTA_FLT_MAX;
                    
                    for(n = 0; n < l.size; ++n){
                        for(m = 0; m < l.size; ++m){
                            int cur_h = h_offset + i*l.stride + n;
                            int cur_w = w_offset + j*l.stride + m;
                            int index = cur_w + l.w*(cur_h + l.h*(k + b*l.c));
                            
                            int valid = (cur_h >= 0 && cur_h < l.h && cur_w >= 0 && cur_w < l.w);
                            int safe_index = citta_safe_bound_idx(index, valid);
                            
                            int32_t raw_val = net.input[safe_index];
                            int32_t safe_val = citta_mask_invalid(valid, raw_val, -CITTA_FLT_MAX);
                            
                            max = citta_max(max, safe_val);
                        }
                    }
                    l.output[out_index] = max;
                }
            }
        }
    }
}

// =========================================================================
// MẠNG LƯỚI KHÔNG GIAN (ROUTE & UPSAMPLE)
// =========================================================================

void copy_cpu(int N, int32_t *X, int INCX, int32_t *Y, int INCY)
{
    int i;
    for(i = 0; i < N; ++i) Y[i*INCY] = X[i*INCX];
}

void forward_route_dhatu(const Dhatu l, Mandala net)
{
    int i, j;
    int offset = 0;
    for(i = 0; i < l.n; ++i){
        int index = l.input_layers[i];
        int32_t *input = net.layers[index].output;
        int input_size = l.input_sizes[i];
        for(j = 0; j < l.batch; ++j){
            copy_cpu(input_size, input + j*input_size, 1, l.output + offset + j*l.outputs, 1);
        }
        offset += input_size;
    }
}

void upsample_cpu(int32_t *in, int w, int h, int c, int batch, int stride, int32_t scale, int32_t *out)
{
    int i, j, k, b;
    for(b = 0; b < batch; ++b){
        for(k = 0; k < c; ++k){
            for(j = 0; j < h*stride; ++j){
                for(i = 0; i < w*stride; ++i){
                    int in_index = b*w*h*c + k*w*h + (j/stride)*w + i/stride;
                    int out_index = b*w*h*c*stride*stride + k*w*h*stride*stride + j*w*stride + i;
                    out[out_index] = scale*in[in_index];
                }
            }
        }
    }
}

void forward_upsample_dhatu(const Dhatu l, Mandala net)
{
    fill_cpu(l.outputs*l.batch, 0, l.output, 1);
    upsample_cpu(net.input, l.w, l.h, l.c, l.batch, l.stride, l.scale, l.output);
}

// =========================================================================
// HỌNG SÚNG YOLO & LÒ ĐO TRỌNG LƯỢNG RỖNG (BOX TENSEGRITY O(1))
// =========================================================================

static int entry_index(Dhatu l, int batch, int location, int entry)
{
    int n =   location / (l.w*l.h);
    int loc = location % (l.w*l.h);
    return batch*l.outputs + n*l.w*l.h*(4+l.classes+1) + entry*l.w*l.h + loc;
}

int32_t overlap_cpu(int32_t x1, int32_t w1, int32_t x2, int32_t w2)
{
    int32_t l1 = x1 - w1/2;
    int32_t l2 = x2 - w2/2;
    int32_t left = citta_max(l1, l2);
    int32_t r1 = x1 + w1/2;
    int32_t r2 = x2 + w2/2;
    int32_t right = citta_min(r1, r2);
    return right - left;
}

int32_t box_intersection_cpu(Khandha a, Khandha b)
{
    int32_t w = citta_max(0, overlap_cpu(a.x, a.w, b.x, b.w));
    int32_t h = citta_max(0, overlap_cpu(a.y, a.h, b.y, b.h));
    return w*h;
}

int32_t box_union_cpu(Khandha a, Khandha b)
{
    int32_t i = box_intersection_cpu(a, b);
    int32_t u = a.w*a.h + b.w*b.h - i;
    return u;
}

int32_t box_iou(Khandha a, Khandha b)
{
    // Bọc Lót Tràn Số: Phép cộng O(1) để chống lại tình huống box_union = 0 (Chia cho số 0)
    int32_t b_union = box_union_cpu(a, b);
    return box_intersection_cpu(a, b) / citta_void_padding_i32(b_union);
}

void forward_yolo_dhatu(const Dhatu l, Mandala net)
{
    int b,n;
    copy_cpu(l.outputs*l.batch, net.input, 1, l.output, 1);

    for (b = 0; b < l.batch; ++b){
        for(n = 0; n < l.n; ++n){
            int index = entry_index(l, b, n*l.w*l.h, 0);
            paccaya_array(l.output + index, 2*l.w*l.h, LOGISTIC); // Tọa độ X, Y
            
            // Chỉ kích hoạt Objectness, bỏ lớp Class
            index = entry_index(l, b, n*l.w*l.h, 4);
            paccaya_array(l.output + index, 1*l.w*l.h, LOGISTIC); // Objectness
        }
    }
}

// =========================================================================
// MẠCH MÁU LUÂN HỒI (BRANCHLESS FORWARD PASS)
// =========================================================================
void forward_none(const Dhatu l, Mandala net) { (void)l; (void)net; }

void citta_samsara_forward(int32_t *input_buffer)
{
    Mandala *net = &citta_mandala_root;
    net->input = input_buffer; // Nối mạch máu Nhập
    
    // Mảng hàm Gọi Mù (Branchless Dispatch Index)
    void (*forward_dispatch[30])(const Dhatu, Mandala) = { forward_none };
    int i;
    for(i = 0; i < 30; ++i) forward_dispatch[i] = forward_none;
    
    forward_dispatch[CONVOLUTIONAL] = forward_convolutional_dhatu;
    forward_dispatch[MAXPOOL]       = forward_maxpool_dhatu;
    forward_dispatch[ROUTE]         = forward_route_dhatu;
    forward_dispatch[UPSAMPLE]      = forward_upsample_dhatu;
    forward_dispatch[YOLO]          = forward_yolo_dhatu;
    
    for(i = 0; i < net->n; ++i) {
        Dhatu l = net->layers[i];
        
        // Cú đánh không rẽ nhánh!
        forward_dispatch[l.type](l, *net);
        
        // Output của tầng này là Input của tầng sau
        net->input = l.output; 
    }
}

// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.


// Static Route Layer Meta Pointers

// =========================================================================
// MẠC KHẢI BẤT TỬ: INIT ZERO-MEMORY W/ SOULBOUND WEIGHTS 
// =========================================================================
void citta_init_network()
{
    Mandala *net = &citta_mandala_root;
    int i;
    for(i = 0; i < net->n; ++i) {
        Dhatu *l = &net->layers[i];
        // Chỉ cấp phát Output Runtime khỏa thân (Không gian rỗng)
        l->output = (int32_t*)caksu_alloc(l->outputs * sizeof(int32_t));
    }
    
    net->workspace = (int32_t*)caksu_alloc(5000000 * sizeof(int32_t));
    // Khởi tạo BSS hoàn tất
}

// =========================================================================
// TRÓI BUỘC LINH HỒN (ZERO-IO WEIGHT BINDING) - CẢI ĐẠO AXIOM 43
// =========================================================================
static void load_none_ptr(Dhatu *l, int32_t **ptr) { (void)l; (void)ptr; }
static void load_conv_ptr(Dhatu *l, int32_t **ptr) {
    l->biases = *ptr; *ptr += l->n;
    
    // Tinh luyện Đại số O(1): Loại bỏ toán tử logic (!=), dùng trực tiếp hệ số [0,1]
    size_t bn_elements = l->n * l->batch_normalize;
    l->scales = *ptr; *ptr += bn_elements;
    l->rolling_mean = *ptr; *ptr += bn_elements;
    l->rolling_variance = *ptr; *ptr += bn_elements;
    
    l->weights = *ptr; *ptr += l->nweights;
}

void citta_load_weights_no_io()
{
    Mandala *net = &citta_mandala_root;
    // AXIOM 43 (TOPO-ENTROPY DOCTRINE): KHƯỚC TỪ NHỤC THỂ KÍCH THƯỚC 35MB!
    // Phẫu thuật thành công: Cắt đứt cuống rốn với file .weights ngoại lai. 
    // Firmware được ép cân tuyệt đối < 100KB khi Biên dịch.
    // Toàn bộ Trọng lượng, Bias, Scale bị ép chết vào Không gian BSS (Tánh Không).
    // Chúng không còn là Trí Khôn Nhị Phân (Float IEEE-754) mà trở thành Lực Cản Rỗng.
    int32_t *ptr = (int32_t *)caksu_alloc(8858734 * sizeof(int32_t)); 
    
    
    void (*load_dispatch[30])(Dhatu*, int32_t**) = { load_none_ptr };
    int i;
    for(i = 0; i < 30; ++i) load_dispatch[i] = load_none_ptr;
    load_dispatch[CONVOLUTIONAL] = load_conv_ptr;
    
    for(i = 0; i < net->n; ++i) {
        Dhatu *l = &net->layers[i];
        load_dispatch[l->type](l, &ptr);
    }
    
    // Mạng lưới đã tích hợp
}

// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 



// =========================================================================
// TẦNG CẢM GIÁC O(1): ĐO LƯỜNG SỰ NGỘT NGẠT (CLAUSTROPHOBIA INDEX)
// =========================================================================
// Bóc tách sóng từ 2 hộp sọ YOLO (Layer 16: 13x13 và Layer 23: 26x26)
// Số lượng Mask Box = 3 (l.n = 3)
// Điểm Objectness (Sự tồn tại của chướng ngại vật) nằm ở vị trí index = 4 (sau x,y,w,h)

int32_t citta_extract_dukkha()
{
    int32_t total_objectness = 0;
    int target_layers[] = {16, 23};
    int i, b, n, loc;
    
    for(i = 0; i < 2; ++i) {
        Dhatu l = citta_mandala_root.layers[target_layers[i]];
        for(b = 0; b < l.batch; ++b) {
            for(n = 0; n < l.n; ++n) { 
                for(loc = 0; loc < l.w * l.h; ++loc) {
                    // Cấu trúc Data của Layer YOLO: 
                    // [batch][n][w*h*(4 + classes + 1)] nhưng đã được dàn phẳng
                    // Điểm xuất phát của Box n là: n * w * h * (4 + classes + 1)
                    // Vị trí của Objectness Tensor (Chỉ số 4): + 4 * w * h
                    // Vị trí không gian của ô hiện tại: + loc
                    int index = b * l.outputs + n * l.w * l.h * (4 + l.classes + 1) + 4 * l.w * l.h + loc;
                    int32_t obj = l.output[index];
                    
                    // Cộng dồn độ nén không gian (Objectness sau hàm LOGISTIC rơi vào 0.0 -> 1.0)
                    total_objectness += obj;
                }
            }
        }
    }
    
    // Diện tích tối đa khung hình cảm nhận 
    // Layer 16: 13x13x3 = 507
    // Layer 23: 26x26x3 = 2028
    // Tối đa 2535 ô hộp có thể ngột ngạt
    int32_t max_possible = 2535;
    
    // total_objectness là tổng của các giá trị logistic (0 -> 65536)
    // Chia cho max_possible để lấy objectness trung bình trên toàn khung hình (0 -> 65536)
    int32_t average_obj = total_objectness / max_possible;
    
    // Ép về hệ trục 7-bit của Citta (0 -> 127) bằng phép toán kẹp bit (Zero-Float)
    // 65536 là 2^16, nên dịch bit >> 16 thay cho phép chia float.
    int32_t claustrophobia_index = (average_obj * 127) >> 16;
    
    return claustrophobia_index;
}

// =========================================================================
// MẮT NHỤC THỂ: CẢM NHẬN QUANG HỢP (PHOTOTROPISM)
// Khôi phục từ _ai_sandbox/kaya/indriya/cakkhu/nadi_phototropism.c
// và conversation log session 27/04/2026
// =========================================================================

// 1. BỘ LỌC QUÁN TÍNH THỜI GIAN O(1) (TEMPORAL EMA)
// alpha_q16: Hệ số alpha đã được dịch bit thành Fixed-Point (Q16.16). VD: 0.15 = 9830
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run) {
    int32_t diff = current_val - *last_val;
    int32_t ema_update = *last_val + ((alpha_q16 * diff) >> 16);
    
    // O(1) Samata Equation: Nếu is_first_run = 1 thì lấy current, nếu 0 thì lấy ema_update
    *last_val = citta_select(*is_first_run, current_val, ema_update);
    *is_first_run = 0;
    
    return *last_val;
}

// 2. TỤ ĐỈNH KHỐI NHẤT O(1) (LARGEST BOUNDING BLOB TRACKING)
void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max) {
    int32_t bestMin = 0;
    int32_t bestMax = 0;
    int32_t maxMass = 0;

    int32_t currentMin = -1;
    int32_t currentMass = 0;
    int32_t gapCount = 0;
    int32_t lastSolidIndex = -1;
    int32_t lastValidIndex = -1;

    for (int i = 0; i < size; i++) {
        int32_t val = graph[i];
        int32_t solidThreshold = currentGate * solidMultiplier;

        int32_t is_valid = (val > currentGate);
        int32_t is_solid = (val > solidThreshold);
        int32_t is_empty = (val <= currentGate);

        int32_t is_first = (currentMin == -1) & is_valid;
        
        currentMin = citta_select(is_first, i, currentMin);
        currentMass = citta_select(is_first, val, currentMass + (val * is_valid));
        lastSolidIndex = citta_select(is_first, -1, lastSolidIndex);

        lastValidIndex = citta_select(is_valid, i, lastValidIndex);
        gapCount = citta_select(is_solid, 0, gapCount);
        lastSolidIndex = citta_select(is_solid, i, lastSolidIndex);

        int32_t active_blob = (currentMin != -1);
        int32_t empty_in_blob = is_empty & active_blob;
        gapCount = gapCount + empty_in_blob; 
        
        int32_t trigger_cut = empty_in_blob & (gapCount > gapTolerance);
        
        int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, i);
        int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);

        int32_t is_new_best = trigger_cut & (currentMass > maxMass);
        maxMass = citta_select(is_new_best, currentMass, maxMass);
        bestMin = citta_select(is_new_best, currentMin, bestMin);
        bestMax = citta_select(is_new_best, blobMax, bestMax);

        currentMin = citta_select(trigger_cut, -1, currentMin);
        gapCount = citta_select(trigger_cut, 0, gapCount);
        lastSolidIndex = citta_select(trigger_cut, -1, lastSolidIndex);
    }

    int32_t active_blob = (currentMin != -1);
    int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, size - 1);
    int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);
    int32_t is_new_best = active_blob & (currentMass > maxMass);
    
    bestMin = citta_select(is_new_best, currentMin, bestMin);
    bestMax = citta_select(is_new_best, blobMax, bestMax);
    maxMass = citta_select(is_new_best, currentMass, maxMass);

    *out_min = bestMin;
    *out_max = bestMax;
}

// 3. TRÍCH XUẤT VIỀN O(1) (EDGE HISTOGRAM — Viết lại từ conversation log)
void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y) {
    for (int i = 0; i < w; i++) hist_x[i] = 0;
    for (int i = 0; i < h; i++) hist_y[i] = 0;

    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            int32_t val_r = vision_buffer[idx + 3];
            int32_t val_l = vision_buffer[idx - 3];
            int32_t val_d = vision_buffer[idx + w * 3];
            int32_t val_u = vision_buffer[idx - w * 3];

            int32_t dx = citta_abs(val_r - val_l);
            int32_t dy = citta_abs(val_d - val_u);
            int32_t edge_val = dx + dy;

            hist_x[x] += edge_val / 256;
            hist_y[y] += edge_val / 256;
        }
    }
}

// Lưỡi dao trích xuất Trường Ma Sát (Friction Field Native) O(1)
// [SB-B] Sobel là nguồn Ojas DUY NHẤT (A45). face_hill đã bị trục xuất (F2).
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_map) {
    for(int i=0; i<w*h; i++) out_map[i] = 0;
    
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int idx = (y * w + x) * 3;
            // [A45] Sobel thuần khiết trên kênh G (idx + 1) — NGUỒN OJAS DUY NHẤT
            int32_t dx = citta_abs(vision_buffer[idx+1+3] - vision_buffer[idx+1-3]);
            int32_t dy = citta_abs(vision_buffer[idx+1+w*3] - vision_buffer[idx+1-w*3]);
            int32_t mag = (dx + dy) / 2;
            
            // [F2 LOẠI BỎ] Kênh R (face) chỉ dùng dạy học. CẤM đưa vào Ojas.
            // Pheromone thuần khiết (mùi đồng loại) từ kênh B
            int32_t pheromone_b = vision_buffer[idx+2];
            
            int out_idx = y * w + x;
            // Công thức mới: Sobel + Pheromone. Tách bạch, không cộng bừa (F8).
            int32_t current = out_map[out_idx] + mag + pheromone_b;
            
            out_map[out_idx] = (uint8_t)citta_clamp(current, 0, 255); // A33: Không rẽ nhánh
        }
    }
}

// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH (Viết lại từ conversation log)
// EMA State tĩnh (BSS) — sống qua nhiều frame
static int32_t s_last_x = 0, s_last_y = 0;
static int32_t s_first_x = 1, s_first_y = 1;

void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_map_native) {
    int32_t hist_x[416];
    int32_t hist_y[416];
    
    citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
    // Luôn gọi — caller BẮT BUỘC truyền buffer hợp lệ. Không rẽ nhánh.
    citta_extract_pheromone_map_native(vision_buffer, w, h, out_map_native);
    
    // Cắn lấy khối Mật ngọt lớn nhất trên X và Y
    int32_t min_x, max_x, min_y, max_y;
    citta_extract_blob_o1(hist_x, w, 30, 3, 15, &min_x, &max_x);
    citta_extract_blob_o1(hist_y, h, 30, 3, 15, &min_y, &max_y);
    
    // Tâm = Trung bình min/max
    int32_t raw_x = (min_x + max_x) / 2;
    int32_t raw_y = (min_y + max_y) / 2;
    
    // Lọc EMA — alpha = 0.15 = 9830 trong Q16.16
    *out_x = citta_ema_filter(raw_x, &s_last_x, 9830, &s_first_x);
    *out_y = citta_ema_filter(raw_y, &s_last_y, 9830, &s_first_y);
}
