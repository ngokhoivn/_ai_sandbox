// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "kaya/alaya/prana/dhatu_tang_phu.h"

// ☸️ ALAYA MEMORY POOL: BẢN LƯU TRỮ VĨNH CỬU
// Toàn bộ State/Static của thế giới bên ngoài (Indriya) đã bị tịch thu và đưa về đây.

extern "C" {

// 1. TÀI SẢN CỦA RUPA KHANDHA (THÂN)
unsigned char alaya_rupa_arena[50 * 1024 * 1024]; // KAYA_MAHABHUTA_SIZE
unsigned long alaya_karma_offset = 0;
unsigned char alaya_rupa_karma_fatal = 0;

// 2. TÀI SẢN CỦA CAKSU (MẮT)
unsigned int caksu_rnd_state = 123456789;

// 2.5 TÀI SẢN CỦA PRATITYA (DUYÊN KHỞI MẠNG NEURAL)
#include "kaya/indriya/kamma/pratitya_samutpada.h"
vinnana_vessel_t alaya_g_kamma_tensors[1000];
unsigned long alaya_g_num_tensors = 0;
sankhara_node_t alaya_g_kamma_operators[500];
unsigned long alaya_g_num_operators = 0;

// 3. TÀI SẢN CỦA SROTA C (TAI)
unsigned char alaya_s_rakta_arena[80 * 3000];
short alaya_fft_in[400];
short alaya_fft_out[800];
short alaya_s_samples_padded_arena[480000 + 4000];
short alaya_s_inp_mel_arena[80 * 3000];

} // extern "C"

// 4. TÀI SẢN CỦA SROTA C++ (YANTRA/BHAVA)
// Struct C++ không thể bọc extern "C" nếu có std::vector nội bộ
#include "kaya/indriya/srota/srota_antara.h"
srota_bhava alaya_s_global_bhava;
