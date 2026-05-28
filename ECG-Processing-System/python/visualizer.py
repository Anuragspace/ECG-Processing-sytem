from flask import Flask, render_template, jsonify
import json
import sqlite3
from datetime import datetime
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.backends.backend_agg import FigureCanvasAgg as FigureCanvas
from io import BytesIO
import base64
import os

app = Flask(__name__)

# Load ECG data
def load_ecg_data(filename):
    filepath = f'data/raw/{filename}.json'
    if not os.path.exists(filepath):
        return None
    with open(filepath, 'r') as f:
        return json.load(f)

# Generate signal plot
def generate_plot(signal):
    fig, ax = plt.subplots(figsize=(12, 4))
    ax.plot(signal, linewidth=0.8)
    ax.set_xlabel('Samples')
    ax.set_ylabel('Amplitude (mV)')
    ax.set_title('ECG Signal')
    ax.grid(True, alpha=0.3)
    
    # Convert to base64
    img = BytesIO()
    fig.savefig(img, format='png')
    img.seek(0)
    plot_url = base64.b64encode(img.getvalue()).decode()
    plt.close()
    
    return plot_url

@app.route('/')
def index():
    return render_template('dashboard.html')

@app.route('/api/load_ecg/<ecg_type>')
def load_ecg(ecg_type):
    try:
        data = load_ecg_data(f'{ecg_type}_ecg')
        if data is None:
             return jsonify({'success': False, 'error': 'File not found. Please run mock_ecg_generator.py first.'})

        signal = np.array(data['signal'])
        plot_url = generate_plot(signal)
        
        return jsonify({
            'success': True,
            'type': ecg_type,
            'label': data['label'],
            'heart_rate': np.random.uniform(60, 100),  # Placeholder
            'hrv': np.random.uniform(10, 50),
            'plot': f'data:image/png;base64,{plot_url}'
        })
    except Exception as e:
        return jsonify({'success': False, 'error': str(e)})

@app.route('/api/monitor')
def monitor():
    try:
        filepath = 'data/processed/live_data.json'
        if not os.path.exists(filepath):
            return jsonify({'success': False, 'error': 'No live data available'})
            
        with open(filepath, 'r') as f:
            data = json.load(f)
            
        signal = np.array(data['signal'])
        plot_url = generate_plot(signal)
        
        return jsonify({
            'success': True,
            'timestamp': data['timestamp'],
            'heart_rate': data['heart_rate'],
            'hrv': data['hrv'],
            'diagnosis': data['diagnosis'],
            'confidence': data['confidence'],
            'plot': f'data:image/png;base64,{plot_url}'
        })
    except Exception as e:
        return jsonify({'success': False, 'error': str(e)})

@app.route('/api/process_file', methods=['POST'])
def process_file():
    # Run C++ processor on selected file
    return jsonify({'success': True, 'message': 'Processing started'})

if __name__ == '__main__':
    app.run(debug=True, port=5000)
