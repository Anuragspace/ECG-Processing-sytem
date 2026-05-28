#include <iostream>
#include "threading_manager.h"

int main() {
    std::cout << "=== Real-Time ECG Processing System ===" << std::endl;
    std::cout << "Starting multi-threaded signal processor..." << std::endl;
    
    ThreadingManager tm;
    tm.start();
    
    // Run for 60 seconds
    std::this_thread::sleep_for(std::chrono::seconds(60));
    
    tm.stop();
    
    std::cout << "Processing complete. Check ecg_output.log for results." << std::endl;
    
    return 0;
}
