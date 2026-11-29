import { useCallback, useRef, useState } from 'react'

export function useLummiController(initialPosition = 'welcome') {
  const [expression, setExpressionState] = useState('happy')
  const [animation, setAnimationState] = useState('idle')
  const [position, setPositionState] = useState(initialPosition)
  const animationTimer = useRef(null)

  const clearAnimationTimer = useCallback(() => {
    if (animationTimer.current) window.clearTimeout(animationTimer.current)
  }, [])

  const setExpression = useCallback((nextExpression) => {
    setExpressionState(nextExpression)
  }, [])

  const setAnimation = useCallback((nextAnimation, duration = 0) => {
    clearAnimationTimer()
    setAnimationState(nextAnimation)
    if (duration > 0) {
      animationTimer.current = window.setTimeout(() => setAnimationState('idle'), duration)
    }
  }, [clearAnimationTimer])

  const wakeUp = useCallback(() => {
    setExpressionState('happy')
    setAnimationState('entering')
  }, [])

  const wave = useCallback(() => setAnimation('wave', 1700), [setAnimation])
  const celebrate = useCallback(() => setAnimation('celebrate', 1900), [setAnimation])
  const jump = useCallback(() => setAnimation('jump', 800), [setAnimation])
  const moveTo = useCallback((nextPosition) => setPositionState(nextPosition), [])

  return {
    expression,
    animation,
    position,
    setExpression,
    setAnimation,
    wakeUp,
    wave,
    celebrate,
    jump,
    moveTo,
  }
}
