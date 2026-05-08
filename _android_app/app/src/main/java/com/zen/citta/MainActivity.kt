package com.zen.citta

import android.Manifest
import android.content.pm.PackageManager
import android.os.Bundle
import android.util.Log
import android.widget.Button
import androidx.appcompat.app.AppCompatActivity
import androidx.camera.core.CameraSelector
import androidx.camera.core.ImageAnalysis
import androidx.camera.core.Preview
import androidx.camera.lifecycle.ProcessCameraProvider
import androidx.camera.view.PreviewView
import androidx.core.app.ActivityCompat
import androidx.core.content.ContextCompat
import java.util.concurrent.ExecutorService
import java.util.concurrent.Executors

class MainActivity : AppCompatActivity() {

    private val cittaCore = Core()
    private lateinit var inspectorView: InspectorView
    private lateinit var cameraExecutor: ExecutorService

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)
        
        // Khởi tạo lõi Citta
        Log.d("ZenCitta", "Booting Citta Core (Native)...")
        cittaCore.init()
        
        val buffer = cittaCore.getLokaBuffer()
        Log.d("ZenCitta", "Loka Matrix mapped! Capacity: ${buffer.capacity()} bytes")

        // Gắn bộ đệm vào Kính Hiển Vi (Inspector)
        inspectorView = findViewById(R.id.inspectorView)
        inspectorView.attachBuffer(buffer)

        // Cài đặt nút Gamepad để bắn Intent xuống Citta
        findViewById<Button>(R.id.btnUp).setOnClickListener {
            // BLOCKLY Domain = 4, KERNEL_PORT_MOVE = 13 (giả định)
            val data = ByteArray(14)
            data[0] = 1 // direction
            cittaCore.injectIntent(Core.buildIntent(4.toByte(), 13.toByte(), data))
        }

        cameraExecutor = Executors.newSingleThreadExecutor()

        if (allPermissionsGranted()) {
            startCamera()
        } else {
            ActivityCompat.requestPermissions(this, arrayOf(Manifest.permission.CAMERA), 10)
        }
    }

    private fun startCamera() {
        val cameraProviderFuture = ProcessCameraProvider.getInstance(this)

        cameraProviderFuture.addListener({
            val cameraProvider: ProcessCameraProvider = cameraProviderFuture.get()

            val preview = Preview.Builder().build().also {
                it.setSurfaceProvider(findViewById<PreviewView>(R.id.cameraPreview).surfaceProvider)
            }

            val imageAnalyzer = ImageAnalysis.Builder()
                .setBackpressureStrategy(ImageAnalysis.STRATEGY_KEEP_ONLY_LATEST)
                .build()
                .also {
                    it.setAnalyzer(cameraExecutor, VisionAnalyzer(cittaCore))
                }

            val cameraSelector = CameraSelector.DEFAULT_BACK_CAMERA

            try {
                cameraProvider.unbindAll()
                cameraProvider.bindToLifecycle(this, cameraSelector, preview, imageAnalyzer)
            } catch(exc: Exception) {
                Log.e("ZenCitta", "Use case binding failed", exc)
            }

        }, ContextCompat.getMainExecutor(this))
    }

    private fun allPermissionsGranted() = ContextCompat.checkSelfPermission(
        baseContext, Manifest.permission.CAMERA) == PackageManager.PERMISSION_GRANTED

    override fun onDestroy() {
        super.onDestroy()
        cameraExecutor.shutdown()
    }
}
