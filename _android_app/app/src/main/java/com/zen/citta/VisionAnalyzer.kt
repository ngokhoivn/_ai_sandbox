package com.zen.citta

import android.annotation.SuppressLint
import androidx.camera.core.ImageAnalysis
import androidx.camera.core.ImageProxy
import java.nio.ByteBuffer
import java.nio.ByteBuffer

/**
 * ⛩️ VISION ANALYZER (Lớp Maya)
 * Đọc khung hình thô từ CameraX, lọc lấy màu sắc hoặc biên độ (Sobel Hue giả lập),
 * và nén toàn bộ thông tin đó thành MỘT SỐ NGUYÊN DUY NHẤT (0-255).
 * Sau đó, bắn xuống lõi Citta bằng JSON.
 */
class VisionAnalyzer(private val cittaCore: Core) : ImageAnalysis.Analyzer {

    // Tránh việc bắn Intent quá nhanh gây quá tải (10Hz là đủ cho sinh vật)
    private var lastAnalyzeTime = 0L

    @SuppressLint("UnsafeOptInUsageError")
    override fun analyze(image: ImageProxy) {
        val currentTime = System.currentTimeMillis()
        if (currentTime - lastAnalyzeTime < 100) { // 100ms = 10Hz
            image.close()
            return
        }
        lastAnalyzeTime = currentTime

        // Lấy bộ đệm YUV (hoặc RGBA tùy cấu hình CameraX)
        val buffer = image.planes[0].buffer
        
        // --- GIẢ LẬP SOBEL HUE & SEMANTIC LABEL ---
        // Trong thực tế, chúng ta sẽ tính toán Edge/Color ở đây.
        // Để chứng minh khái niệm, ta lấy 1 Byte bất kỳ đại diện cho "Độ sáng tâm ảnh" 
        // và map thành 1 trong 255 nhãn ngữ nghĩa.
        
        buffer.position(buffer.capacity() / 2) // Lấy byte ở giữa ảnh
        val centerLuma = buffer.get().toInt() and 0xFF

        // Giả sử Luma chia làm 5 loại môi trường chính (từ sáng đến tối)
        val labelId = when {
            centerLuma > 200 -> 1 // Rất sáng -> Ojas bùng nổ (Thức ăn)
            centerLuma > 150 -> 2 // Sáng vừa -> Tường/Vật cản
            centerLuma > 100 -> 3 // Bóng râm -> Vùng an toàn
            centerLuma > 50  -> 4 // Tối -> Kẻ thù / Hố sâu
            else             -> 5 // Cực tối -> Lệnh Dừng
        }

        // Đóng gói thành Intent 16-bytes và bắn thẳng xuống Lòng Đất
        // VISION Domain = 5, VISION_OBJECT_DETECTED = 22
        val data = ByteArray(14)
        data[0] = labelId.toByte() // label
        cittaCore.injectIntent(Core.buildIntent(5.toByte(), 22.toByte(), data))

        image.close()
    }
}
