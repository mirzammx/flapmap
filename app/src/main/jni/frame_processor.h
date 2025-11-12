#ifndef FRAME_PROCESSOR_H
#define FRAME_PROCESSOR_H

#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <chrono>
#include <vector>
#include <string>

namespace edge_detector {

/**
 * Frame processing modes
 */
    enum class ProcessingMode {
        RAW = 0,
        CANNY_EDGE = 1,
        GRAYSCALE = 2,
        SOBEL_EDGE = 3,
        LAPLACIAN = 4
    };

/**
 * Processing statistics
 */
    struct ProcessingStats {
        double fps;
        long frameCount;
        double avgProcessingTime;
        double minProcessingTime;
        double maxProcessingTime;
        int width;
        int height;

        ProcessingStats()
                : fps(0.0), frameCount(0), avgProcessingTime(0.0),
                  minProcessingTime(999999.0), maxProcessingTime(0.0),
                  width(0), height(0) {}
    };

/**
 * Advanced frame processor with multiple algorithms
 */
    class FrameProcessor {
    private:
        // Performance tracking
        int frameCount;
        std::chrono::steady_clock::time_point lastFpsTime;
        std::chrono::steady_clock::time_point startTime;
        double currentFPS;

        // Processing time statistics
        std::vector<double> processingTimes;
        double totalProcessingTime;
        double minProcessingTime;
        double maxProcessingTime;

        // Processing parameters
        double cannyThreshold1;
        double cannyThreshold2;
        int gaussianKernelSize;
        double gaussianSigma;

        // Reusable Mat objects (optimization)
        cv::Mat grayBuffer;
        cv::Mat blurBuffer;
        cv::Mat edgeBuffer;

    public:
        FrameProcessor();
        ~FrameProcessor();

        // Main processing methods
        void processFrame(cv::Mat& input, cv::Mat& output, ProcessingMode mode);
        void processFrameCanny(cv::Mat& input, cv::Mat& output);
        void processFrameGrayscale(cv::Mat& input, cv::Mat& output);
        void processFrameSobel(cv::Mat& input, cv::Mat& output);
        void processFrameLaplacian(cv::Mat& input, cv::Mat& output);

        // Parameter setters
        void setCannyThresholds(double threshold1, double threshold2);
        void setGaussianParams(int kernelSize, double sigma);

        // Statistics
        ProcessingStats getStats() const;
        double getFPS() const { return currentFPS; }
        long getFrameCount() const { return frameCount; }

        // Utility
        void reset();
        std::string getProcessingInfo() const;

    private:
        void updateFPS();
        void updateProcessingTime(double timeMs);
        void convertToGray(const cv::Mat& input, cv::Mat& gray);
        void ensureRGBA(cv::Mat& mat);
    };

} // namespace edge_detector

#endif // FRAME_PROCESSOR_H