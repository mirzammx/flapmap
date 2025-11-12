#include "frame_processor.h"
#include <android/log.h>
#include <algorithm>
#include <sstream>
#include <iomanip>

#define LOG_TAG "FrameProcessor"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

namespace edge_detector {

    FrameProcessor::FrameProcessor()
            : frameCount(0),
              currentFPS(0.0),
              totalProcessingTime(0.0),
              minProcessingTime(999999.0),
              maxProcessingTime(0.0),
              cannyThreshold1(50.0),
              cannyThreshold2(150.0),
              gaussianKernelSize(5),
              gaussianSigma(1.4) {

        lastFpsTime = std::chrono::steady_clock::now();
        startTime = std::chrono::steady_clock::now();
        processingTimes.reserve(100); // Pre-allocate for efficiency

        LOGI("FrameProcessor initialized with OpenCV %s", CV_VERSION);
    }

    FrameProcessor::~FrameProcessor() {
        LOGI("FrameProcessor destroyed. Total frames: %d, Avg FPS: %.2f",
             frameCount, currentFPS);
    }

    void FrameProcessor::processFrame(cv::Mat& input, cv::Mat& output, ProcessingMode mode) {
        auto start = std::chrono::high_resolution_clock::now();

        switch (mode) {
            case ProcessingMode::RAW:
                input.copyTo(output);
                break;

            case ProcessingMode::CANNY_EDGE:
                processFrameCanny(input, output);
                break;

            case ProcessingMode::GRAYSCALE:
                processFrameGrayscale(input, output);
                break;

            case ProcessingMode::SOBEL_EDGE:
                processFrameSobel(input, output);
                break;

            case ProcessingMode::LAPLACIAN:
                processFrameLaplacian(input, output);
                break;

            default:
                input.copyTo(output);
                break;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double timeMs = duration.count() / 1000.0;

        updateProcessingTime(timeMs);
        updateFPS();
    }

    void FrameProcessor::processFrameCanny(cv::Mat& input, cv::Mat& output) {
        // Convert to grayscale
        convertToGray(input, grayBuffer);

        // Apply Gaussian blur to reduce noise
        cv::GaussianBlur(grayBuffer, blurBuffer,
                         cv::Size(gaussianKernelSize, gaussianKernelSize),
                         gaussianSigma);

        // Apply Canny edge detection
        cv::Canny(blurBuffer, edgeBuffer, cannyThreshold1, cannyThreshold2);

        // Convert back to RGBA for display
        cv::cvtColor(edgeBuffer, output, cv::COLOR_GRAY2RGBA);
    }

    void FrameProcessor::processFrameGrayscale(cv::Mat& input, cv::Mat& output) {
        convertToGray(input, grayBuffer);
        cv::cvtColor(grayBuffer, output, cv::COLOR_GRAY2RGBA);
    }

    void FrameProcessor::processFrameSobel(cv::Mat& input, cv::Mat& output) {
        // Convert to grayscale
        convertToGray(input, grayBuffer);

        // Apply Gaussian blur
        cv::GaussianBlur(grayBuffer, blurBuffer, cv::Size(3, 3), 0);

        // Calculate gradients
        cv::Mat gradX, gradY;
        cv::Mat absGradX, absGradY;

        cv::Sobel(blurBuffer, gradX, CV_16S, 1, 0, 3);
        cv::Sobel(blurBuffer, gradY, CV_16S, 0, 1, 3);

        cv::convertScaleAbs(gradX, absGradX);
        cv::convertScaleAbs(gradY, absGradY);

        // Combine gradients
        cv::addWeighted(absGradX, 0.5, absGradY, 0.5, 0, edgeBuffer);

        // Convert to RGBA
        cv::cvtColor(edgeBuffer, output, cv::COLOR_GRAY2RGBA);
    }

    void FrameProcessor::processFrameLaplacian(cv::Mat& input, cv::Mat& output) {
        // Convert to grayscale
        convertToGray(input, grayBuffer);

        // Apply Gaussian blur
        cv::GaussianBlur(grayBuffer, blurBuffer, cv::Size(3, 3), 0);

        // Apply Laplacian
        cv::Mat laplacian;
        cv::Laplacian(blurBuffer, laplacian, CV_16S, 3);
        cv::convertScaleAbs(laplacian, edgeBuffer);

        // Convert to RGBA
        cv::cvtColor(edgeBuffer, output, cv::COLOR_GRAY2RGBA);
    }

    void FrameProcessor::setCannyThresholds(double threshold1, double threshold2) {
        cannyThreshold1 = threshold1;
        cannyThreshold2 = threshold2;
        LOGD("Canny thresholds updated: %.1f, %.1f", threshold1, threshold2);
    }

    void FrameProcessor::setGaussianParams(int kernelSize, double sigma) {
        // Ensure kernel size is odd
        gaussianKernelSize = (kernelSize % 2 == 0) ? kernelSize + 1 : kernelSize;
        gaussianSigma = sigma;
        LOGD("Gaussian params updated: kernel=%d, sigma=%.2f", gaussianKernelSize, sigma);
    }

    ProcessingStats FrameProcessor::getStats() const {
        ProcessingStats stats;
        stats.fps = currentFPS;
        stats.frameCount = frameCount;

        if (!processingTimes.empty()) {
            stats.avgProcessingTime = totalProcessingTime / processingTimes.size();
        }

        stats.minProcessingTime = minProcessingTime;
        stats.maxProcessingTime = maxProcessingTime;

        if (!grayBuffer.empty()) {
            stats.width = grayBuffer.cols;
            stats.height = grayBuffer.rows;
        }

        return stats;
    }

    void FrameProcessor::reset() {
        frameCount = 0;
        currentFPS = 0.0;
        totalProcessingTime = 0.0;
        minProcessingTime = 999999.0;
        maxProcessingTime = 0.0;
        processingTimes.clear();
        lastFpsTime = std::chrono::steady_clock::now();
        startTime = std::chrono::steady_clock::now();

        LOGI("FrameProcessor reset");
    }

    std::string FrameProcessor::getProcessingInfo() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << "FPS: " << currentFPS << "\n";
        oss << "Frames: " << frameCount << "\n";

        if (!processingTimes.empty()) {
            double avgTime = totalProcessingTime / processingTimes.size();
            oss << "Avg Time: " << avgTime << " ms\n";
            oss << "Min Time: " << minProcessingTime << " ms\n";
            oss << "Max Time: " << maxProcessingTime << " ms\n";
        }

        auto now = std::chrono::steady_clock::now();
        auto uptime = std::chrono::duration_cast<std::chrono::seconds>(now - startTime);
        oss << "Uptime: " << uptime.count() << " s\n";

        return oss.str();
    }

    void FrameProcessor::updateFPS() {
        frameCount++;

        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFpsTime);

        if (elapsed.count() >= 1000) {
            currentFPS = (frameCount * 1000.0) / elapsed.count();
            frameCount = 0;
            lastFpsTime = now;

            // Log performance every second
            if (!processingTimes.empty()) {
                double avgTime = totalProcessingTime / processingTimes.size();
                LOGD("Performance: FPS=%.2f, AvgTime=%.2fms, MinTime=%.2fms, MaxTime=%.2fms",
                     currentFPS, avgTime, minProcessingTime, maxProcessingTime);
            }
        }
    }

    void FrameProcessor::updateProcessingTime(double timeMs) {
        processingTimes.push_back(timeMs);
        totalProcessingTime += timeMs;

        minProcessingTime = std::min(minProcessingTime, timeMs);
        maxProcessingTime = std::max(maxProcessingTime, timeMs);

        // Keep only last 100 samples to prevent memory growth
        if (processingTimes.size() > 100) {
            double oldestTime = processingTimes.front();
            totalProcessingTime -= oldestTime;
            processingTimes.erase(processingTimes.begin());
        }
    }

    void FrameProcessor::convertToGray(const cv::Mat& input, cv::Mat& gray) {
        if (input.channels() == 4) {
            cv::cvtColor(input, gray, cv::COLOR_RGBA2GRAY);
        } else if (input.channels() == 3) {
            cv::cvtColor(input, gray, cv::COLOR_RGB2GRAY);
        } else if (input.channels() == 1) {
            gray = input;
        } else {
            // Handle unexpected channel count
            gray = input.clone();
        }
    }

    void FrameProcessor::ensureRGBA(cv::Mat& mat) {
        if (mat.channels() == 1) {
            cv::cvtColor(mat, mat, cv::COLOR_GRAY2RGBA);
        } else if (mat.channels() == 3) {
            cv::cvtColor(mat, mat, cv::COLOR_RGB2RGBA);
        }
        // Already RGBA or other, do nothing
    }

} // namespace edge_detector