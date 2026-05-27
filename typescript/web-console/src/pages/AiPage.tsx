import { useState, type FormEvent } from 'react';
import { api } from '../api/client';
import type { ImageData, ClassifyImageResponse, AnalyzeSignalResponse } from '../api/types';
import { ImageViewer } from '../components/ImageViewer';
import { SignalPlot } from '../components/SignalPlot';
import { OperationForm, formStyle, inputStyle, labelStyle, btnStyle } from '../components/OperationForm';

export function AiPage() {
  const [imageResult, setImageResult] = useState<ClassifyImageResponse | null>(null);
  const [signalResult, setSignalResult] = useState<AnalyzeSignalResponse | null>(null);
  const [demoImage, setDemoImage] = useState<ImageData | null>(null);
  const [demoSignal, setDemoSignal] = useState<typeof import('../api/types').SignalData | null>(null);
  const [error, setError] = useState<string | null>(null);

  const handleClassify = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    try {
      // Create a small test image
      const img = await api.image.create(8, 8);
      for (let i = 0; i < 64; i++) img.pixels[i] = Math.random();
      setDemoImage(img);
      const res = await api.ai.classifyImage(img);
      setImageResult(res);
    } catch (err: any) { setError(err.message); }
  };

  const handleAnalyzeSignal = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    try {
      const sig = await api.signal.generateSine(1000, 44100, 400, 0.9);
      setDemoSignal(sig as any);
      const res = await api.ai.analyzeSignal(sig);
      setSignalResult(res);
    } catch (err: any) { setError(err.message); }
  };

  return (
    <div>
      <h2>AI Inference</h2>

      <OperationForm onSubmit={handleClassify} title="Image Classification">
        <p style={{ fontSize: '0.85rem', color: '#666', margin: '0 0 0.75rem' }}>
          Creates a random 8x8 image and runs stub classifier inference.
        </p>
      </OperationForm>

      {demoImage && (
        <div style={{ marginBottom: '1rem' }}>
          <ImageViewer image={demoImage} maxSize={160} />
        </div>
      )}

      {imageResult && (
        <div style={cardStyle}>
          <strong>Classification Results:</strong>
          <ul style={{ margin: '0.5rem 0' }}>
            {imageResult.labels.map((label, i) => (
              <li key={label}>
                {label}: {(imageResult!.confidences[i] * 100).toFixed(1)}%
              </li>
            ))}
          </ul>
        </div>
      )}

      <OperationForm onSubmit={handleAnalyzeSignal} title="Signal Anomaly Detection">
        <p style={{ fontSize: '0.85rem', color: '#666', margin: '0 0 0.75rem' }}>
          Generates a 400 Hz sine wave and runs stub anomaly detection.
        </p>
      </OperationForm>

      {demoSignal && (
        <div style={{ marginBottom: '1rem' }}>
          <SignalPlot signal={demoSignal as any} width={400} height={120} />
        </div>
      )}

      {signalResult && (
        <div style={cardStyle}>
          <strong>Signal Analysis:</strong>
          <ul style={{ margin: '0.5rem 0' }}>
            <li>Anomaly detected: {signalResult.anomaly_detected ? 'Yes' : 'No'}</li>
            <li>Anomaly score: {(signalResult.anomaly_score * 100).toFixed(1)}%</li>
            <li>Description: {signalResult.description}</li>
          </ul>
        </div>
      )}

      {error && <div style={{ color: 'red', marginBottom: '0.5rem' }}>{error}</div>}
    </div>
  );
}

const cardStyle: React.CSSProperties = {
  background: '#f0f8ff',
  border: '1px solid #b8d4e8',
  borderRadius: '6px',
  padding: '1rem',
  marginBottom: '1rem',
  maxWidth: '400px',
};
