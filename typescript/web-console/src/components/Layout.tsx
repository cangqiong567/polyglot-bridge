import type { ReactNode } from 'react';

type Page = 'home' | 'matrix' | 'signal' | 'image' | 'ai';

interface LayoutProps {
  current: Page;
  onNavigate: (page: Page) => void;
  children: ReactNode;
}

const navItems: { page: Page; label: string }[] = [
  { page: 'home',   label: 'Home' },
  { page: 'matrix', label: 'Matrix' },
  { page: 'signal', label: 'Signal' },
  { page: 'image',  label: 'Image' },
  { page: 'ai',     label: 'AI' },
];

export function Layout({ current, onNavigate, children }: LayoutProps) {
  return (
    <div style={{ minHeight: '100vh', fontFamily: 'system-ui, sans-serif' }}>
      <nav style={{
        background: '#1a1a2e',
        padding: '0.75rem 1.5rem',
        display: 'flex',
        gap: '1.25rem',
        alignItems: 'center',
      }}>
        <strong style={{ color: '#e94560', fontSize: '1.2rem' }}>PolyLink</strong>
        {navItems.map(({ page, label }) => (
          <button
            key={page}
            onClick={() => onNavigate(page)}
            style={{
              background: current === page ? '#e94560' : 'transparent',
              color: '#fff',
              border: '1px solid #e94560',
              padding: '0.4rem 1rem',
              borderRadius: '4px',
              cursor: 'pointer',
              fontWeight: current === page ? 'bold' : 'normal',
            }}
          >
            {label}
          </button>
        ))}
      </nav>
      <main style={{ padding: '1.5rem' }}>
        {children}
      </main>
    </div>
  );
}
