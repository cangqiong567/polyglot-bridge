import type {
  MatrixData, SignalData, ImageData,
  ClassifyImageResponse, AnalyzeSignalResponse,
  FftResult, ScalarResult,
} from './types';

const BASE = '/api/v1';

async function post<T>(path: string, body: unknown): Promise<T> {
  const res = await fetch(`${BASE}${path}`, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  });
  if (!res.ok) {
    const text = await res.text();
    throw new Error(`API error (${res.status}): ${text}`);
  }
  return res.json();
}

export const api = {
  matrix: {
    create: (rows: number, cols: number, fillValue?: number) =>
      post<MatrixData>('/matrix/create', { rows, cols, fill_value: fillValue }),
    multiply: (a: MatrixData, b: MatrixData) =>
      post<MatrixData>('/matrix/multiply', { a, b }),
    add: (a: MatrixData, b: MatrixData) =>
      post<MatrixData>('/matrix/add', { a, b }),
    subtract: (a: MatrixData, b: MatrixData) =>
      post<MatrixData>('/matrix/subtract', { a, b }),
    transpose: (input: MatrixData) =>
      post<MatrixData>('/matrix/transpose', { input }),
    fill: (matrix: MatrixData, value: number) =>
      post<MatrixData>('/matrix/fill', { matrix, value }),
    trace: (matrix: MatrixData) =>
      post<ScalarResult>('/matrix/trace', { matrix }),
    determinant: (matrix: MatrixData) =>
      post<ScalarResult>('/matrix/determinant', { matrix }),
    inverse: (input: MatrixData) =>
      post<MatrixData>('/matrix/inverse', { input }),
    hadamard: (a: MatrixData, b: MatrixData) =>
      post<MatrixData>('/matrix/hadamard', { a, b }),
  },

  signal: {
    create: (length: number, sampleRate: number) =>
      post<SignalData>('/signal/create', { length, sample_rate: sampleRate }),
    lowpass: (signal: SignalData, cutoff: number) =>
      post<SignalData>('/signal/lowpass', { signal, cutoff }),
    highpass: (signal: SignalData, cutoff: number) =>
      post<SignalData>('/signal/highpass', { signal, cutoff }),
    generateSine: (length: number, sampleRate: number, frequency: number, amplitude: number) =>
      post<SignalData>('/signal/generate-sine', {
        length, sample_rate: sampleRate, frequency, amplitude,
      }),
    fft: (signal: SignalData) =>
      post<FftResult>('/signal/fft', { signal }),
    bandpass: (signal: SignalData, lowCutoff: number, highCutoff: number) =>
      post<SignalData>('/signal/bandpass', { signal, low_cutoff: lowCutoff, high_cutoff: highCutoff }),
    movingAverage: (signal: SignalData, windowSize: number) =>
      post<SignalData>('/signal/moving-average', { signal, window_size: windowSize }),
    convolve: (a: SignalData, b: SignalData) =>
      post<SignalData>('/signal/convolve', { a, b }),
  },

  image: {
    create: (width: number, height: number) =>
      post<ImageData>('/image/create', { width, height }),
    resize: (image: ImageData, newWidth: number, newHeight: number) =>
      post<ImageData>('/image/resize', { image, new_width: newWidth, new_height: newHeight }),
    conv2d: (image: ImageData, kernel: number[], kernelRows: number, kernelCols: number) =>
      post<ImageData>('/image/conv2d', { image, kernel, kernel_rows: kernelRows, kernel_cols: kernelCols }),
    threshold: (image: ImageData, threshold: number) =>
      post<ImageData>('/image/threshold', { image, threshold }),
    histogramEqualize: (image: ImageData) =>
      post<ImageData>('/image/histogram-equalize', { image }),
    flip: (image: ImageData, direction: number) =>
      post<ImageData>('/image/flip', { image, direction }),
    rotate: (image: ImageData, angleDeg: number) =>
      post<ImageData>('/image/rotate', { image, angle_deg: angleDeg }),
    adjustBrightness: (image: ImageData, brightness: number, contrast: number) =>
      post<ImageData>('/image/adjust-brightness', { image, brightness, contrast }),
  },

  ai: {
    classifyImage: (image: ImageData) =>
      post<ClassifyImageResponse>('/ai/classify-image', { image }),
    analyzeSignal: (signal: SignalData) =>
      post<AnalyzeSignalResponse>('/ai/analyze-signal', { signal }),
  },
};
