export interface MatrixData {
  rows: number;
  cols: number;
  data: number[];
}

export interface SignalData {
  length: number;
  sample_rate: number;
  samples: number[];
}

export interface ImageData {
  width: number;
  height: number;
  pixels: number[];
}

export interface ClassifyImageResponse {
  labels: string[];
  confidences: number[];
}

export interface AnalyzeSignalResponse {
  anomaly_detected: boolean;
  anomaly_score: number;
  description: string;
}

export interface FftResult {
  real: number[];
  imag: number[];
}

export interface ScalarResult {
  value: number;
}
