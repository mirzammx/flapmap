#include <jni.h>
#include <android/log.h>
#include <android/bitmap.h>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <string>
#include <chrono>

#define LOG_TAG "NativeProcessor"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using namespace cv;
using namespace std;

// Frame processor class
class FrameProcessor {
private:
    int frameCount;
    chrono::steady_clock::time_point lastTime;
    double currentFPS;

public:
    FrameProcessor() : frameCount(0), currentFPS(0.0) {
        lastTime = chrono::steady_clock::now();
    }

    void processFrameCanny(Mat& input, Mat& output, double threshold1 = 50.0, double threshold2 = 150.0) {
        auto start = chrono::high_resolution_clock::now();

        // Convert to grayscale if needed
        Mat gray;
        if (input.channels() == 4) {
            cvtColor(input, gray, COLOR_RGBA2GRAY);
        } else if (input.channels() == 3) {
            cvtColor(input, gray, COLOR_RGB2GRAY);
        } else {
            gray = input;
        }

        // Apply Gaussian blur to reduce noise
        Mat blurred;
        GaussianBlur(gray, blurred, Size(5, 5), 1.4);

        // Apply Canny edge detection
        Canny(blurred, output, threshold1, threshold2);

        // Convert back to color for display
        if (output.channels() == 1) {
            cvtColor(output, output, COLOR_GRAY2RGBA);
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        // Calculate FPS
        frameCount++;
        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(now - lastTime).count();
        if (elapsed >= 1000) {
            currentFPS = (frameCount * 1000.0) / elapsed;
            frameCount = 0;
            lastTime = now;
            LOGD("Processing FPS: %.2f, Frame time: %lld ms", currentFPS, duration.count());
        }
    }

    void processFrameGrayscale(Mat& input, Mat& output) {
        if (input.channels() == 4) {
            cvtColor(input, output, COLOR_RGBA2GRAY);
            cvtColor(output, output, COLOR_GRAY2RGBA);
        } else if (input.channels() == 3) {
            cvtColor(input, output, COLOR_RGB2GRAY);
            cvtColor(output, output, COLOR_GRAY2RGBA);
        } else {
            output = input.clone();
        }
    }

    double getFPS() const { return currentFPS; }
};

// Global processor instance
static FrameProcessor* gProcessor = nullptr;

extern "C" {

JNIEXPORT jboolean JNICALL
Java_com_example_edgedetectorapp_native_1processor_NativeProcessor_init(JNIEnv* env, jobject obj) {
    LOGD("Initializing native processor");
    if (gProcessor == nullptr) {
        gProcessor = new FrameProcessor();
    }
    return JNI_TRUE;
}

JNIEXPORT void JNICALL
Java_com_example_edgedetectorapp_native_1processor_NativeProcessor_destroy(JNIEnv* env, jobject obj) {
    LOGD("Destroying native processor");
    if (gProcessor != nullptr) {
        delete gProcessor;
        gProcessor = nullptr;
    }
}

JNIEXPORT void JNICALL
Java_com_example_edgedetectorapp_native_1processor_NativeProcessor_processFrame(
        JNIEnv* env,
        jobject obj,
        jobject inputBitmap,
        jobject outputBitmap,
        jint processingMode) {

    if (gProcessor == nullptr) {
        LOGE("Processor not initialized");
        return;
    }

    AndroidBitmapInfo infoIn, infoOut;
    void* pixelsIn;
    void* pixelsOut;

    // Lock input bitmap
    if (AndroidBitmap_getInfo(env, inputBitmap, &infoIn) < 0) {
        LOGE("Failed to get input bitmap info");
        return;
    }

    if (AndroidBitmap_lockPixels(env, inputBitmap, &pixelsIn) < 0) {
        LOGE("Failed to lock input pixels");
        return;
    }

    // Lock output bitmap
    if (AndroidBitmap_getInfo(env, outputBitmap, &infoOut) < 0) {
        AndroidBitmap_unlockPixels(env, inputBitmap);
        LOGE("Failed to get output bitmap info");
        return;
    }

    if (AndroidBitmap_lockPixels(env, outputBitmap, &pixelsOut) < 0) {
        AndroidBitmap_unlockPixels(env, inputBitmap);
        LOGE("Failed to lock output pixels");
        return;
    }

    // Create OpenCV Mat from bitmap data
    Mat inputMat(infoIn.height, infoIn.width, CV_8UC4, pixelsIn);
    Mat outputMat(infoOut.height, infoOut.width, CV_8UC4, pixelsOut);

    // Process based on mode
    switch (processingMode) {
        case 0: // Raw (copy)
            inputMat.copyTo(outputMat);
            break;
        case 1: // Canny edge detection
            gProcessor->processFrameCanny(inputMat, outputMat);
            break;
        case 2: // Grayscale
            gProcessor->processFrameGrayscale(inputMat, outputMat);
            break;
        default:
            inputMat.copyTo(outputMat);
            break;
    }

    // Unlock bitmaps
    AndroidBitmap_unlockPixels(env, inputBitmap);
    AndroidBitmap_unlockPixels(env, outputBitmap);
}

JNIEXPORT jdouble JNICALL
Java_com_example_edgedetectorapp_native_1processor_NativeProcessor_getFPS(JNIEnv* env, jobject obj) {
    if (gProcessor != nullptr) {
        return gProcessor->getFPS();
    }
    return 0.0;
}

JNIEXPORT jstring JNICALL
Java_com_example_edgedetectorapp_native_1processor_NativeProcessor_getOpenCVVersion(JNIEnv* env, jobject obj) {
    return env->NewStringUTF(CV_VERSION);
}

} // extern "C"