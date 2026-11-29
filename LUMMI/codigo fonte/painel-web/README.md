# LUMMI Web

Interface mobile-first do assistente físico LUMMI.

## Executar

```powershell
cd nome-do-projeto
npm install
npm run dev
```

## Produção

```powershell
npm run build
npm run preview
```

Os arquivos estáticos gerados ficam em `dist/`.

## Comunicação

O projeto entra automaticamente em modo demonstração ao ser executado em `localhost` ou `127.0.0.1`.

Fora desses endereços, o serviço tenta se comunicar com:

- `GET /api/status`
- `GET /api/config`
- `POST /api/config`

O formato atual do temporizador é:

```json
{
  "focusMinutes": 25,
  "breakMinutes": 5
}
```

O firmware não foi alterado nesta entrega. O Simon Says aguarda um endpoint aprovado no firmware antes de enviar dados reais.

## Mascote LUMMI

O componente em `src/components/Mascot.jsx` usa a imagem oficial `src/assets/mascot/mascote.jpeg`. As animações CSS do personagem inteiro ficam em `src/components/Mascot.css`. A imagem mantém sua proporção original; suas expressões faciais não são alteradas.

O controlador `useLummiController`, em `src/components/lummiController.js`, mantém expressão, animação e posição. Ele oferece:

- `setExpression(...)`
- `setAnimation(...)`
- `wakeUp()`
- `wave()`
- `jump()`
- `celebrate()`
- `moveTo(...)`

Os estados de expressão existentes (`happy`, `excited`, `sleepy`, `focused`, `curious` e `surprised`) continuam disponíveis no controlador para preservar as integrações; a imagem única não muda o rosto de acordo com esses estados.

Animações CSS disponíveis: `idle`, `entering`, `wave`, `jump`, `celebrate`, `sleeping`, `focused` e `excited`. Os movimentos atuam apenas sobre a imagem inteira e respeitam `prefers-reduced-motion`.
