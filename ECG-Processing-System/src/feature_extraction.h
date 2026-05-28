#ifndef FEATURE_EXTRACTION_H
#define FEATURE_EXTRACTION_H

#include <vector>
#include "qrs_detection.h"

struct ECGFeatures {
    float heart_rate;
    float hrv;                  // Heart Rate Variability
    float qrs_duration;
    float st_elevation;
    float pr_interval;
    std::vector<float> rr_intervals;
    float pvc_count;
};

class FeatureExtractor {
private:
    float sampling_rate;
    
public:
    FeatureExtractor(float fs = 250.0);
    
    ECGFeatures extract_features(const std::vector<float>& signal, 
                                 const std::vector<QRSPeak>& peaks);
    
    // Heart Rate Variability metrics
    float calculate_hrv(const std::vector<float>& rr_intervals);
    
    // ST segment elevation/depression
    float calculate_st_segment(const std::vector<float>& signal, 
                               const QRSPeak& peak);
    
    // Detect premature contractions
    int count_pvcs(const std::vector<float>& rr_intervals);
};

#endif
