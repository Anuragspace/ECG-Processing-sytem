#ifndef QRS_DETECTION_H
#define QRS_DETECTION_H

#include <vector>

struct QRSPeak {
    int position;
    float amplitude;
    float rr_interval;  // milliseconds
};

class QRSDetector {
private:
    float sampling_rate;
    float threshold_factor;
    
    // State for adaptive thresholding
    float spki; // Signal Peak
    float npki; // Noise Peak
    float threshold_i1;
    
public:
    QRSDetector(float fs = 250.0, float threshold = 0.6);
    
    // Pan-Tompkins QRS detection algorithm
    std::vector<QRSPeak> detect_qrs(const std::vector<float>& signal);
    
    // Calculate heart rate from RR intervals
    float calculate_heart_rate(const std::vector<QRSPeak>& peaks);
    
    // Adaptive threshold for varying signal amplitude
    float adaptive_threshold(float peak_val);
    
    // Update thresholds based on detection
    void update_thresholds(float peak_val, bool is_qrs);
};

#endif
