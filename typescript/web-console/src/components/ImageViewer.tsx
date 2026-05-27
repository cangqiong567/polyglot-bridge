import { useEffect, useRef } from 'react';
import type { ImageData } from '../api/types';

interface ImageViewerProps {
  image: ImageData;
  maxSize?: number;
}

export function ImageViewer({ image, maxSize = 400 }: ImageViewerProps) {
  const canvasRef = useRef<HTMLCanvasElement>(null);

  const scale = Math.min(maxSize / image.width, maxSize / image.height, 1);
  const displayW = Math.round(image.width * scale);
  const displayH = Math.round(image.height * scale);

  useEffect(() => {
    const canvas = canvasRef.current;
    if (!canvas) return;

    const ctx = canvas.getContext('2d');
    if (!ctx) return;

    // Create offscreen canvas at original size to render pixels
    const offscreen = new OffscreenCanvas(image.width, image.height);
    const offCtx = offscreen.getContext('2d');
    if (!offCtx) return;

    const imgData = offCtx.createImageData(image.width, image.height);
    for (let i = 0; i < image.pixels.length; i++) {
      const val = Math.max(0, Math.min(255, Math.round(image.pixels[i] * 255)));
      imgData.data[i * 4]     = val;     // R
      imgData.data[i * 4 + 1] = val;     // G
      imgData.data[i * 4 + 2] = val;     // B
      imgData.data[i * 4 + 3] = 255;     // A
    }
    offCtx.putImageData(imgData, 0, 0);

    // Draw scaled
    ctx.imageSmoothingEnabled = false;
    ctx.drawImage(offscreen, 0, 0, displayW, displayH);
  }, [image, displayW, displayH]);

  return (
    <div>
      <canvas ref={canvasRef} width={displayW} height={displayH}
        style={{ border: '1px solid #ccc', borderRadius: '4px' }} />
      <div style={{ fontSize: '0.8rem', color: '#666' }}>
        {image.width} &times; {image.height}
      </div>
    </div>
  );
}
