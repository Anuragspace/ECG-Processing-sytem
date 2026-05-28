import time
import json
import numpy as np

def benchmark_preprocessing(signal_size=1000, iterations=100):
    times = []
    for _ in range(iterations):
        start = time.time()
        # Simulate filtering
        np.convolve(signal_size * [1.0], [0.1, 0.2, 0.1])
        end = time.time()
        times.append((end - start) * 1000)  # Convert to ms
    
    avg_time = np.mean(times)
    std_dev = np.std(times)
    
    print(f"Preprocessing - Avg: {avg_time:.2f}ms, Std Dev: {std_dev:.2f}ms")
    
    return avg_time

def benchmark_qrs_detection(signal_size=1000, iterations=100):
    times = []
    for _ in range(iterations):
        start = time.time()
        # Simulate QRS detection
        np.diff(signal_size * [1.0])
        end = time.time()
        times.append((end - start) * 1000)
    
    avg_time = np.mean(times)
    print(f"QRS Detection - Avg: {avg_time:.2f}ms")
    
    return avg_time

if __name__ == "__main__":
    print("🔬 ECG Processing Performance Benchmark\n")
    
    preproc_time = benchmark_preprocessing()
    qrs_time = benchmark_qrs_detection()
    
    total_latency = preproc_time + qrs_time
    print(f"\nTotal Pipeline Latency: {total_latency:.2f}ms")
    print(f"Target Latency: <200ms ✓" if total_latency < 200 else f"Target Latency: <200ms ✗")
