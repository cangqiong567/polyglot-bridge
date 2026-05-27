import { useState, type FormEvent } from 'react';
import { api } from '../api/client';
import type { SignalData, FftResult } from '../api/types';
import { SignalPlot } from '../components/SignalPlot';
import { OperationForm, formStyle, inputStyle, labelStyle, btnStyle } from '../components/OperationForm';

export function SignalPage() {
  const [signal, setSignal] = useState<SignalData | null>(null);
  const [fftResult, setFftResult] = useState<FftResult | null>(null);
  const [error, setError] = useState<string | null>(null);

  const [length, setLength] = useState('1000');
  const [rate, setRate] = useState('44100');
  const [freq, setFreq] = useState('440');
  const [amp, setAmp] = useState('1.0');
  const [cutoff, setCutoff] = useState('500');
  const [lowCutoff, setLowCutoff] = useState('200');
  const [highCutoff, setHighCutoff] = useState('2000');
  const [windowSize, setWindowSize] = useState('10');

  const handleGenerate = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.generateSine(
        Number(length), Number(rate), Number(freq), Number(amp),
      );
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  const handleLowpass = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.lowpass(signal, Number(cutoff));
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  const handleHighpass = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.highpass(signal, Number(cutoff));
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  const handleFft = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    try {
      const r = await api.signal.fft(signal);
      setFftResult(r);
    } catch (err: any) { setError(err.message); }
  };

  const handleBandpass = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.bandpass(signal, Number(lowCutoff), Number(highCutoff));
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  const handleMovingAverage = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.movingAverage(signal, Number(windowSize));
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  const handleConvolve = async () => {
    if (!signal) { setError('Generate a signal first'); return; }
    setError(null);
    setFftResult(null);
    try {
      const s = await api.signal.convolve(signal, signal);
      setSignal(s);
    } catch (err: any) { setError(err.message); }
  };

  return (
    <div>
      <h2>Signal Processing</h2>

      <OperationForm onSubmit={handleGenerate} title="Generate Sine Wave">
        <label style={labelStyle}>Length
          <input style={inputStyle} value={length} onChange={e => setLength(e.target.value)} />
        </label>
        <label style={labelStyle}>Sample Rate
          <input style={inputStyle} value={rate} onChange={e => setRate(e.target.value)} />
        </label>
        <label style={labelStyle}>Frequency (Hz)
          <input style={inputStyle} value={freq} onChange={e => setFreq(e.target.value)} />
        </label>
        <label style={labelStyle}>Amplitude
          <input style={inputStyle} value={amp} onChange={e => setAmp(e.target.value)} />
        </label>
      </OperationForm>

      {signal && (
        <>
          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Cutoff (Hz)
                <input style={inputStyle} value={cutoff} onChange={e => setCutoff(e.target.value)} />
              </label>
            </div>
            <button onClick={handleLowpass} style={btnStyle}>Low-Pass</button>
            <button onClick={handleHighpass} style={btnStyle}>High-Pass</button>
            <button onClick={handleFft} style={btnStyle}>FFT</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Low Cutoff
                <input style={{ ...inputStyle, width: '80px' }} value={lowCutoff} onChange={e => setLowCutoff(e.target.value)} />
              </label>
            </div>
            <div>
              <label style={labelStyle}>High Cutoff
                <input style={{ ...inputStyle, width: '80px' }} value={highCutoff} onChange={e => setHighCutoff(e.target.value)} />
              </label>
            </div>
            <button onClick={handleBandpass} style={btnStyle}>Bandpass</button>
          </div>

          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', alignItems: 'end', flexWrap: 'wrap' }}>
            <div>
              <label style={labelStyle}>Window Size
                <input style={{ ...inputStyle, width: '80px' }} value={windowSize} onChange={e => setWindowSize(e.target.value)} />
              </label>
            </div>
            <button onClick={handleMovingAverage} style={btnStyle}>Moving Average</button>
            <button onClick={handleConvolve} style={btnStyle}>Convolve (self)</button>
          </div>
        </>
      )}

      {error && <div style={{ color: 'red', marginBottom: '0.5rem' }}>{error}</div>}

      {signal && !fftResult && <SignalPlot signal={signal} />}

      {fftResult && (
        <div style={{ marginBottom: '1rem', padding: '0.5rem 1rem', background: '#16213e', borderRadius: '4px' }}>
          <h3 style={{ margin: '0 0 0.5rem 0' }}>FFT Result</h3>
          <div style={{ fontSize: '0.85rem', maxHeight: '300px', overflowY: 'auto' }}>
            <table style={{ width: '100%', borderCollapse: 'collapse' }}>
              <thead>
                <tr style={{ borderBottom: '1px solid #333' }}>
                  <th style={thStyle}>Bin</th>
                  <th style={thStyle}>Real</th>
                  <th style={thStyle}>Imag</th>
                  <th style={thStyle}>Magnitude</th>
                </tr>
              </thead>
              <tbody>
                {fftResult.real.slice(0, 100).map((re, i) => {
                  const im = fftResult.imag[i] || 0;
                  const mag = Math.sqrt(re * re + im * im);
                  return (
                    <tr key={i} style={{ borderBottom: '1px solid #222' }}>
                      <td style={tdStyle}>{i}</td>
                      <td style={tdStyle}>{re.toFixed(4)}</td>
                      <td style={tdStyle}>{im.toFixed(4)}</td>
                      <td style={tdStyle}>{mag.toFixed(4)}</td>
                    </tr>
                  );
                })}
              </tbody>
            </table>
            {fftResult.real.length > 100 && (
              <p style={{ textAlign: 'center', color: '#888' }}>Showing first 100 of {fftResult.real.length} bins</p>
            )}
          </div>
        </div>
      )}
    </div>
  );
}

const thStyle: React.CSSProperties = { padding: '0.3rem 0.5rem', textAlign: 'right', fontWeight: 600 };
const tdStyle: React.CSSProperties = { padding: '0.2rem 0.5rem', textAlign: 'right' };
