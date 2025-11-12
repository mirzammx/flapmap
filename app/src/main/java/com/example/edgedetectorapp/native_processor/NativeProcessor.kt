package com.example.edgedetectorapp.native_processor

import android.graphics.Bitmap

class NativeProcessor {

    companion object {
        init {
            System.loadLibrary("native-processor")
        }
    }

    /**
     * Initialize the native processor
     */
    external fun init(): Boolean

    /**
     * Destroy and cleanup native processor
     */
    external fun destroy()

    /**
     * Process a frame using OpenCV
     * @param inputBitmap Input camera frame
     * @param outputBitmap Output processed frame
     * @param processingMode 0=Raw, 1=Canny Edge, 2=Grayscale
     */
    external fun processFrame(
        inputBitmap: Bitmap,
        outputBitmap: Bitmap,
        processingMode: Int
    )

    /**
     * Get current processing FPS
     */
    external fun getFPS(): Double

    /**
     * Get OpenCV version string
     */
    external fun getOpenCVVersion(): String
}