#ifndef PREPROCESSING_H
#define PREPROCESSING_H

#include <vector>
#include <cmath>

class ECGPreprocessor {
private:
    float sampling_rate;
    int filter_order;
    
public:
    ECGPreprocessor(float fs = 250.0, int order = 4);
    
    // Butterworth bandpass filter (0.5-40 Hz)
    std::vector<float> bandpass_filter(const std::vector<float>& signal);
    
    // Remove baseline wander (high-pass filter)
    std::vector<float> remove_baseline_wander(const std::vector<float>& signal);
    
    // Normalize signal
    std::vector<float> normalize(const std::vector<float>& signal);
    
    // Detect and remove artifacts
    std::vector<float> remove_artifacts(const std::vector<float>& signal, float threshold = 3.0);
};

#endif
