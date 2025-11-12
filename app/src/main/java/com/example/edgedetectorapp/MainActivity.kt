package com.example.edgedetectorapp

import android.Manifest
import android.content.pm.PackageManager
import android.graphics.Bitmap
import android.graphics.SurfaceTexture
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.util.Log
import android.view.TextureView
import android.widget.Button
import android.widget.TextView
import android.widget.Toast
import androidx.appcompat.app.AppCompatActivity
import androidx.core.app.ActivityCompat
import androidx.core.content.ContextCompat
import com.example.edgedetectorapp.camera.CameraManager
import com.example.edgedetectorapp.gl.GLRenderer
import com.example.edgedetectorapp.native_processor.NativeProcessor
import com.example.edgedetectorapp.R

class MainActivity : AppCompatActivity() {

    private lateinit var textureView: TextureView
    private lateinit var glRenderer: GLRenderer
    private lateinit var cameraManager: CameraManager
    private lateinit var nativeProcessor: NativeProcessor

    private lateinit var btnToggleMode: Button
    private lateinit var tvFps: TextView
    private lateinit var tvMode: TextView

    private var currentMode = ProcessingMode.EDGE_DETECTION
    private val handler = Handler(Looper.getMainLooper())
    private var frameCount = 0
    private var lastFpsTime = System.currentTimeMillis()

    companion object {
        private const val TAG = "MainActivity"
        private const val CAMERA_PERMISSION_CODE = 100
    }

    enum class ProcessingMode(val value: Int, val label: String) {
        RAW(0, "Raw Feed"),
        EDGE_DETECTION(1, "Edge Detection"),
        GRAYSCALE(2, "Grayscale")
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        initViews()
        initNativeProcessor()

        if (checkCameraPermission()) {
            initCamera()
        } else {
            requestCameraPermission()
        }

        startFpsCounter()
    }

    private fun initViews() {
        textureView = findViewById(R.id.textureView)
        btnToggleMode = findViewById(R.id.btnToggleMode)
        tvFps = findViewById(R.id.tvFps)
        tvMode = findViewById(R.id.tvMode)

        btnToggleMode.setOnClickListener {
            toggleProcessingMode()
        }

        updateModeDisplay()
    }

    private fun initNativeProcessor() {
        nativeProcessor = NativeProcessor()
        nativeProcessor.init()
        Log.d(TAG, "OpenCV Version: ${nativeProcessor.getOpenCVVersion()}")
    }

    private fun initCamera() {
        glRenderer = GLRenderer(this)
        cameraManager = CameraManager(this)

        textureView.surfaceTextureListener = object : TextureView.SurfaceTextureListener {
            override fun onSurfaceTextureAvailable(surface: SurfaceTexture, width: Int, height: Int) {
                glRenderer.initGL(textureView, width, height)
                cameraManager.openCamera(textureView) { bitmap ->
                    processAndRenderFrame(bitmap)
                }
            }

            override fun onSurfaceTextureSizeChanged(surface: SurfaceTexture, width: Int, height: Int) {
                glRenderer.updateViewport(width, height)
            }

            override fun onSurfaceTextureDestroyed(surface: SurfaceTexture): Boolean {
                cameraManager.closeCamera()
                return true
            }

            override fun onSurfaceTextureUpdated(surface: SurfaceTexture) {}
        }
    }

    private fun processAndRenderFrame(inputBitmap: Bitmap) {
        // Process frame in native code on background thread
        val outputBitmap = Bitmap.createBitmap(
            inputBitmap.width,
            inputBitmap.height,
            Bitmap.Config.ARGB_8888
        )
        nativeProcessor.processFrame(inputBitmap, outputBitmap, currentMode.value)

        // Render with OpenGL on main thread (GL context is bound to main thread)
        handler.post {
            try {
                glRenderer.renderFrame(outputBitmap)
                frameCount++
            } catch (e: Exception) {
                Log.e(TAG, "Error rendering frame", e)
            }
        }
    }

    private fun toggleProcessingMode() {
        currentMode = when (currentMode) {
            ProcessingMode.RAW -> ProcessingMode.EDGE_DETECTION
            ProcessingMode.EDGE_DETECTION -> ProcessingMode.GRAYSCALE
            ProcessingMode.GRAYSCALE -> ProcessingMode.RAW
        }
        updateModeDisplay()
        Toast.makeText(this, "Mode: ${currentMode.label}", Toast.LENGTH_SHORT).show()
    }

    private fun updateModeDisplay() {
        tvMode.text = "Mode: ${currentMode.label}"
    }

    private fun startFpsCounter() {
        handler.postDelayed(object : Runnable {
            override fun run() {
                val currentTime = System.currentTimeMillis()
                val elapsed = (currentTime - lastFpsTime) / 1000.0
                val fps = frameCount / elapsed

                tvFps.text = String.format("FPS: %.1f", fps)

                frameCount = 0
                lastFpsTime = currentTime

                handler.postDelayed(this, 1000)
            }
        }, 1000)
    }

    private fun checkCameraPermission(): Boolean {
        return ContextCompat.checkSelfPermission(
            this,
            Manifest.permission.CAMERA
        ) == PackageManager.PERMISSION_GRANTED
    }

    private fun requestCameraPermission() {
        ActivityCompat.requestPermissions(
            this,
            arrayOf(Manifest.permission.CAMERA),
            CAMERA_PERMISSION_CODE
        )
    }

    override fun onRequestPermissionsResult(
        requestCode: Int,
        permissions: Array<out String>,
        grantResults: IntArray
    ) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults)
        if (requestCode == CAMERA_PERMISSION_CODE) {
            if (grantResults.isNotEmpty() && grantResults[0] == PackageManager.PERMISSION_GRANTED) {
                initCamera()
            } else {
                Toast.makeText(this, "Camera permission required", Toast.LENGTH_LONG).show()
                finish()
            }
        }
    }

    override fun onDestroy() {
        super.onDestroy()
        nativeProcessor.destroy()
        cameraManager.closeCamera()
        handler.removeCallbacksAndMessages(null)
    }
}