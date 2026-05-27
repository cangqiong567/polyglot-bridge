import { useState, type FormEvent } from 'react';
import { api } from '../api/client';
import type { ImageData } from '../api/types';
import { ImageViewer } from '../components/ImageViewer';
import { OperationForm, formStyle, inputStyle, labelStyle, btnStyle } from '../components/OperationForm';

export function ImagePage() {
  const [image, setImage] = useState<ImageData | null>(null);
  const [error, setError] = useState<string | null>(null);

  const [width, setWidth] = useState('16');
  const [height, setHeight] = useState('16');
  const [newWidth, setNewWidth] = useState('32');
  const [newHeight, setNewHeight] = useState('32');
  const [threshold, setThreshold] = useState('0.5');
  const [kernelSize, setKernelSize] = useState('3');
  const [angleDeg, setAngleDeg] = useState('90');
  const [brightness, setBrightness] = useState('0.2');
  const [contrast, setContrast] = useState('1.5');

  const handleCreate = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    try {
      const img = await api.image.create(Number(width), Number(height));
      // Fill with a simple gradient
      const w = Number(width), h = Number(height);
      for (let i = 0; i < w * h; i++) {
        img.pixels[i] = (i % (w + 1)) / w;
      }
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleResize = async (e: FormEvent) => {
    e.preventDefault();
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.resize(image, Number(newWidth), Number(newHeight));
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleThreshold = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.threshold(image, Number(threshold));
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleEdgeDetect = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const k = Number(kernelSize);
      const kernel: number[] = [];
      const center = k * k - 1;
      for (let i = 0; i < k * k; i++) kernel.push(i === Math.floor(k * k / 2) ? center : -1);
      const img = await api.image.conv2d(image, kernel, k, k);
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleHistogramEqualize = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.histogramEqualize(image);
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleFlipHorizontal = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.flip(image, 0);
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleFlipVertical = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.flip(image, 1);
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleRotate = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.rotate(image, Number(angleDeg));
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  const handleAdjustBrightness = async () => {
    if (!image) { setError('Create an image first'); return; }
    setError(null);
    try {
      const img = await api.image.adjustBrightness(image, Number(brightness), Number(contrast));
      setImage(img);
    } catch (err: any) { setError(err.message); }
  };

  return (
    <div>
      <h2>Image Processing</h2>

      <OperationForm onSubmit={handleCreate} title="Create Image">
        <label style={labelStyle}>Width
          <input style={inputStyle} value={width} onChange={e => setWidth(e.target.value)} />
        </label>
        <label style={labelStyle}>Height
          <input style={inputStyle} value={height} onChange={e => setHeight(e.target.value)} />
        </label>
      </OperationForm>

      {image && (
        <>
          <OperationForm onSubmit={handleResize} title="Resize">
            <label style={labelStyle}>New Width
              <input style={inputStyle} value={newWidth} onChange={e => setNewWidth(e.target.value)} />
            </label>
            <label style={labelStyle}>New Height
              <input style={inputStyle} value={newHeight} onChange={e => setNewHeight(e.target.value)} />
            </label>
          </OperationForm>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Threshold
                <input style={{ ...inputStyle, width: '80px' }} value={threshold} onChange={e => setThreshold(e.target.value)} />
              </label>
            </div>
            <button onClick={handleThreshold} style={btnStyle}>Apply Threshold</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Kernel Size
                <input style={{ ...inputStyle, width: '80px' }} value={kernelSize} onChange={e => setKernelSize(e.target.value)} />
              </label>
            </div>
            <button onClick={handleEdgeDetect} style={btnStyle}>Edge Detect</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', flexWrap: 'wrap' }}>
            <button onClick={handleHistogramEqualize} style={btnStyle}>Histogram Equalize</button>
            <button onClick={handleFlipHorizontal} style={btnStyle}>Flip Horizontal</button>
            <button onClick={handleFlipVertical} style={btnStyle}>Flip Vertical</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Angle
                <input style={{ ...inputStyle, width: '80px' }} value={angleDeg} onChange={e => setAngleDeg(e.target.value)} />
              </label>
            </div>
            <button onClick={handleRotate} style={btnStyle}>Rotate</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Brightness
                <input style={{ ...inputStyle, width: '80px' }} value={brightness} onChange={e => setBrightness(e.target.value)} />
              </label>
            </div>
            <div>
              <label style={labelStyle}>Contrast
                <input style={{ ...inputStyle, width: '80px' }} value={contrast} onChange={e => setContrast(e.target.value)} />
              </label>
            </div>
            <button onClick={handleAdjustBrightness} style={btnStyle}>Adjust Brightness</button>
          </div>
        </>
      )}

      {error && <div style={{ color: 'red', marginBottom: '0.5rem' }}>{error}</div>}
      {image && <ImageViewer image={image} />}
    </div>
  );
}
