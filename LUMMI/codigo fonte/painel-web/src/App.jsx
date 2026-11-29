import { useState } from 'react'
import Mascot from './components/Mascot.jsx'
import { Welcome, Home, Focus, SimonSays, Device, Help } from './pages/Pages.jsx'
import { useLummiController } from './components/lummiController.js'
import './App.css'

function App() {
  const [hasSeenWelcome, setHasSeenWelcome] = useState(() => sessionStorage.getItem('lummi-welcome') === 'seen')
  const [page, setPage] = useState('home')
  const lummi = useLummiController(hasSeenWelcome ? 'home' : 'welcome')

  function start() {
    sessionStorage.setItem('lummi-welcome', 'seen')
    setHasSeenWelcome(true)
    lummi.moveTo('home')
    lummi.setExpression('happy')
  }

  function navigate(nextPage) {
    setPage(nextPage)
    lummi.moveTo(nextPage)
    const expressions = {
      home: 'happy',
      focus: 'focused',
      simon: 'excited',
      device: 'curious',
      help: 'happy',
    }
    lummi.setExpression(expressions[nextPage] || 'happy')
  }

  if (!hasSeenWelcome) return <Welcome onStart={start} lummi={lummi} />

  return (
    <div className="app-shell">
      <header className="topbar">
        <button className="brand" type="button" onClick={() => navigate('home')} aria-label="Ir para o início">
          <Mascot size="mini" expression={lummi.expression} animation={lummi.animation} />
          <span>LUMMI</span>
        </button>
        {page !== 'home' && (
          <button className="back-button" type="button" onClick={() => navigate('home')}>
            <span aria-hidden="true">←</span> Voltar
          </button>
        )}
      </header>
      {page === 'home' && <Home navigate={navigate} lummi={lummi} />}
      {page === 'focus' && <Focus lummi={lummi} />}
      {page === 'simon' && <SimonSays lummi={lummi} />}
      {page === 'device' && <Device lummi={lummi} />}
      {page === 'help' && <Help lummi={lummi} />}
      <nav className="bottom-nav" aria-label="Navegação principal">
        <button type="button" className={page === 'home' ? 'is-active' : ''} onClick={() => navigate('home')}>
          <span aria-hidden="true">⌂</span><small>Início</small>
        </button>
        <button type="button" className={page === 'focus' ? 'is-active' : ''} onClick={() => navigate('focus')}>
          <span aria-hidden="true">◷</span><small>Foco</small>
        </button>
        <button type="button" className={page === 'simon' ? 'is-active' : ''} onClick={() => navigate('simon')}>
          <span aria-hidden="true">✦</span><small>Simon</small>
        </button>
        <button type="button" className={page === 'device' ? 'is-active' : ''} onClick={() => navigate('device')}>
          <span aria-hidden="true">♡</span><small>LUMMI</small>
        </button>
      </nav>
    </div>
  )
}

export default App
