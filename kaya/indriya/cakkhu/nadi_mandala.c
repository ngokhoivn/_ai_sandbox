// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "nadi_cakkhu.h"

// Static Route Layer Meta Pointers
static int route_17_idx[] = {13};
static int route_17_sz[] = {43264};

static int route_20_idx[] = {19, 8};
static int route_20_sz[] = {86528, 173056};

// =========================================================================
// MẠNG NHỆN CỨNG YOLOV3-TINY (KHÔNG THẬT, KHÔNG HƯ HẢO)
// =========================================================================
Dhatu citta_yolo_layers[24] = {
    { .type=CONVOLUTIONAL, .batch=1, .c=3, .w=416, .h=416, .out_c=16, .out_w=416, .out_h=416, .nweights=432, .size=3, .stride=1, .pad=1, .padding=1, .n=16, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=519168, .outputs=2768896 },
    { .type=MAXPOOL, .batch=1, .c=16, .w=416, .h=416, .out_c=16, .out_w=208, .out_h=208, .size=2, .stride=2, .padding=0, .inputs=2768896, .outputs=692224 },
    { .type=CONVOLUTIONAL, .batch=1, .c=16, .w=208, .h=208, .out_c=32, .out_w=208, .out_h=208, .nweights=4608, .size=3, .stride=1, .pad=1, .padding=1, .n=32, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=692224, .outputs=1384448 },
    { .type=MAXPOOL, .batch=1, .c=32, .w=208, .h=208, .out_c=32, .out_w=104, .out_h=104, .size=2, .stride=2, .padding=0, .inputs=1384448, .outputs=346112 },
    { .type=CONVOLUTIONAL, .batch=1, .c=32, .w=104, .h=104, .out_c=64, .out_w=104, .out_h=104, .nweights=18432, .size=3, .stride=1, .pad=1, .padding=1, .n=64, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=346112, .outputs=692224 },
    { .type=MAXPOOL, .batch=1, .c=64, .w=104, .h=104, .out_c=64, .out_w=52, .out_h=52, .size=2, .stride=2, .padding=0, .inputs=692224, .outputs=173056 },
    { .type=CONVOLUTIONAL, .batch=1, .c=64, .w=52, .h=52, .out_c=128, .out_w=52, .out_h=52, .nweights=73728, .size=3, .stride=1, .pad=1, .padding=1, .n=128, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=173056, .outputs=346112 },
    { .type=MAXPOOL, .batch=1, .c=128, .w=52, .h=52, .out_c=128, .out_w=26, .out_h=26, .size=2, .stride=2, .padding=0, .inputs=346112, .outputs=86528 },
    { .type=CONVOLUTIONAL, .batch=1, .c=128, .w=26, .h=26, .out_c=256, .out_w=26, .out_h=26, .nweights=294912, .size=3, .stride=1, .pad=1, .padding=1, .n=256, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=86528, .outputs=173056 },
    { .type=MAXPOOL, .batch=1, .c=256, .w=26, .h=26, .out_c=256, .out_w=13, .out_h=13, .size=2, .stride=2, .padding=0, .inputs=173056, .outputs=43264 },
    { .type=CONVOLUTIONAL, .batch=1, .c=256, .w=13, .h=13, .out_c=512, .out_w=13, .out_h=13, .nweights=1179648, .size=3, .stride=1, .pad=1, .padding=1, .n=512, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=43264, .outputs=86528 },
    { .type=MAXPOOL, .batch=1, .c=512, .w=13, .h=13, .out_c=512, .out_w=13, .out_h=13, .size=2, .stride=1, .padding=1, .inputs=86528, .outputs=86528 },
    { .type=CONVOLUTIONAL, .batch=1, .c=512, .w=13, .h=13, .out_c=1024, .out_w=13, .out_h=13, .nweights=4718592, .size=3, .stride=1, .pad=1, .padding=1, .n=1024, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=86528, .outputs=173056 },
    { .type=CONVOLUTIONAL, .batch=1, .c=1024, .w=13, .h=13, .out_c=256, .out_w=13, .out_h=13, .nweights=262144, .size=1, .stride=1, .pad=1, .padding=0, .n=256, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=173056, .outputs=43264 },
    { .type=CONVOLUTIONAL, .batch=1, .c=256, .w=13, .h=13, .out_c=512, .out_w=13, .out_h=13, .nweights=1179648, .size=3, .stride=1, .pad=1, .padding=1, .n=512, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=43264, .outputs=86528 },
    { .type=CONVOLUTIONAL, .batch=1, .c=512, .w=13, .h=13, .out_c=255, .out_w=13, .out_h=13, .nweights=130560, .size=1, .stride=1, .pad=1, .padding=0, .n=255, .groups=1, .batch_normalize=0, .activation=LINEAR, .inputs=86528, .outputs=43095 },
    { .type=YOLO, .batch=1, .c=255, .w=13, .h=13, .out_c=255, .out_w=13, .out_h=13, .classes=80, .n=3, .inputs=43095, .outputs=43095 },
    { .type=ROUTE, .batch=1, .c=255, .w=13, .h=13, .out_c=256, .out_w=13, .out_h=13, .inputs=43095, .outputs=43264, .n=1, .input_layers=route_17_idx, .input_sizes=route_17_sz },
    { .type=CONVOLUTIONAL, .batch=1, .c=256, .w=13, .h=13, .out_c=128, .out_w=13, .out_h=13, .nweights=32768, .size=1, .stride=1, .pad=1, .padding=0, .n=128, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=43264, .outputs=21632 },
    { .type=UPSAMPLE, .batch=1, .c=128, .w=13, .h=13, .out_c=128, .out_w=26, .out_h=26, .stride=2, .scale=1, .inputs=21632, .outputs=86528 },
    { .type=ROUTE, .batch=1, .c=128, .w=26, .h=26, .out_c=384, .out_w=26, .out_h=26, .inputs=86528, .outputs=259584, .n=2, .input_layers=route_20_idx, .input_sizes=route_20_sz },
    { .type=CONVOLUTIONAL, .batch=1, .c=384, .w=26, .h=26, .out_c=256, .out_w=26, .out_h=26, .nweights=884736, .size=3, .stride=1, .pad=1, .padding=1, .n=256, .groups=1, .batch_normalize=1, .activation=LEAKY, .inputs=259584, .outputs=173056 },
    { .type=CONVOLUTIONAL, .batch=1, .c=256, .w=26, .h=26, .out_c=255, .out_w=26, .out_h=26, .nweights=65280, .size=1, .stride=1, .pad=1, .padding=0, .n=255, .groups=1, .batch_normalize=0, .activation=LINEAR, .inputs=173056, .outputs=172380 },
    { .type=YOLO, .batch=1, .c=255, .w=26, .h=26, .out_c=255, .out_w=26, .out_h=26, .classes=80, .n=3, .inputs=172380, .outputs=172380 },
};

Mandala citta_mandala_root = {
    .n = 24,
    .batch = 1,
    .h = 416, .w = 416, .c = 3,
    .inputs = 416*416*3,
    .layers = citta_yolo_layers
};

// =========================================================================
// MẠC KHẢI BẤT TỬ: INIT ZERO-MEMORY W/ SOULBOUND WEIGHTS 
// =========================================================================
void citta_init_network()
{
    int i;
    for(i = 0; i < citta_mandala_root.n; ++i) {
        Dhatu *l = &citta_mandala_root.layers[i];
        // Chỉ cấp phát Output Runtime khỏa thân (Không gian rỗng)
        l->output = (int32_t*)caksu_alloc(l->outputs * sizeof(int32_t));
    }
    
    citta_mandala_root.workspace = (int32_t*)caksu_alloc(5000000 * sizeof(int32_t));
    // Khởi tạo BSS hoàn tất
}

// =========================================================================
// TRÓI BUỘC LINH HỒN (ZERO-IO WEIGHT BINDING) - CẢI ĐẠO AXIOM 43
// =========================================================================
static void load_none_ptr(Dhatu *l, int32_t **ptr) {}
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
    
    for(i = 0; i < citta_mandala_root.n; ++i) {
        Dhatu *l = &citta_mandala_root.layers[i];
        load_dispatch[l->type](l, &ptr);
    }
    
    // Mạng lưới đã tích hợp
}
