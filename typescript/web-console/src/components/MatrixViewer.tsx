import type { MatrixData } from '../api/types';

interface MatrixViewerProps {
  matrix: MatrixData;
}

export function MatrixViewer({ matrix }: MatrixViewerProps) {
  const { rows, cols, data } = matrix;

  const grid: number[][] = [];
  for (let r = 0; r < rows; r++) {
    grid.push(data.slice(r * cols, (r + 1) * cols));
  }

  return (
    <div style={{ overflowX: 'auto' }}>
      <table style={{ borderCollapse: 'collapse', margin: '0.5rem 0' }}>
        <tbody>
          {grid.map((row, ri) => (
            <tr key={ri}>
              {row.map((val, ci) => (
                <td key={ci} style={{
                  border: '1px solid #ccc',
                  padding: '0.4rem 0.6rem',
                  textAlign: 'right',
                  fontFamily: 'monospace',
                  fontSize: '0.85rem',
                  background: ri === 0 ? '#f8f9fa' : undefined,
                }}>
                  {val.toFixed(4)}
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
      <div style={{ fontSize: '0.8rem', color: '#666' }}>
        {rows} &times; {cols}
      </div>
    </div>
  );
}
