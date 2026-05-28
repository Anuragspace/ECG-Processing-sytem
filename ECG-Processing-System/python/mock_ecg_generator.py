import numpy as np
import json
import os
from datetime import datetime

class MockECGGenerator:
    def __init__(self, sampling_rate=250):
        self.fs = sampling_rate
        self.duration = 60  # 60 seconds of data
        
    def generate_normal_ecg(self):
        """Generate normal sinus rhythm ECG"""
        t = np.arange(0, self.duration, 1/self.fs)
        
        # Simulate P-QRS-T complex
        signal = np.zeros_like(t)
        
        # Heart rate: 72 bpm
        bpm = 72
        beat_interval = (60 / bpm) / (1/self.fs)
        
        for beat in range(int(self.duration * bpm / 60)):
            start = int(beat * beat_interval)
            
            # P wave (0.08s)
            p_start = start + 10
            p_end = p_start + int(0.08 * self.fs)
            if p_end < len(signal):
                signal[p_start:p_end] += 0.15 * np.sin(np.pi * np.arange(p_end - p_start) / (p_end - p_start))
            
            # QRS complex (0.12s)
            qrs_start = start + int(0.15 * self.fs)
            qrs_end = qrs_start + int(0.12 * self.fs)
            if qrs_end < len(signal):
                signal[qrs_start:qrs_end] += 1.6 * np.sin(np.pi * np.arange(qrs_end - qrs_start) / (qrs_end - qrs_start))
            
            # T wave (0.16s)
            t_start = qrs_end + int(0.04 * self.fs)
            t_end = t_start + int(0.16 * self.fs)
            if t_end < len(signal):
                signal[t_start:t_end] += 0.3 * np.sin(np.pi * np.arange(t_end - t_start) / (t_end - t_start))
        
        # Add baseline wander (low frequency noise)
        baseline = 0.5 * np.sin(2 * np.pi * 0.1 * t)
        
        # Add Gaussian noise
        noise = np.random.normal(0, 0.05, len(t))
        
        return signal + baseline + noise
    
    def generate_pvc_ecg(self):
        """Generate ECG with Premature Ventricular Contractions"""
        signal = self.generate_normal_ecg()
        
        # Insert 3-5 PVCs (wider QRS)
        pvc_positions = np.random.choice(len(signal), 4, replace=False)
        for pos in pvc_positions:
            if pos + 100 < len(signal):
                pvc = 2.0 * np.sin(np.pi * np.arange(100) / 100)
                signal[pos:pos+100] = pvc
        
        return signal
    
    def generate_afib_ecg(self):
        """Generate ECG with Atrial Fibrillation (irregular rhythm)"""
        signal = self.generate_normal_ecg()
        
        # Irregular RR intervals + random f-waves
        fibrillation = 0.3 * np.sin(2 * np.pi * 5 * np.arange(len(signal)) / self.fs)
        signal += fibrillation
        
        return signal
    
    def generate_bradycardia_ecg(self):
        """Generate ECG with Bradycardia (slow heart rate)"""
        t = np.arange(0, self.duration, 1/self.fs)
        signal = np.zeros_like(t)
        
        # Heart rate: 45 bpm (slow)
        bpm = 45
        beat_interval = (60 / bpm) / (1/self.fs)
        
        for beat in range(int(self.duration * bpm / 60)):
            start = int(beat * beat_interval)
            qrs_start = start + int(0.15 * self.fs)
            qrs_end = qrs_start + int(0.12 * self.fs)
            if qrs_end < len(signal):
                signal[qrs_start:qrs_end] += 1.6 * np.sin(np.pi * np.arange(qrs_end - qrs_start) / (qrs_end - qrs_start))
        
        noise = np.random.normal(0, 0.05, len(t))
        return signal + noise
    
    def save_ecg_to_file(self, signal, filename, label="Normal"):
        """Save ECG data to JSON file"""
        # Ensure directory exists
        os.makedirs("data/raw", exist_ok=True)
        
        data = {
            "timestamp": datetime.now().isoformat(),
            "sampling_rate": self.fs,
            "duration": self.duration,
            "label": label,
            "signal": signal.tolist()
        }
        with open(f"data/raw/{filename}.json", 'w') as f:
            json.dump(data, f)
        print(f"Saved: data/raw/{filename}.json")

# Generate mock data
if __name__ == "__main__":
    gen = MockECGGenerator()
    
    gen.save_ecg_to_file(gen.generate_normal_ecg(), "normal_ecg", "Normal")
    gen.save_ecg_to_file(gen.generate_pvc_ecg(), "pvc_ecg", "PVC")
    gen.save_ecg_to_file(gen.generate_afib_ecg(), "afib_ecg", "AFib")
    gen.save_ecg_to_file(gen.generate_bradycardia_ecg(), "bradycardia_ecg", "Bradycardia")
