
import { useEffect, useState } from 'react'
import Mascot from '../components/Mascot.jsx'

import {
  getDeviceConfig,
  getDeviceStatus,
  startFocus,
  isDemoMode,
  sendFocusConfig,
  sendSimonConfig,
  startSimonGame,
} from '../services/deviceService.js'

export function Welcome({ onStart, lummi }) {
  return (
    <main className="welcome-screen">
      <div className="welcome-decor" aria-hidden="true">
        <span className="sparkle sparkle--one">✦</span>
        <span className="sparkle sparkle--two">✿</span>
        <span className="sparkle sparkle--three">♡</span>
        <span className="sparkle sparkle--four">✦</span>
      </div>

      <div className="welcome-mascot">
        <Mascot
          size="welcome"
          expression={lummi?.expression || 'happy'}
          animation="entering"
          booting
        />
      </div>

      <div className="welcome-copy">
        <p className="welcome-kicker">O seu companheiro chegou</p>
        <h1>
          Oooi! Que bom ter você aqui! <span aria-hidden="true">♡</span>
        </h1>
        <p>Eu sou o LUMMI e vou te acompanhar nessa jornada.</p>
      </div>

      <button
        className="primary-button welcome-button"
        type="button"
        onClick={onStart}
      >
        Vamos começar <span aria-hidden="true">→</span>
      </button>
    </main>
  )
}

function FeatureIcon({ type }) {
  const icons = {
    focus: (
      <path d="M12 7a5 5 0 1 0 5 5M12 2v3M12 19v3M2 12h3M19 12h3" />
    ),
    simon: (
      <>
        <circle cx="8" cy="8" r="3" />
        <circle cx="16" cy="8" r="3" />
        <circle cx="8" cy="16" r="3" />
        <circle cx="16" cy="16" r="3" />
      </>
    ),
    device: (
      <>
        <rect x="6" y="3" width="12" height="18" rx="4" />
        <path d="M10 17h4" />
      </>
    ),
    help: (
      <>
        <circle cx="12" cy="12" r="9" />
        <path d="M9.8 9a2.4 2.4 0 1 1 3.6 2.1c-.9.5-1.4 1.1-1.4 2.2M12 16.8h.01" />
      </>
    ),
  }

  return (
    <svg viewBox="0 0 24 24" aria-hidden="true" className="feature-icon">
      <g
        fill="none"
        stroke="currentColor"
        strokeWidth="1.8"
        strokeLinecap="round"
        strokeLinejoin="round"
      >
        {icons[type]}
      </g>
    </svg>
  )
}

function PageHeading({ eyebrow, title, lummi }) {
  return (
    <div className="page-heading">
      <div>
        <p className="eyebrow">{eyebrow}</p>
        <h1>{title}</h1>
      </div>
      <Mascot
        size="small"
        expression={lummi?.expression || 'happy'}
        animation={lummi?.animation || 'idle'}
      />
    </div>
  )
}

function Feedback({ message, type = 'pending' }) {
  if (!message) return null

  return (
    <div className={`feedback feedback--${type}`} role="status">
      {message}
    </div>
  )
}

function DemoBanner() {
  if (!isDemoMode) return null

  return (
    <div className="demo-banner">
      Modo demonstração: as ações desta tela não são enviadas ao ESP32.
    </div>
  )
}

export function Home({ navigate, lummi }) {
  const [status, setStatus] = useState(null)
  const [error, setError] = useState('')

  useEffect(() => {
    let active = true

    async function loadStatus() {
      try {
        const result = await getDeviceStatus()
        if (active) {
          setStatus(result)
          setError('')
        }
      } catch (err) {
        if (active) {
          setStatus(null)
          setError(err.message)
        }
      }
    }

    loadStatus()
    const interval = window.setInterval(loadStatus, 5000)

    return () => {
      active = false
      window.clearInterval(interval)
    }
  }, [])

  const connected = status?.connected === true

  const features = [
    {
      type: 'focus',
      title: 'Modo Foco',
      description: 'Organize seu tempo e mantenha a concentração.',
      color: 'pink',
      page: 'focus',
    },
    {
      type: 'simon',
      title: 'Simon Says',
      description: 'Treine sua memória e atenção.',
      color: 'lavender',
      page: 'simon',
    },
    {
      type: 'device',
      title: 'Meu LUMMI',
      description: 'Confira a conexão e o estado do dispositivo.',
      color: 'cream',
      page: 'device',
    },
    {
      type: 'help',
      title: 'Ajuda',
      description: 'Veja como utilizar seu companheiro.',
      color: 'yellow',
      page: 'help',
    },
  ]

  return (
    <main className="page">
      <section className="home-hero">
        <div className="home-hero-copy">
          <p className="eyebrow">SEU COMPANHEIRO DE ROTINA</p>
          <h1>Oi! Vamos fazer acontecer?</h1>

          <div className="connection-pill">
            <span
              className={`status-dot ${
                connected ? 'status-dot--connected' : ''
              }`}
            />
            {connected ? 'LUMMI conectado' : 'LUMMI desconectado'}
          </div>
        </div>

        <Mascot
          size="large"
          expression={lummi?.expression || 'happy'}
          animation={lummi?.animation || 'idle'}
        />
      </section>

      {error && <Feedback message={error} type="error" />}

      <section className="feature-grid">
        {features.map((feature) => (
          <button
            key={feature.page}
            type="button"
            className={`feature-card feature-card--${feature.color}`}
            onClick={() => navigate(feature.page)}
          >
            <span className="feature-card-icon">
              <FeatureIcon type={feature.type} />
            </span>

            <span className="feature-card-copy">
              <strong>{feature.title}</strong>
              <small>{feature.description}</small>
            </span>

            <span className="feature-arrow" aria-hidden="true">→</span>
          </button>
        ))}
      </section>
    </main>
  )
}

export function Focus({ lummi }) {
  const [focusMinutes, setFocusMinutes] = useState(25)
  const [breakMinutes, setBreakMinutes] = useState(5)
  const [loading, setLoading] = useState(true)
  const [saving, setSaving] = useState(false)
  const [starting, setStarting] = useState(false)
  const [feedback, setFeedback] = useState(null)

  useEffect(() => {
    let active = true

    async function loadConfig() {
      try {
        const config = await getDeviceConfig()

        if (active) {
          setFocusMinutes(config.focusMinutes ?? 25)
          setBreakMinutes(config.breakMinutes ?? 5)
        }
      } catch (err) {
        if (active) {
          setFeedback({ message: err.message, type: 'error' })
        }
      } finally {
        if (active) setLoading(false)
      }
    }

    loadConfig()

    return () => {
      active = false
    }
  }, [])

  async function saveConfig() {
    setSaving(true)
    setFeedback(null)

    try {
      const result = await sendFocusConfig(
        Number(focusMinutes),
        Number(breakMinutes)
      )

      if (result.demo) {
        setFeedback({
          message: result.message,
          type: 'demo',
        })
      } else {
        setFeedback({
          message: 'Configurações recebidas pelo ESP32.',
          type: 'success',
        })
      }
    } catch (err) {
      setFeedback({ message: err.message, type: 'error' })
    } finally {
      setSaving(false)
    }
  }

  async function handleStart() {
    setStarting(true)
    setFeedback(null)

    try {
      // Primeiro envia os tempos escolhidos pelo usuário.
      const configResult = await sendFocusConfig(
        Number(focusMinutes),
        Number(breakMinutes)
      )

      if (configResult.demo) {
        setFeedback({
          message: 'Modo demonstração: nenhum comando foi enviado ao ESP32.',
          type: 'demo',
        })
        return
      }

      // Só informa que iniciou se o ESP32 confirmar o início.
      const result = await startFocus()

      setFeedback({
        message: result.message,
        type: result.started ? 'success' : 'error',
      })
    } catch (err) {
      setFeedback({ message: err.message, type: 'error' })
    } finally {
      setStarting(false)
    }
  }

  return (
    <main className="page form-page">
      <PageHeading
        eyebrow="ORGANIZE SUA ROTINA"
        title="Modo Foco"
        lummi={lummi}
      />

      <DemoBanner />

      <section className="time-controls">
        <div className="time-control">
          <div className="time-control-heading">
            <div>
              <strong>Tempo de foco</strong>
              <small>Quanto tempo você quer se concentrar?</small>
            </div>
            <div className="time-value">
              <b>{focusMinutes}</b>
              <span>minutos</span>
            </div>
          </div>

          <input
            type="range"
            min="5"
            max="120"
            step="5"
            value={focusMinutes}
            onChange={(event) => setFocusMinutes(Number(event.target.value))}
            disabled={loading || saving || starting}
          />

          <div className="range-limits">
            <span>5 min</span>
            <span>120 min</span>
          </div>
        </div>

        <div className="time-control">
          <div className="time-control-heading">
            <div>
              <strong>Tempo de descanso</strong>
              <small>Defina sua pausa depois do foco.</small>
            </div>
            <div className="time-value">
              <b>{breakMinutes}</b>
              <span>minutos</span>
            </div>
          </div>

          <input
            type="range"
            min="1"
            max="30"
            step="1"
            value={breakMinutes}
            onChange={(event) => setBreakMinutes(Number(event.target.value))}
            disabled={loading || saving || starting}
          />

          <div className="range-limits">
            <span>1 min</span>
            <span>30 min</span>
          </div>
        </div>
      </section>

      <Feedback
        message={feedback?.message}
        type={feedback?.type}
      />

      <button
        className="primary-button wide-button"
        type="button"
        onClick={saveConfig}
        disabled={loading || saving || starting}
        style={{ marginTop: 16 }}
      >
        {saving ? 'Enviando configurações...' : 'Salvar configurações'}
      </button>

      <button
        className="primary-button wide-button"
        type="button"
        onClick={handleStart}
        disabled={loading || saving || starting}
        style={{ marginTop: 10 }}
      >
        {starting ? 'Enviando comando...' : 'Iniciar foco no LUMMI'}
      </button>
    </main>
  )
}

export function SimonSays({ lummi }) {
  const [difficulty, setDifficulty] = useState('normal')
  const [loading, setLoading] = useState(false)
  const [feedback, setFeedback] = useState(null)

  const difficulties = [
    {
      id: 'easy',
      title: 'Fácil',
      description: 'Comece com sequências menores.',
      detail: 'Ideal para começar',
    },
    {
      id: 'normal',
      title: 'Normal',
      description: 'Um desafio equilibrado para sua memória.',
      detail: 'Desafio intermediário',
    },
    {
      id: 'hard',
      title: 'Difícil',
      description: 'Mais elementos e maior velocidade.',
      detail: 'Para desafiar sua atenção',
    },
  ]

  async function handleStart() {
    setLoading(true)
    setFeedback(null)

    try {
      const config = await sendSimonConfig(difficulty)

      if (config.demo) {
        setFeedback({
          message: config.message,
          type: 'demo',
        })
        return
      }

      const result = await startSimonGame()

      if (result.started === true) {
        setFeedback({
          message: 'Simon Says iniciado no ESP32. Observe os LEDs!',
          type: 'success',
        })
      } else {
        setFeedback({
          message: 'O ESP32 não confirmou o início da partida.',
          type: 'error',
        })
      }
    } catch (err) {
      setFeedback({ message: err.message, type: 'error' })
    } finally {
      setLoading(false)
    }
  }

  return (
    <main className="page form-page">
      <PageHeading
        eyebrow="TREINE SUA MEMÓRIA"
        title="Simon Says"
        lummi={lummi}
      />

      <DemoBanner />

      <p>
        Observe a sequência de luzes do LUMMI e repita usando os botões
        físicos do dispositivo.
      </p>

      <section className="difficulty-grid">
        {difficulties.map((item) => (
          <button
            key={item.id}
            type="button"
            className={`difficulty-card difficulty-card--${item.id} ${
              difficulty === item.id ? 'is-selected' : ''
            }`}
            onClick={() => setDifficulty(item.id)}
            disabled={loading}
          >
            <span className="difficulty-check">
              {difficulty === item.id ? '✓' : ''}
            </span>
            <strong>{item.title}</strong>
            <span>{item.description}</span>
            <small>{item.detail}</small>
          </button>
        ))}
      </section>

      <Feedback
        message={feedback?.message}
        type={feedback?.type}
      />

      <button
        className="primary-button wide-button"
        type="button"
        onClick={handleStart}
        disabled={loading}
      >
        {loading ? 'Iniciando...' : 'Começar Simon Says'}
      </button>
    </main>
  )
}

export function Device({ lummi }) {
  const [status, setStatus] = useState(null)
  const [loading, setLoading] = useState(false)
  const [error, setError] = useState('')

  async function refreshStatus() {
    setLoading(true)
    setError('')

    try {
      const result = await getDeviceStatus()
      setStatus(result)
    } catch (err) {
      setStatus(null)
      setError(err.message)
    } finally {
      setLoading(false)
    }
  }

  useEffect(() => {
    refreshStatus()
  }, [])

  const connected = status?.connected === true

  return (
    <main className="page form-page">
      <PageHeading
        eyebrow="SEU DISPOSITIVO"
        title="Meu LUMMI"
        lummi={lummi}
      />

      <DemoBanner />

      <section className="device-card">
        <div className="device-status">
          <span
            className={`status-dot ${
              connected ? 'status-dot--connected' : ''
            }`}
          />
          <div>
            <strong>
              {connected ? 'Dispositivo conectado' : 'Dispositivo desconectado'}
            </strong>
            <small>
              {connected
                ? 'Comunicação com o ESP32 confirmada.'
                : 'Não foi possível confirmar a comunicação.'}
            </small>
          </div>
        </div>

        <div className="device-row">
          <span>Dispositivo</span>
          <strong>LUMMI ESP32</strong>
        </div>

        <div className="device-row">
          <span>Rede</span>
          <strong>{status?.network || 'Não identificada'}</strong>
        </div>

        <div className="device-row">
          <span>Endereço IP</span>
          <strong>{status?.address || 'Indisponível'}</strong>
        </div>

        <div className="device-row">
          <span>Estado do temporizador</span>
          <strong>{status?.timerState || 'Desconhecido'}</strong>
        </div>
      </section>

      <Feedback message={error} type="error" />

      <button
        className="primary-button wide-button"
        type="button"
        onClick={refreshStatus}
        disabled={loading}
        style={{ marginTop: 16 }}
      >
        {loading ? 'Verificando...' : 'Verificar conexão'}
      </button>
    </main>
  )
}

export function Help({ lummi }) {
  const items = [
    {
      number: '01',
      title: 'Conecte seu LUMMI',
      description:
        'Conecte o celular ou computador à rede adequada para acessar o dispositivo.',
    },
    {
      number: '02',
      title: 'Configure o foco',
      description:
        'Escolha o tempo de concentração e o tempo de descanso. Salve as configurações antes de iniciar.',
    },
    {
      number: '03',
      title: 'Inicie sua sessão',
      description:
        'Use o painel para enviar o comando de início. O foco só será confirmado quando o ESP32 responder.',
    },
    {
      number: '04',
      title: 'Treine com Simon Says',
      description:
        'Escolha a dificuldade, observe as luzes e repita a sequência usando os botões físicos.',
    },
  ]

  return (
    <main className="page form-page">
      <PageHeading
        eyebrow="ESTAMOS AQUI PARA AJUDAR"
        title="Como usar?"
        lummi={lummi}
      />

      <section className="help-list">
        {items.map((item) => (
          <article className="help-item" key={item.number}>
            <span>{item.number}</span>
            <div>
              <h2>{item.title}</h2>
              <p>{item.description}</p>
            </div>
          </article>
        ))}
      </section>
    </main>
  )
}
