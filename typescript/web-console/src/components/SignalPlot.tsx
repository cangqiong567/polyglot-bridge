import { useEffect, useRef } from 'react';
import type { SignalData } from '../api/types';

interface SignalPlotProps {
  signal: SignalData;
  width?: number;
  height?: number;
}

export function SignalPlot({ signal, width = 600, height = 200 }: SignalPlotProps) {
  const canvasRef = useRef<HTMLCanvasElement>(null);

  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;

    const ctx = canvas.getContext('2d');
    if (!ctx) return;

    ctx.clearRect(0, 0, width, height);

    const { samples } = signal;
    if (samples.length === 0) return;

    // Find max amplitude for scaling
    const maxVal = Math.max(...samples.map(Math.abs), 0.01);
    const midY = height / 2;
    const scaleY = midY / maxVal;

    ctx.strokeStyle = '#1a1a2e';
    ctx.lineWidth = 1.5;
    ctx.beginPath();

    for (let i = 0; i < samples.length; i++) {
      const x = (i / (samples.length - 1)) * width;
      const y = midY - samples[i] * scaleY;
      if (i === 0) ctx.moveTo(x, y);
      else ctx.lineTo(x, y);
    }
    ctx.stroke();

    // Center line
    ctx.strokeStyle = '#ddd';
    ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.moveTo(0, midY);
    ctx.lineTo(width, midY);
    ctx.stroke();
  }, [signal, width, height]);

  return (
    <div>
      <canvas ref={canvasRef} width={width} height={height}
        style={{ border: '1px solid #ccc', borderRadius: '4px' }} />
      <div style={{ fontSize: '0.8rem', color: '#666' }}>
        {signal.length} samples @ {signal.sample_rate} Hz
      </div>
    </div>
  );
}
