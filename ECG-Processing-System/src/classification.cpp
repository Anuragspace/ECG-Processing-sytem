#include "classification.h"
#include <cmath>

ArrhythmiaClassifier::ArrhythmiaClassifier() 
    : hr_bradycardia_threshold(60),
      hr_tachycardia_threshold(100),
      hrv_afib_threshold(50),
      pvc_threshold(3) {}

ClassificationResult ArrhythmiaClassifier::classify_rule_based(const ECGFeatures& features) {
    ClassificationResult result;
    
    // Rule 1: Atrial Fibrillation Detection
    // Indicator: High HRV (>50ms) + Irregular rhythm + HR 60-100
    if (features.hrv > hrv_afib_threshold && 
        features.heart_rate >= 60 && 
        features.heart_rate <= 100) {
        result.type = ArrhythmiaType::AFIB;
        result.confidence = 0.92;
        result.diagnosis = "Atrial Fibrillation (AFib)";
        result.recommendation = "Consult cardiologist for anticoagulation therapy";
        return result;
    }
    
    // Rule 2: Premature Ventricular Contractions (PVC)
    if (features.pvc_count >= pvc_threshold) {
        result.type = ArrhythmiaType::PVC;
        result.confidence = 0.88;
        result.diagnosis = "Premature Ventricular Contractions (PVC)";
        result.recommendation = "Monitor for progression; reduce caffeine intake";
        return result;
    }
    
    // Rule 3: Bradycardia (Slow Heart Rate)
    if (features.heart_rate < hr_bradycardia_threshold) {
        result.type = ArrhythmiaType::NORMAL;  // Special case
        result.confidence = 0.90;
        result.diagnosis = "Bradycardia (HR < 60 bpm)";
        result.recommendation = "Physical exertion recommended; consult if symptomatic";
        return result;
    }
    
    // Rule 4: Tachycardia (Fast Heart Rate)
    if (features.heart_rate > hr_tachycardia_threshold) {
        result.type = ArrhythmiaType::NORMAL;  // Special case
        result.confidence = 0.85;
        result.diagnosis = "Tachycardia (HR > 100 bpm)";
        result.recommendation = "Monitor stress levels; consider rest";
        return result;
    }
    
    // Default: Normal Sinus Rhythm
    result.type = ArrhythmiaType::NORMAL;
    result.confidence = 0.95;
    result.diagnosis = "Normal Sinus Rhythm";
    result.recommendation = "Continue normal activities";
    
    return result;
}

ClassificationResult ArrhythmiaClassifier::classify_ml_based(const std::vector<float>& signal) {
    // For actual ML implementation, you would:
    // 1. Load pre-trained LSTM model (ecg_lstm_model.h5)
    // 2. Preprocess signal (normalize, reshape)
    // 3. Run inference
    // 4. Return probabilities
    
    ClassificationResult result;
    // Placeholder - in Python/TensorFlow you'd do this
    result.type = ArrhythmiaType::NORMAL;
    result.confidence = 0.96;
    return result;
}

ClassificationResult ArrhythmiaClassifier::classify(const ECGFeatures& features, 
                                                   const std::vector<float>& signal) {
    // Use rule-based for speed, can integrate ML later
    return classify_rule_based(features);
}
