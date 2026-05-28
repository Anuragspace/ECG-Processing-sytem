#include "feature_extraction.h"
#include <algorithm>
#include <cmath>
#include <numeric>

FeatureExtractor::FeatureExtractor(float fs) : sampling_rate(fs) {}

ECGFeatures FeatureExtractor::extract_features(const std::vector<float>& signal, 
                                              const std::vector<QRSPeak>& peaks) {
    ECGFeatures features;
    
    QRSDetector detector(sampling_rate);
    features.heart_rate = detector.calculate_heart_rate(peaks);
    
    // Extract RR intervals
    for (int i = 1; i < peaks.size(); i++) {
        features.rr_intervals.push_back(peaks[i].rr_interval);
    }
    
    // Calculate HRV
    features.hrv = calculate_hrv(features.rr_intervals);
    
    // QRS duration (samples)
    if (peaks.size() > 0) {
        features.qrs_duration = 0.12;  // Standard ~120ms
    }
    
    // ST segment
    if (peaks.size() > 0) {
        features.st_elevation = calculate_st_segment(signal, peaks[0]);
    }
    
    // PVC count
    features.pvc_count = count_pvcs(features.rr_intervals);
    
    return features;
}

float FeatureExtractor::calculate_hrv(const std::vector<float>& rr_intervals) {
    if (rr_intervals.size() < 2) return 0.0;
    
    // SDNN: Standard deviation of RR intervals
    float mean_rr = std::accumulate(rr_intervals.begin(), rr_intervals.end(), 0.0) 
                    / rr_intervals.size();
    
    float variance = 0.0;
    for (float rr : rr_intervals) {
        variance += (rr - mean_rr) * (rr - mean_rr);
    }
    
    return std::sqrt(variance / rr_intervals.size());
}

float FeatureExtractor::calculate_st_segment(const std::vector<float>& signal, 
                                           const QRSPeak& peak) {
    // ST segment starts ~80ms after R peak
    int st_start = peak.position + (int)(0.08 * sampling_rate);
    int st_end = st_start + (int)(0.04 * sampling_rate);
    
    if (st_end < signal.size()) {
        float st_mean = std::accumulate(signal.begin() + st_start, 
                                       signal.begin() + st_end, 0.0) 
                        / (st_end - st_start);
        return st_mean;
    }
    
    return 0.0;
}

int FeatureExtractor::count_pvcs(const std::vector<float>& rr_intervals) {
    if (rr_intervals.size() < 2) return 0;
    
    float mean_rr = std::accumulate(rr_intervals.begin(), rr_intervals.end(), 0.0) 
                    / rr_intervals.size();
    
    int pvc_count = 0;
    for (float rr : rr_intervals) {
        // PVC has abnormally short RR interval (typically <0.8 * normal)
        if (rr < mean_rr * 0.8) {
            pvc_count++;
        }
    }
    
    return pvc_count;
}
