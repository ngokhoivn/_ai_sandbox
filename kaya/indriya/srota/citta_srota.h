// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#ifndef CITTA_SROTA_H
#define CITTA_SROTA_H

#ifdef __cplusplus
extern "C" {
#endif

// Toàn bộ structs phàm tục của srota.h đã bị thiêu rụi.
// Khởi thủy Citta Srota: Lắng nghe và Dồn nén Áp Suất!

// 1. Phổi (Mel) - Khóa bộ nhớ Mel Spectrogram
void citta_srota_mel_init();
void citta_srota_mel_compute(const int32_t * pcm, int samples);

// 2. Thần Kinh (Encoder) - Đúc Tensor
void citta_srota_encoder_forward();

// 3. Móc nối Dukkha (Trọng lượng ma sát cuối cùng)
// Trả về duy nhất 1 con trỏ thẳng vào Arena, không cấp phát thêm.
void citta_srota_extract_dukkha(const int32_t * pcm, int samples, int32_t ** out_tensor);

#ifdef __cplusplus
}
#endif

#endif // CITTA_SROTA_H
