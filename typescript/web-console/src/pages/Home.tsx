export function Home() {
  return (
    <div>
      <h1>PolyLink Console</h1>
      <p style={{ color: '#555', lineHeight: 1.6, maxWidth: '600px' }}>
        Multi-language polyglot compute platform. Use the navigation bar to explore
        matrix operations, signal processing, image manipulation, and AI inference.
      </p>
      <div style={{ display: 'flex', gap: '1rem', marginTop: '1.5rem', flexWrap: 'wrap' }}>
        {[
          { label: 'Matrix',  desc: 'Multiplication, addition, transpose, fill' },
          { label: 'Signal',  desc: 'Low-pass, high-pass filters, sine generation' },
          { label: 'Image',   desc: 'Resize, convolution, threshold binarization' },
          { label: 'AI',      desc: 'Image classification, signal anomaly detection' },
        ].map(({ label, desc }) => (
          <div key={label} style={{
            border: '1px solid #dee2e6',
            borderRadius: '8px',
            padding: '1rem',
            width: '200px',
          }}>
            <h3 style={{ margin: '0 0 0.5rem', color: '#e94560' }}>{label}</h3>
            <p style={{ margin: 0, fontSize: '0.9rem', color: '#666' }}>{desc}</p>
          </div>
        ))}
      </div>
    </div>
  );
}
