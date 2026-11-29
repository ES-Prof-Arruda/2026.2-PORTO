import { useId } from 'react'
import './Mascot.css'

const expressions = {
  happy: (
    <>
      <rect className="mascot-eye" x="72" y="91" width="27" height="32" rx="10" />
      <rect className="mascot-eye" x="141" y="91" width="27" height="32" rx="10" />
      <rect className="mascot-eye-glint" x="77" y="95" width="8" height="8" rx="3" />
      <rect className="mascot-eye-glint" x="146" y="95" width="8" height="8" rx="3" />
      <path className="mascot-mouth" d="M108 128h7v5h10v-5h7v8h-7v5h-10v-5h-7Z" />
    </>
  ),
  excited: (
    <>
      <path className="mascot-eye" d="M72 105h7v-8h8v8h7v8h-7v8h-8v-8h-7Zm69 0h7v-8h8v8h7v8h-7v8h-8v-8h-7Z" />
      <path className="mascot-mouth" d="M105 126h30v19h-7v5h-16v-5h-7Zm7 7v9h16v-9Z" />
      <path className="mascot-eye-glint" d="m66 81 3 6 6 1-5 4 1 6-5-3-5 3 1-6-5-4 6-1Zm108 0 3 6 6 1-5 4 1 6-5-3-5 3 1-6-5-4 6-1Z" />
    </>
  ),
  sleepy: (
    <>
      <path className="mascot-eye" d="M72 107h27v7H72Zm69 0h27v7h-27Z" />
      <path className="mascot-mouth" d="M111 132h18v6h-18Z" />
      <path className="mascot-sleep-z" d="M170 68h14v4h-8v4h7v4h-13v-4h8v-4h-8Z" />
    </>
  ),
  focused: (
    <>
      <rect className="mascot-eye" x="74" y="96" width="23" height="23" rx="7" />
      <rect className="mascot-eye" x="143" y="96" width="23" height="23" rx="7" />
      <rect className="mascot-eye-glint" x="78" y="99" width="6" height="6" rx="2" />
      <rect className="mascot-eye-glint" x="147" y="99" width="6" height="6" rx="2" />
      <path className="mascot-mouth" d="M110 132h20v6h-20Z" />
    </>
  ),
  curious: (
    <>
      <rect className="mascot-eye" x="75" y="95" width="22" height="30" rx="9" />
      <rect className="mascot-eye" x="143" y="88" width="22" height="37" rx="9" />
      <rect className="mascot-eye-glint" x="79" y="99" width="7" height="7" rx="2" />
      <rect className="mascot-eye-glint" x="147" y="92" width="7" height="7" rx="2" />
      <ellipse className="mascot-mouth" cx="120" cy="135" rx="6" ry="8" />
    </>
  ),
  surprised: (
    <>
      <rect className="mascot-eye" x="72" y="86" width="27" height="39" rx="11" />
      <rect className="mascot-eye" x="141" y="86" width="27" height="39" rx="11" />
      <rect className="mascot-eye-glint" x="77" y="91" width="8" height="8" rx="3" />
      <rect className="mascot-eye-glint" x="146" y="91" width="8" height="8" rx="3" />
      <ellipse className="mascot-mouth" cx="120" cy="136" rx="8" ry="10" />
    </>
  ),
}

export default function Mascot({
  size = 'large',
  expression = 'happy',
  animation = 'idle',
  sleeping = false,
  booting = false,
  className = '',
}) {
  const generatedId = useId()
  const id = generatedId.replace(/:/g, '')
  const activeExpression = sleeping ? 'sleepy' : expressions[expression] ? expression : 'happy'
  const activeAnimation = booting ? 'entering' : animation
  const classNames = [
    'mascot',
    `mascot--${size}`,
    `mascot--${activeAnimation}`,
    `mascot-state--${activeExpression}`,
    className,
  ].filter(Boolean).join(' ')

  return (
    <svg
      className={classNames}
      viewBox="0 0 240 240"
      role="img"
      aria-label={`Mascote LUMMI: ${activeExpression}`}
      data-expression={activeExpression}
      data-position={size}
    >
      <defs>
        <linearGradient id={`${id}-shell`} x1="0" y1="0" x2="1" y2="1">
          <stop offset="0%" stopColor="#fff0f5" />
          <stop offset="38%" stopColor="#ffd5e2" />
          <stop offset="100%" stopColor="#df88a7" />
        </linearGradient>
        <linearGradient id={`${id}-head`} x1=".12" y1="0" x2=".92" y2="1">
          <stop offset="0%" stopColor="#fff5f7" />
          <stop offset="35%" stopColor="#ffdce6" />
          <stop offset="100%" stopColor="#e9a1b8" />
        </linearGradient>
        <linearGradient id={`${id}-visor`} x1="0" y1="0" x2="0" y2="1">
          <stop offset="0%" stopColor="#51404e" />
          <stop offset="100%" stopColor="#29232f" />
        </linearGradient>
        <linearGradient id={`${id}-star`} x1="0" y1="0" x2="1" y2="1">
          <stop offset="0%" stopColor="#fff8ca" />
          <stop offset="100%" stopColor="#f5c96f" />
        </linearGradient>
        <radialGradient id={`${id}-shine`} cx=".3" cy=".2" r=".8">
          <stop offset="0%" stopColor="#fff" stopOpacity=".78" />
          <stop offset="100%" stopColor="#fff" stopOpacity="0" />
        </radialGradient>
      </defs>

      <ellipse className="mascot-shadow" cx="120" cy="226" rx="58" ry="9" />
      <g className="mascot-body">
        <g className="mascot-legs">
          <g className="mascot-leg mascot-leg--left">
            <path d="M78 187h31v22c0 9-7 15-15 15h-4c-9 0-15-6-15-15Z" fill={`url(#${id}-shell)`} stroke="#cf7895" strokeWidth="4" />
            <ellipse cx="92" cy="216" rx="17" ry="7" fill="#fff0f5" opacity=".8" />
          </g>
          <g className="mascot-leg mascot-leg--right">
            <path d="M131 187h31v22c0 9-7 15-15 15h-4c-9 0-15-6-15-15Z" fill={`url(#${id}-shell)`} stroke="#cf7895" strokeWidth="4" />
            <ellipse cx="145" cy="216" rx="17" ry="7" fill="#fff0f5" opacity=".8" />
          </g>
        </g>

        <g className="mascot-arm mascot-arm--left">
          <path d="M62 145c-13 2-23 13-22 26l2 18c1 9 9 15 18 13 8-2 13-9 12-17l-2-22c-1-9-4-16-8-18Z" fill={`url(#${id}-shell)`} stroke="#cf7895" strokeWidth="4" />
          <ellipse cx="51" cy="192" rx="11" ry="7" transform="rotate(-12 51 192)" fill="#fff1f5" opacity=".7" />
        </g>
        <g className="mascot-arm mascot-arm--right">
          <path d="M178 145c13 2 23 13 22 26l-2 18c-1 9-9 15-18 13-8-2-13-9-12-17l2-22c1-9 4-16 8-18Z" fill={`url(#${id}-shell)`} stroke="#cf7895" strokeWidth="4" />
          <ellipse cx="189" cy="192" rx="11" ry="7" transform="rotate(12 189 192)" fill="#fff1f5" opacity=".7" />
        </g>

        <g className="mascot-torso">
          <path d="M69 149c2-12 13-20 27-20h48c14 0 25 8 27 20l5 39c2 17-11 30-28 30H92c-17 0-30-13-28-30Z" fill={`url(#${id}-shell)`} stroke="#cc7894" strokeWidth="4" />
          <path d="M79 153c4-8 12-12 22-12h38" fill="none" stroke="#fff" strokeWidth="5" strokeLinecap="round" opacity=".62" />
          <ellipse cx="120" cy="179" rx="23" ry="21" fill="#ed9cb5" stroke="#ce7894" strokeWidth="3" />
          <ellipse cx="120" cy="178" rx="15" ry="14" fill={`url(#${id}-head)`} stroke="#fff1f5" strokeWidth="2" />
          <path d="m120 167 3 7 8 1-6 5 2 8-7-4-7 4 2-8-6-5 8-1Z" fill={`url(#${id}-star)`} stroke="#d7a74f" strokeWidth="1.5" strokeLinejoin="round" />
          <ellipse cx="113" cy="172" rx="5" ry="2.5" fill="#fff" opacity=".65" />
        </g>

        <g className="mascot-head">
          <path d="M47 98c0-31 23-53 53-56 17-2 35-2 51 3 26 8 42 27 42 54v31c0 20-16 35-36 35H83c-20 0-36-15-36-35Z" fill={`url(#${id}-head)`} stroke="#cb7894" strokeWidth="5" />
          <path d="M59 83c7-21 25-32 48-34 18-2 38 0 54 8" fill="none" stroke="#fff" strokeWidth="7" strokeLinecap="round" opacity=".65" />
          <path d="M53 109c0-13 9-23 22-23h90c13 0 22 10 22 23v22c0 15-11 26-26 26H79c-15 0-26-11-26-26Z" fill={`url(#${id}-visor)`} stroke="#b76d89" strokeWidth="4" />
          <path d="M67 98c9-7 22-8 36-8" fill="none" stroke={`url(#${id}-shine)`} strokeWidth="6" strokeLinecap="round" />
          <g className={`mascot-eyes mascot-eyes--${activeExpression}`}>
            {expressions[activeExpression]}
          </g>
          <ellipse cx="63" cy="136" rx="10" ry="4" fill="#ef8da9" opacity=".48" />
          <ellipse cx="177" cy="136" rx="10" ry="4" fill="#ef8da9" opacity=".48" />
        </g>

        <g className="mascot-antenna">
          <path d="M120 45V28" stroke="#c87592" strokeWidth="6" strokeLinecap="round" />
          <circle cx="120" cy="17" r="13" fill={`url(#${id}-star)`} stroke="#d3a34c" strokeWidth="3" />
          <path d="m120 9 2.5 5.5 6 .7-4.5 4 1.2 6-5.2-3-5.2 3 1.2-6-4.5-4 6-.7Z" fill="#fffdf2" />
          <path d="M112 15c2-5 6-7 10-7" fill="none" stroke="#fff" strokeWidth="2" strokeLinecap="round" opacity=".8" />
        </g>
      </g>
    </svg>
  )
}
