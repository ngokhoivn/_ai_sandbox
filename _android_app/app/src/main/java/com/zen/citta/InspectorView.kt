package com.zen.citta

import android.content.Context
import android.graphics.Bitmap
import android.graphics.Canvas
import android.graphics.Color
import android.graphics.Paint
import android.util.AttributeSet
import android.view.View
import java.nio.ByteBuffer

/**
 * ⛩️ INSPECTOR VIEW — Kính Hiển Vi Citta
 * Đọc trực tiếp ByteBuffer (Zero-Copy) từ JNI và vẽ màu lên màn hình.
 * Ojas (Đỏ), Rupa (Xanh Lá), Water (Xanh Dương).
 */
class InspectorView @JvmOverloads constructor(
    context: Context, attrs: AttributeSet? = null, defStyleAttr: Int = 0
) : View(context, attrs, defStyleAttr) {

    private val LOKA_W = 416
    private val LOKA_H = 416
    private val CHANNELS = 5

    private var lokaBuffer: ByteBuffer? = null
    private var bitmap: Bitmap? = null
    private var pixels: IntArray = IntArray(LOKA_W * LOKA_H)
    private val paint = Paint().apply { isFilterBitmap = false } // Giữ pixel vuông vức (pixel-art style)

    init {
        bitmap = Bitmap.createBitmap(LOKA_W, LOKA_H, Bitmap.Config.ARGB_8888)
    }

    /**
     * Bơm ByteBuffer từ Core vào đây.
     */
    fun attachBuffer(buffer: ByteBuffer) {
        this.lokaBuffer = buffer
    }

    override fun onDraw(canvas: Canvas) {
        super.onDraw(canvas)

        val buffer = lokaBuffer ?: return

        // Rewind buffer để đọc từ đầu
        buffer.position(0)

        // Phân tích 5 kênh thành mã màu ARGB
        // Channel 0: R_OJAS (Thức ăn -> Đỏ)
        // Channel 1: G_RUPA (Vật cản -> Xanh lá)
        // Channel 2: B_WATER (Độ ẩm/Sóng âm -> Xanh dương)
        // Channel 3: A_PHERO (Mùi -> Trắng/Vàng nhạt)
        // Channel 4: W_SPAWN (Điện -> Tím chớp)

        for (i in 0 until (LOKA_W * LOKA_H)) {
            val r = buffer.get().toInt() and 0xFF
            val g = buffer.get().toInt() and 0xFF
            val b = buffer.get().toInt() and 0xFF
            val phero = buffer.get().toInt() and 0xFF
            val spawn = buffer.get().toInt() and 0xFF

            // Tổng hợp màu đơn giản để visualize:
            var finalR = r + phero
            var finalG = g + phero
            var finalB = b + (spawn * 2)

            // Clamp max 255
            if (finalR > 255) finalR = 255
            if (finalG > 255) finalG = 255
            if (finalB > 255) finalB = 255

            // Nếu mảng trống trơn, để nền đen xám
            if (finalR == 0 && finalG == 0 && finalB == 0) {
                pixels[i] = Color.argb(255, 10, 10, 15) // Dark background
            } else {
                pixels[i] = Color.argb(255, finalR, finalG, finalB)
            }
        }

        // Cập nhật Bitmap
        bitmap?.setPixels(pixels, 0, LOKA_W, 0, 0, LOKA_W, LOKA_H)

        // Phóng to Bitmap vừa bằng kích thước View
        bitmap?.let {
            val scaleX = width.toFloat() / LOKA_W
            val scaleY = height.toFloat() / LOKA_H
            canvas.save()
            canvas.scale(scaleX, scaleY)
            canvas.drawBitmap(it, 0f, 0f, paint)
            canvas.restore()
        }

        // Kích hoạt vẽ lại ở khung hình tiếp theo (60fps)
        invalidate()
    }
}
