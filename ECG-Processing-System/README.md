# Real-Time ECG Signal Processing System

## Project Overview
Build a **real-time, multi-threaded ECG signal processing and arrhythmia detection system** that demonstrates embedded systems expertise through signal processing, real-time constraints, and medical device architecture.

## Setup Instructions

1.  **Python Environment Setup:**
    ```bash
    python -m venv venv
    .\venv\Scripts\activate
    pip install -r requirements.txt
    ```

2.  **Generate Mock Data:**
    ```bash
    python python/mock_ecg_generator.py
    ```

3.  **C++ Build Setup:**
    ```bash
    cd build
    cmake ..
    cmake --build .
    ```

4.  **Run Application:**
    ```bash
    ./Debug/ecg_processor.exe 
    # or just ecg_processor depending on generator
    ```

5.  **Run Dashboard:**
    ```bash
    python python/visualizer.py
    ```
