import { useState, type FormEvent } from 'react';
import { api } from '../api/client';
import type { MatrixData, ScalarResult } from '../api/types';
import { MatrixViewer } from '../components/MatrixViewer';
import { OperationForm, formStyle, inputStyle, labelStyle } from '../components/OperationForm';

export function MatrixPage() {
  const [result, setResult] = useState<MatrixData | null>(null);
  const [scalarResult, setScalarResult] = useState<number | null>(null);
  const [error, setError] = useState<string | null>(null);

  const [rows, setRows] = useState('3');
  const [cols, setCols] = useState('3');
  const [fill, setFill] = useState('');

  const handleCreate = async (e: FormEvent) => {
    e.preventDefault();
    setError(null);
    setScalarResult(null);
    try {
      const r = await api.matrix.create(
        Number(rows), Number(cols),
        fill ? Number(fill) : undefined,
      );
      setResult(r);
    } catch (err: any) { setError(err.message); }
  };

  const handleMultiply = async (e: FormEvent) => {
    e.preventDefault();
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    setScalarResult(null);
    try {
      const r = await api.matrix.multiply(result, result);
      setResult(r);
    } catch (err: any) { setError(err.message); }
  };

  const handleTranspose = async (e: FormEvent) => {
    e.preventDefault();
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    setScalarResult(null);
    try {
      const r = await api.matrix.transpose(result);
      setResult(r);
    } catch (err: any) { setError(err.message); }
  };

  const handleTrace = async () => {
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    try {
      const r = await api.matrix.trace(result);
      setScalarResult(r.value);
    } catch (err: any) { setError(err.message); }
  };

  const handleDeterminant = async () => {
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    try {
      const r = await api.matrix.determinant(result);
      setScalarResult(r.value);
    } catch (err: any) { setError(err.message); }
  };

  const handleInverse = async () => {
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    setScalarResult(null);
    try {
      const r = await api.matrix.inverse(result);
      setResult(r);
    } catch (err: any) { setError(err.message); }
  };

  const handleHadamard = async () => {
    if (!result) { setError('Create a matrix first'); return; }
    setError(null);
    setScalarResult(null);
    try {
      const r = await api.matrix.hadamard(result, result);
      setResult(r);
    } catch (err: any) { setError(err.message); }
  };

  return (
    <div>
      <h2>Matrix Operations</h2>

      <OperationForm onSubmit={handleCreate} title="Create Matrix">
        <label style={labelStyle}>Rows
          <input style={inputStyle} value={rows} onChange={e => setRows(e.target.value)} />
        </label>
        <label style={labelStyle}>Cols
          <input style={inputStyle} value={cols} onChange={e => setCols(e.target.value)} />
        </label>
        <label style={labelStyle}>Fill value (optional)
          <input style={inputStyle} value={fill} onChange={e => setFill(e.target.value)} />
        </label>
      </OperationForm>

      {result && (
        <>
          <div style={{ display: 'flex', gap: '0.5rem', marginBottom: '1rem', flexWrap: 'wrap' }}>
            <button onClick={handleMultiply} style={btnStyle}>Multiply (self)</button>
            <button onClick={handleTranspose} style={btnStyle}>Transpose</button>
            <button onClick={handleTrace} style={btnStyle}>Trace</button>
            <button onClick={handleDeterminant} style={btnStyle}>Determinant</button>
            <button onClick={handleInverse} style={btnStyle}>Inverse</button>
            <button onClick={handleHadamard} style={btnStyle}>Hadamard (self)</button>
          </div>

          {scalarResult !== null && (
            <div style={{ marginBottom: '1rem', padding: '0.5rem 1rem', background: '#16213e', borderRadius: '4px', fontSize: '1.1rem' }}>
              Result: <strong>{scalarResult.toFixed(6)}</strong>
            </div>
          )}
        </>
      )}

      {error && <div style={{ color: 'red', marginBottom: '0.5rem' }}>{error}</div>}
      {result && <MatrixViewer matrix={result} />}
    </div>
  );
}

const btnStyle: React.CSSProperties = {
  background: '#1a1a2e',
  color: '#fff',
  border: 'none',
  padding: '0.4rem 1rem',
  borderRadius: '4px',
  cursor: 'pointer',
};
