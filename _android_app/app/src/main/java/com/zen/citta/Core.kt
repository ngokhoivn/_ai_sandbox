package com.zen.citta

import java.nio.ByteBuffer

class Core {
    companion object {
        init {
            System.loadLibrary("citta")
        }

        /**
         * Đóng gói Intent thành 16 bytes tĩnh.
         * Byte 0: Domain, Byte 1: Type, Byte 2..15: Data
         */
        fun buildIntent(domain: Byte, type: Byte, data: ByteArray): ByteArray {
            val payload = ByteArray(16)
            payload[0] = domain
            payload[1] = type
            System.arraycopy(data, 0, payload, 2, Math.min(data.size, 14))
            return payload
        }
    }

    /**
     * Khởi tạo ma trận và lõi Citta
     */
    external fun init()

    /**
     * Trả về bộ đệm Ojas/Rupa/Water/Phero/Spawn
     * LOKA_SIZE = 416 * 416 * 5 = 865280 bytes
     */
    external fun getLokaBuffer(): ByteBuffer

    /**
     * Gọi vòng lặp chuyển hóa sinh tử của Citta
     */
    external fun tick()

    /**
     * Bơm trực tiếp gói tin 16-byte tĩnh xuống Lõi C++.
     * TUYỆT ĐỐI KHÔNG DÙNG CHUỖI HAY JSON Ở ĐÂY ĐỂ LÕI C++ MÙ CHỮ Hoàn toàn.
     */
    external fun injectIntent(payload: ByteArray)
}
