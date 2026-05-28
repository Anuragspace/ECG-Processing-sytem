#define _USE_MATH_DEFINES
#include "threading_manager.h"
#include <iostream>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

ThreadingManager::ThreadingManager() : running(false), processed_count(0) {}

ThreadingManager::~ThreadingManager() {
    stop();
}

void ThreadingManager::start() {
    running = true;
    acquisition_thread = std::thread(&ThreadingManager::acquisition_worker, this);
    preprocessing_thread = std::thread(&ThreadingManager::preprocessing_worker, this);
    detection_thread = std::thread(&ThreadingManager::detection_worker, this);
    feature_thread = std::thread(&ThreadingManager::feature_worker, this);
    classification_thread = std::thread(&ThreadingManager::classification_worker, this);
    logging_thread = std::thread(&ThreadingManager::logging_worker, this);
}

void ThreadingManager::stop() {
    running = false;
    // Notify all condition variables to wake up threads
    cv_raw.notify_all();
    cv_prep.notify_all();
    cv_det.notify_all();
    cv_feat.notify_all();
    cv_class.notify_all();

    if (acquisition_thread.joinable()) acquisition_thread.join();
    if (preprocessing_thread.joinable()) preprocessing_thread.join();
    if (detection_thread.joinable()) detection_thread.join();
    if (feature_thread.joinable()) feature_thread.join();
    if (classification_thread.joinable()) classification_thread.join();
    if (logging_thread.joinable()) logging_thread.join();
}

// Thread 1: Signal Acquisition
void ThreadingManager::acquisition_worker() {
    std::cout << "Acquisition thread started (PID: " << std::this_thread::get_id() << ")" << std::endl;
    
    std::vector<float> sample_buffer(250, 0.0);
    
    while (running) {
        // Generate synthetic data (Sine wave + noise)
        for (int i = 0; i < sample_buffer.size(); i++) {
            sample_buffer[i] = 0.5 * std::sin(2 * M_PI * 1.2 * i / 250) + 
                               0.1 * ((float)rand() / RAND_MAX - 0.5);
        }
        
        // Push to Raw Queue
        {
            std::lock_guard<std::mutex> lock(mutex_raw);
            ProcessingBuffer buf;
            buf.signal = sample_buffer;
            queue_raw.push(buf);
        }
        cv_raw.notify_one();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// Thread 2: Preprocessing
void ThreadingManager::preprocessing_worker() {
    std::cout << "Preprocessing thread started" << std::endl;
    ECGPreprocessor preprocessor(250);
    
    while (running) {
        std::unique_lock<std::mutex> lock(mutex_raw);
        cv_raw.wait(lock, [this] { return !queue_raw.empty() || !running; });
        
        if (queue_raw.empty()) continue;
        
        ProcessingBuffer buf = queue_raw.front();
        queue_raw.pop();
        lock.unlock();
        
        // Apply preprocessing
        buf.signal = preprocessor.bandpass_filter(buf.signal);
        buf.signal = preprocessor.remove_baseline_wander(buf.signal);
        buf.signal = preprocessor.normalize(buf.signal);
        
        // Push to Prep Queue
        {
            std::lock_guard<std::mutex> lock2(mutex_prep);
            queue_prep.push(buf);
        }
        cv_prep.notify_one();
    }
}

// Thread 3: QRS Detection
void ThreadingManager::detection_worker() {
    std::cout << "Detection thread started" << std::endl;
    QRSDetector detector(250);
    
    while (running) {
        std::unique_lock<std::mutex> lock(mutex_prep);
        cv_prep.wait(lock, [this] { return !queue_prep.empty() || !running; });
        
        if (queue_prep.empty()) continue;
        
        ProcessingBuffer buf = queue_prep.front();
        queue_prep.pop();
        lock.unlock();
        
        // Detect QRS peaks
        buf.qrs_peaks = detector.detect_qrs(buf.signal);
        
        // Push to Detection Queue
        {
            std::lock_guard<std::mutex> lock2(mutex_det);
            queue_det.push(buf);
        }
        cv_det.notify_one();
    }
}

// Thread 4: Feature Extraction
void ThreadingManager::feature_worker() {
    std::cout << "Feature extraction thread started" << std::endl;
    FeatureExtractor extractor(250);
    
    while (running) {
        std::unique_lock<std::mutex> lock(mutex_det);
        cv_det.wait(lock, [this] { return !queue_det.empty() || !running; });
        
        if (queue_det.empty()) continue;
        
        ProcessingBuffer buf = queue_det.front();
        queue_det.pop();
        lock.unlock();
        
        // Extract features
        if (!buf.qrs_peaks.empty()) {
            buf.features = extractor.extract_features(buf.signal, buf.qrs_peaks);
        } else {
            // Initialize defaults if no peaks
            buf.features.heart_rate = 0;
            buf.features.hrv = 0;
        }
        
        // Push to Feature Queue
        {
            std::lock_guard<std::mutex> lock2(mutex_feat);
            queue_feat.push(buf);
        }
        cv_feat.notify_one();
    }
}

// Thread 5: Classification
void ThreadingManager::classification_worker() {
    std::cout << "Classification thread started" << std::endl;
    ArrhythmiaClassifier classifier;
    
    while (running) {
        std::unique_lock<std::mutex> lock(mutex_feat);
        cv_feat.wait(lock, [this] { return !queue_feat.empty() || !running; });
        
        if (queue_feat.empty()) continue;
        
        ProcessingBuffer buf = queue_feat.front();
        queue_feat.pop();
        lock.unlock();
        
        // Classify arrhythmia
        buf.diagnosis = classifier.classify(buf.features, buf.signal);
        
        // Push to Classification Queue
        {
            std::lock_guard<std::mutex> lock2(mutex_class);
            queue_class.push(buf);
        }
        cv_class.notify_one();
    }
}

// Thread 6: Logging & Alerts
void ThreadingManager::logging_worker() {
    std::cout << "Logging thread started" << std::endl;
    std::ofstream log_file("ecg_output.log", std::ios::app);
    
    while (running) {
        std::unique_lock<std::mutex> lock(mutex_class);
        cv_class.wait(lock, [this] { return !queue_class.empty() || !running; });
        
        if (queue_class.empty()) continue;
        
        ProcessingBuffer buf = queue_class.front();
        queue_class.pop();
        lock.unlock();
        
        // Log results
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        
        log_file << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") << " | "
                 << "HR: " << buf.features.heart_rate << " bpm | "
                 << "HRV: " << buf.features.hrv << " ms | "
                 << "Diagnosis: " << buf.diagnosis.diagnosis << " | "
                 << "Confidence: " << buf.diagnosis.confidence * 100 << "%\n";
        
        log_file.flush();
        processed_count++;

        // Write live data for dashboard
        std::ofstream live_file("data/processed/live_data.json");
        if (live_file.is_open()) {
            live_file << "{\n";
            live_file << "  \"timestamp\": \"" << std::put_time(std::localtime(&time), "%H:%M:%S") << "\",\n";
            live_file << "  \"heart_rate\": " << buf.features.heart_rate << ",\n";
            live_file << "  \"hrv\": " << buf.features.hrv << ",\n";
            live_file << "  \"diagnosis\": \"" << buf.diagnosis.diagnosis << "\",\n";
            live_file << "  \"confidence\": " << buf.diagnosis.confidence << ",\n";
            live_file << "  \"signal\": [";
            for (size_t i = 0; i < buf.signal.size(); ++i) {
                live_file << buf.signal[i];
                if (i < buf.signal.size() - 1) live_file << ",";
            }
            live_file << "]\n";
            live_file << "}\n";
            live_file.close();
        }
        
        // Alert on abnormal conditions
        if (buf.diagnosis.type != ArrhythmiaType::NORMAL) {
            std::cout << "⚠️  ALERT: " << buf.diagnosis.diagnosis 
                     << " (Confidence: " << buf.diagnosis.confidence * 100 << "%)" << std::endl;
        }
    }
    
    log_file.close();
}
