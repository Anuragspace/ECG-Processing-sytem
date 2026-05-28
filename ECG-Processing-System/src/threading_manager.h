#ifndef THREADING_MANAGER_H
#define THREADING_MANAGER_H

#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <memory>
#include "preprocessing.h"
#include "qrs_detection.h"
#include "feature_extraction.h"
#include "classification.h"

struct ProcessingBuffer {
    std::vector<float> signal;
    std::vector<QRSPeak> qrs_peaks;
    ECGFeatures features;
    ClassificationResult diagnosis;
};

class ThreadingManager {
private:
    // Threads
    std::thread acquisition_thread;
    std::thread preprocessing_thread;
    std::thread detection_thread;
    std::thread feature_thread;
    std::thread classification_thread;
    std::thread logging_thread;
    
    // Synchronization
    std::mutex mutex_raw, mutex_prep, mutex_det, mutex_feat, mutex_class;
    std::condition_variable cv_raw, cv_prep, cv_det, cv_feat, cv_class;
    
    std::queue<ProcessingBuffer> queue_raw;
    std::queue<ProcessingBuffer> queue_prep;
    std::queue<ProcessingBuffer> queue_det;
    std::queue<ProcessingBuffer> queue_feat;
    std::queue<ProcessingBuffer> queue_class;
    
    // Control
    bool running;
    int processed_count;
    
public:
    ThreadingManager();
    ~ThreadingManager();
    
    void start();
    void stop();
    
private:
    void acquisition_worker();
    void preprocessing_worker();
    void detection_worker();
    void feature_worker();
    void classification_worker();
    void logging_worker();
};

#endif
