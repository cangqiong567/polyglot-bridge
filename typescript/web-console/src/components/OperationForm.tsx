import type { FormEvent, ReactNode } from 'react';

interface OperationFormProps {
  onSubmit: (e: FormEvent) => void;
  children: ReactNode;
  title?: string;
}

const formStyle: React.CSSProperties = {
  background: '#f8f9fa',
  border: '1px solid #dee2e6',
  borderRadius: '6px',
  padding: '1rem',
  marginBottom: '1rem',
  maxWidth: '480px',
};

const labelStyle: React.CSSProperties = {
  display: 'block',
  marginBottom: '0.3rem',
  fontWeight: 500,
  fontSize: '0.9rem',
};

const inputStyle: React.CSSProperties = {
  width: '100%',
  padding: '0.4rem 0.5rem',
  border: '1px solid #ccc',
  borderRadius: '4px',
  boxSizing: 'border-box',
  marginBottom: '0.6rem',
  fontFamily: 'monospace',
};

const btnStyle: React.CSSProperties = {
  background: '#e94560',
  color: '#fff',
  border: 'none',
  padding: '0.5rem 1.5rem',
  borderRadius: '4px',
  cursor: 'pointer',
  fontWeight: 600,
};

export { formStyle, labelStyle, inputStyle, btnStyle };
export type { OperationFormProps };

export function OperationForm({ onSubmit, children, title }: OperationFormProps) {
  return (
    <form onSubmit={onSubmit} style={formStyle}>
      {title && <h3 style={{ margin: '0 0 0.75rem' }}>{title}</h3>}
      {children}
      <button type="submit" style={btnStyle}>Execute</button>
    </form>
  );
}
