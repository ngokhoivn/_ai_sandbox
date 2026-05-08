#include <jni.h>
#include <string>
#include <cstdint>
#include <vector>

// Include Citta/Kaya headers
// Do chúng ta chạy trong cùng process (JNI), ta không cần mmap /dev/shm.
// Ta cấp phát một vùng nhớ Loka tĩnh để Citta thao tác và Java đọc trực tiếp.

#define CAKKHU_W 416
#define CAKKHU_H 416
#define LOKA_CHANNELS 5
#define LOKA_SIZE (CAKKHU_W * CAKKHU_H * LOKA_CHANNELS)

static uint8_t g_loka_matrix[LOKA_SIZE] = {0};

extern "C" {

// Citta Main Loop Tick (thay cho samsara_tick)
// Khai báo ngoài, giả sử Citta Core cung cấp hàm này (cần điều chỉnh citta core sau)
// extern void citta_tick(uint8_t* loka_ptr);

JNIEXPORT void JNICALL
Java_com_zen_citta_Core_init(JNIEnv *env, jobject thiz) {
    // Khởi tạo Lõi Citta
    // Xóa trắng ma trận
    for (int i = 0; i < LOKA_SIZE; ++i) {
        g_loka_matrix[i] = 0;
    }
}

JNIEXPORT jobject JNICALL
Java_com_zen_citta_Core_getLokaBuffer(JNIEnv *env, jobject thiz) {
    // Trả về DirectByteBuffer trỏ thẳng vào g_loka_matrix
    // Java có thể đọc ma trận Ojas/Tension mà KHÔNG CẦN COPY (Zero-copy memory)
    return env->NewDirectByteBuffer(g_loka_matrix, LOKA_SIZE);
}

JNIEXPORT void JNICALL
Java_com_zen_citta_Core_tick(JNIEnv *env, jobject thiz) {
    // Kích hoạt một vòng lặp sinh tử
    // citta_tick(g_loka_matrix);
}

#include "../../../../citta/intent_schema.hpp"

JNIEXPORT void JNICALL
Java_com_zen_citta_Core_injectIntent(JNIEnv *env, jobject thiz, jbyteArray payloadArr) {
    // [EXEC 0] Tuyệt đối không dùng String. Nhận trực tiếp mảng Byte tĩnh.
    if (env->GetArrayLength(payloadArr) != 16) return;

    jbyte* bytes = env->GetByteArrayElements(payloadArr, nullptr);
    
    // Ánh xạ thẳng (zero-allocation) từ JNI ByteArray vào Struct tĩnh của Citta
    zen::intent::Payload payload;
    payload.domain = static_cast<zen::intent::Domain>(bytes[0]);
    payload.type = static_cast<zen::intent::Type>(bytes[1]);
    
    // Copy 14 bytes data
    for (int i = 0; i < 14; i++) {
        payload.data.raw[i] = bytes[i + 2];
    }

    // TODO: Truyền payload vào Cổng Cảm Biến Citta (Chetana Dvara)
    // chetana::receive_intent(payload);

    env->ReleaseByteArrayElements(payloadArr, bytes, JNI_ABORT);
}

}
