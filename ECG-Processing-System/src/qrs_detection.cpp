#include "qrs_detection.h"
#include <algorithm>
#include <cmath>
#include <numeric>

QRSDetector::QRSDetector(float fs, float threshold) 
    : sampling_rate(fs), threshold_factor(threshold),
      spki(0.0), npki(0.0), threshold_i1(0.0) {}

std::vector<QRSPeak> QRSDetector::detect_qrs(const std::vector<float>& signal) {
    std::vector<QRSPeak> peaks;
    
    // Step 1: Derivative (edge detection)
    std::vector<float> derivative(signal.size() - 1);
    for (int i = 1; i < signal.size(); i++) {
        derivative[i-1] = signal[i] - signal[i-1];
    }
    
    // Step 2: Squaring (emphasize peaks)
    std::vector<float> squared(derivative.size());
    for (int i = 0; i < derivative.size(); i++) {
        squared[i] = derivative[i] * derivative[i];
    }
    
    // Step 3: Moving window integration (12 samples = 48ms @ 250Hz)
    int window_size = (int)(0.048 * sampling_rate);
    std::vector<float> integrated(squared.size());
    
    for (int i = window_size; i < squared.size(); i++) {
        float sum = 0.0;
        for (int j = 0; j < window_size; j++) {
            sum += squared[i - window_size + 1 + j];
        }
        integrated[i] = sum / window_size;
    }
    
    // Initialize thresholds if first run
    if (spki == 0.0) {
        float max_val = *std::max_element(integrated.begin(), integrated.end());
        spki = 0.25 * max_val;
        npki = 0.5 * spki;
        threshold_i1 = npki + 0.25 * (spki - npki);
    }
    
    // Step 5: Find peaks above threshold
    int refractory_period = (int)(0.2 * sampling_rate);  // 200ms to avoid double detection
    
    for (int i = refractory_period; i < integrated.size() - refractory_period; i++) {
        // Local peak detection
        if (integrated[i] > integrated[i-1] && integrated[i] > integrated[i+1]) {
            
            float peak_val = integrated[i];
            
            if (peak_val > threshold_i1) {
                // QRS Detected
                
                // Find maximum in this region (actual R peak in original signal)
                int max_pos = i;
                for (int j = i - 10; j < i + 10 && j < signal.size(); j++) {
                    if (j >= 0 && signal[j] > signal[max_pos]) {
                        max_pos = j;
                    }
                }
                
                QRSPeak peak;
                peak.position = max_pos;
                peak.amplitude = signal[max_pos];
                peak.rr_interval = 0.0;
                
                if (!peaks.empty()) {
                    peak.rr_interval = (max_pos - peaks.back().position) * 1000.0 / sampling_rate;
                }
                
                peaks.push_back(peak);
                
                // Update Signal Peak
                update_thresholds(peak_val, true);
                
                i += refractory_period;  // Skip refractory period
            } else {
                // Noise Peak
                update_thresholds(peak_val, false);
            }
        }
    }
    
    return peaks;
}

float QRSDetector::calculate_heart_rate(const std::vector<QRSPeak>& peaks) {
    if (peaks.size() < 2) return 0.0;
    
    // Average RR interval
    float avg_rr = 0.0;
    for (int i = 1; i < peaks.size(); i++) {
        avg_rr += peaks[i].rr_interval;
    }
    avg_rr /= (peaks.size() - 1);
    
    // HR = 60000 / RR_interval (in ms)
    return 60000.0 / avg_rr;
}

float QRSDetector::adaptive_threshold(float peak_val) {
    return threshold_i1;
}

void QRSDetector::update_thresholds(float peak_val, bool is_qrs) {
    if (is_qrs) {
        spki = 0.125 * peak_val + 0.875 * spki;
    } else {
        npki = 0.125 * peak_val + 0.875 * npki;
    }
    threshold_i1 = npki + 0.25 * (spki - npki);
}
