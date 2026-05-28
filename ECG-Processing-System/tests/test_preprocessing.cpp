#include <cassert>
#include <iostream>
#include "../src/preprocessing.h"

void test_normalize() {
    ECGPreprocessor prep;
    std::vector<float> signal = {1.0, 2.0, 3.0, 4.0, 5.0};
    std::vector<float> normalized = prep.normalize(signal);
    
    assert(normalized[0] >= -1.0 && normalized[0] <= 1.0);
    assert(normalized[4] >= -1.0 && normalized[4] <= 1.0);
    
    std::cout << "✓ test_normalize passed" << std::endl;
}

void test_filter() {
    ECGPreprocessor prep;
    std::vector<float> signal(250, 0.5);
    std::vector<float> filtered = prep.bandpass_filter(signal);
    
    assert(filtered.size() == signal.size());
    
    std::cout << "✓ test_filter passed" << std::endl;
}

int main() {
    test_normalize();
    test_filter();
    std::cout << "\nAll tests passed! ✓" << std::endl;
    return 0;
}
