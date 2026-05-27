import { useState } from 'react';
import { Layout } from './components/Layout';
import { Home } from './pages/Home';
import { MatrixPage } from './pages/MatrixPage';
import { SignalPage } from './pages/SignalPage';
import { ImagePage } from './pages/ImagePage';
import { AiPage } from './pages/AiPage';

type Page = 'home' | 'matrix' | 'signal' | 'image' | 'ai';

export function App() {
  const [page, setPage] = useState<Page>('home');

  const renderPage = () => {
    switch (page) {
      case 'home':   return <Home />;
      case 'matrix': return <MatrixPage />;
      case 'signal': return <SignalPage />;
      case 'image':  return <ImagePage />;
      case 'ai':     return <AiPage />;
    }
  };

  return (
    <Layout current={page} onNavigate={setPage}>
      {renderPage()}
    </Layout>
  );
}
