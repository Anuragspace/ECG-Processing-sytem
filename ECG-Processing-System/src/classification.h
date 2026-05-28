#ifndef CLASSIFICATION_H
#define CLASSIFICATION_H

#include <vector>
#include <string>
#include "feature_extraction.h"

enum class ArrhythmiaType {
    NORMAL = 0,
    PVC = 1,
    PAC = 2,
    VT = 3,
    AFIB = 4
};

struct ClassificationResult {
    ArrhythmiaType type;
    float confidence;
    std::string diagnosis;
    std::string recommendation;
};

class ArrhythmiaClassifier {
private:
    // Rule-based thresholds
    float hr_bradycardia_threshold;   // < 60 bpm
    float hr_tachycardia_threshold;   // > 100 bpm
    float hrv_afib_threshold;         // HRV > 50ms indicates AFib
    float pvc_threshold;              // PVC count > 3 per minute
    
public:
    ArrhythmiaClassifier();
    
    // Rule-based classification (Option A: Fast, ~90% accuracy)
    ClassificationResult classify_rule_based(const ECGFeatures& features);
    
    // ML-based classification (Option B: Slow, ~96% accuracy)
    ClassificationResult classify_ml_based(const std::vector<float>& signal);
    
    // Combined classification
    ClassificationResult classify(const ECGFeatures& features, 
                                 const std::vector<float>& signal);
};

#endif
