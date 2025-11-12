#include <jni.h>
#include <string>
#include <android/log.h>
#include <opencv2/opencv.hpp>

#define LOG_TAG "NativeLib"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern "C" JNIEXPORT jbyteArray JNICALL
Java_com_assignment_edgedetection_EdgeDetectionGLSurfaceView_00024EdgeRenderer_processFrameNative(
        JNIEnv* env,
        jobject /* this */,
        jbyteArray inputData,
        jint width,
        jint height) {

    // Get input data from Java
    jbyte* inputBytes = env->GetByteArrayElements(inputData, nullptr);
    jsize inputSize = env->GetArrayLength(inputData);

    // Create OpenCV Mat from input data (grayscale)
    cv::Mat inputMat(height, width, CV_8UC1, (unsigned char*)inputBytes);

    // Apply Gaussian Blur to reduce noise
    cv::Mat blurred;
    cv::GaussianBlur(inputMat, blurred, cv::Size(5, 5), 1.5);

    // Apply Canny Edge Detection
    cv::Mat edges;
    cv::Canny(blurred, edges, 50, 150);

    // Release input data
    env->ReleaseByteArrayElements(inputData, inputBytes, JNI_ABORT);

    // Convert result back to byte array
    jbyteArray outputArray = env->NewByteArray(width * height);
    env->SetByteArrayRegion(outputArray, 0, width * height, (jbyte*)edges.data);

    LOGI("Processed frame: %dx%d", width, height);

    return outputArray;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_assignment_edgedetection_MainActivity_getOpenCVVersion(
        JNIEnv* env,
        jobject /* this */) {
    std::string version = cv::getVersionString();
    return env->NewStringUTF(version.c_str());
}
