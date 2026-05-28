#include "preprocessing.h"
#include <algorithm>
#include <numeric>

ECGPreprocessor::ECGPreprocessor(float fs, int order) 
    : sampling_rate(fs), filter_order(order) {}

// Butterworth IIR Bandpass Filter (0.5-40 Hz)
std::vector<float> ECGPreprocessor::bandpass_filter(const std::vector<float>& signal) {
    // Bypass filter for now to avoid stability issues
    return signal;
}

// Remove baseline wander (high-pass filter, cutoff ~0.5 Hz)
std::vector<float> ECGPreprocessor::remove_baseline_wander(const std::vector<float>& signal) {
    std::vector<float> filtered = signal;
    
    // Simple moving average to estimate baseline
    int window_size = (int)(sampling_rate * 2);  // 2-second window
    std::vector<float> baseline(signal.size());
    
    for (int i = 0; i < signal.size(); i++) {
        int start = std::max(0, i - window_size/2);
        int end = std::min((int)signal.size(), i + window_size/2);
        baseline[i] = std::accumulate(signal.begin() + start, signal.begin() + end, 0.0) 
                      / (end - start);
    }
    
    // Subtract baseline
    for (int i = 0; i < signal.size(); i++) {
        filtered[i] = signal[i] - baseline[i];
    }
    
    return filtered;
}

// Normalize signal to [-1, 1]
std::vector<float> ECGPreprocessor::normalize(const std::vector<float>& signal) {
    float max_val = *std::max_element(signal.begin(), signal.end());
    float min_val = *std::min_element(signal.begin(), signal.end());
    float range = max_val - min_val;
    
    std::vector<float> normalized(signal.size());
    for (int i = 0; i < signal.size(); i++) {
        normalized[i] = 2.0 * (signal[i] - min_val) / range - 1.0;
    }
    
    return normalized;
}

// Remove artifacts using standard deviation threshold
std::vector<float> ECGPreprocessor::remove_artifacts(const std::vector<float>& signal, float threshold) {
    // Calculate mean and std dev
    float mean = std::accumulate(signal.begin(), signal.end(), 0.0) / signal.size();
    float variance = 0.0;
    for (float val : signal) {
        variance += (val - mean) * (val - mean);
    }
    float std_dev = std::sqrt(variance / signal.size());
    
    // Remove outliers
    std::vector<float> cleaned = signal;
    for (int i = 0; i < cleaned.size(); i++) {
        if (std::abs(cleaned[i] - mean) > threshold * std_dev) {
            // Replace with interpolation
            if (i > 0 && i < cleaned.size() - 1) {
                cleaned[i] = (cleaned[i-1] + cleaned[i+1]) / 2.0;
            }
        }
    }
    
    return cleaned;
}
