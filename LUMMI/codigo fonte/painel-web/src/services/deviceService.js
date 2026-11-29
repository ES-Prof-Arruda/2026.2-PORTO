// O Vite disponibiliza o proxy /api durante o desenvolvimento,
// inclusive quando o painel é acessado pelo celular.
const API_BASE = import.meta.env.DEV ? '' : null

export const isDemoMode = API_BASE === null

// Comunicação com a API do ESP32
async function request(path, options = {}) {
  const controller = new AbortController()
  const timeout = window.setTimeout(() => controller.abort(), 4000)

  try {
    const response = await fetch(`${API_BASE || ''}${path}`, {
      ...options,
      signal: controller.signal,
      headers: {
        'Content-Type': 'application/json',
        ...(options.headers || {}),
      },
    })

    if (!response.ok) {
      throw new Error(`Erro HTTP ${response.status}`)
    }

    return await response.json()
  } catch (error) {
    if (error.name === 'AbortError') {
      throw new Error('Tempo limite ao comunicar com o LUMMI.')
    }

    if (error.message.startsWith('Erro HTTP')) {
      throw error
    }

    throw new Error('Não foi possível comunicar com o dispositivo.')
  } finally {
    window.clearTimeout(timeout)
  }
}

// Consulta o status real do LUMMI
export async function getDeviceStatus() {
  if (isDemoMode) {
    return {
      demo: true,
      name: 'LUMMI',
      network: 'LUMMI-WiFi',
      address: '192.168.4.1',
      timerState: 'Disponível',
      connected: false,
      state: 'idle',
      remainingSeconds: null,
    }
  }

  const status = await request('/api/status')

  if (
    !status ||
    typeof status !== 'object' ||
    typeof status.state !== 'string' ||
    !status.wifi
  ) {
    throw new Error('Resposta de status inválida.')
  }

  const states = {
    idle: 'Parado',
    focus: 'Em foco',
    break: 'Em descanso',
    paused: 'Pausado',
  }

  const wifiConnected = status.wifi.staConnected === true

  return {
    ...status,
    demo: false,
    name: 'LUMMI',
    network: wifiConnected
      ? status.wifi.staSsid
      : status.wifi.ssid,
    address: wifiConnected
      ? status.wifi.staIp
      : status.wifi.ip,
    timerState: states[status.state] || status.state,
    connected: true,
  }
}

// Consulta as configurações atuais do dispositivo
export async function getDeviceConfig() {
  if (isDemoMode) {
    return {
      demo: true,
      focusMinutes: 25,
      breakMinutes: 5,
    }
  }

  const config = await request('/api/config')

  if (!config || typeof config !== 'object') {
    throw new Error('Resposta de configuração inválida.')
  }

  if (config.focusMinutes !== undefined) {
    validateFocusConfig(
      config.focusMinutes,
      config.breakMinutes ?? 5
    )
  }

  return config
}

// Valida os tempos de foco e descanso
export function validateFocusConfig(focusMinutes, breakMinutes) {
  if (
    !Number.isInteger(focusMinutes) ||
    focusMinutes < 5 ||
    focusMinutes > 120
  ) {
    throw new Error('O foco deve ter entre 5 e 120 minutos.')
  }

  if (
    !Number.isInteger(breakMinutes) ||
    breakMinutes < 1 ||
    breakMinutes > 30
  ) {
    throw new Error('O descanso deve ter entre 1 e 30 minutos.')
  }
}

// Envia as configurações de foco e descanso ao ESP32
export async function sendFocusConfig(focusMinutes, breakMinutes) {
  validateFocusConfig(focusMinutes, breakMinutes)

  if (isDemoMode) {
    return {
      accepted: false,
      demo: true,
      message: 'Modo demonstração: nenhum dado foi enviado ao ESP32.',
    }
  }

  const result = await request('/api/config', {
    method: 'POST',
    body: JSON.stringify({
      focusMinutes,
      breakMinutes,
    }),
  })

  if (
    result.focusMinutes !== focusMinutes ||
    result.breakMinutes !== breakMinutes
  ) {
    throw new Error(
      'O LUMMI respondeu, mas os tempos recebidos não conferem.'
    )
  }

  return result
}

// Adiciona exatamente 1 minuto à sessão de foco atual
export async function addFocusTime() {
  if (isDemoMode) {
    return {
      accepted: false,
      demo: true,
      message: 'Modo demonstração: nenhum tempo foi adicionado.',
    }
  }

  const result = await request('/api/timer/add-time', {
    method: 'POST',
  })

  if (
    result.accepted !== true ||
    result.addedMinutes !== 1 ||
    result.state !== 'focus' ||
    typeof result.remainingSeconds !== 'number'
  ) {
    throw new Error(
      'O LUMMI não confirmou a adição de 1 minuto.'
    )
  }

  return result
}

// Cancela a sessão atual e retorna o temporizador para Idle
export async function cancelTimer() {
  if (isDemoMode) {
    return {
      accepted: false,
      demo: true,
      message: 'Modo demonstração: nenhum temporizador foi cancelado.',
    }
  }

  const result = await request('/api/timer/cancel', {
    method: 'POST',
  })

  if (
    result.accepted !== true ||
    result.cancelled !== true ||
    result.state !== 'idle'
  ) {
    throw new Error(
      'O LUMMI não confirmou o cancelamento do temporizador.'
    )
  }

  return result
}

// Envia a dificuldade do Simon Says
export async function sendSimonConfig(difficulty) {
  if (!['easy', 'normal', 'hard'].includes(difficulty)) {
    throw new Error('Selecione uma dificuldade válida.')
  }

  if (isDemoMode) {
    return {
      demo: true,
      accepted: false,
      message: 'Modo demonstração: nenhuma configuração foi enviada ao ESP32.',
    }
  }

  return request('/api/simon/config', {
    method: 'POST',
    body: JSON.stringify({ difficulty }),
  })
}

// Solicita o início do Simon Says
export async function startSimonGame() {
  if (isDemoMode) {
    return {
      demo: true,
      started: false,
    }
  }

  return request('/api/simon/start', {
    method: 'POST',
  })
}

const FOCUS_START_MESSAGES = {
  already_running: 'O foco já está em andamento no LUMMI.',
  break_active: 'O descanso está em andamento. Aguarde o fim dele para iniciar um novo foco.',
  paused: 'A sessão está pausada. Retome-a pelo botão físico do LUMMI.',
  simon_active: 'O Simon Says está ativo no LUMMI. Finalize o jogo antes de iniciar o foco.',
}

// Solicita o início remoto do foco
export async function startFocus() {
  if (isDemoMode) {
    return {
      started: false,
      demo: true,
      message: 'Modo demonstração: o LUMMI não foi acionado.',
    }
  }

  const controller = new AbortController()

  const timeout = window.setTimeout(
    () => controller.abort(),
    4000
  )

  try {
    const response = await fetch(
      `${API_BASE || ''}/api/timer/start`,
      {
        method: 'POST',
        signal: controller.signal,
      }
    )

    let body = null

    try {
      body = await response.json()
    } catch {
      body = null
    }

    if (
      response.status === 200 &&
      body?.started === true &&
      body?.state === 'focus'
    ) {
      return {
        started: true,
        state: body.state,
        message: 'Foco iniciado no LUMMI.',
      }
    }

    if (
      response.status === 409 &&
      body?.accepted === false
    ) {
      return {
        started: false,
        state: body.state,
        message:
          FOCUS_START_MESSAGES[body.error] ||
          'O LUMMI não iniciou o foco.',
      }
    }

    throw new Error(
      'Resposta inesperada do LUMMI ao iniciar o foco.'
    )
  } catch (error) {
    if (error.name === 'AbortError') {
      throw new Error(
        'Tempo limite ao comunicar com o LUMMI.'
      )
    }

    if (error.message.startsWith('Resposta inesperada')) {
      throw error
    }

    throw new Error(
      'Não foi possível comunicar com o dispositivo.'
    )
  } finally {
    window.clearTimeout(timeout)
  }
}