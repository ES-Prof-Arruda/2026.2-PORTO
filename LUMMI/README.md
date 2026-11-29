# LUMMI --- Sistema de foco e descanso com ESP32

O **LUMMI** é um projeto de Sistemas Embarcados que combina um
dispositivo baseado em **ESP32** com um painel web para apoiar sessões
de foco e descanso. O dispositivo utiliza um display OLED, botões
físicos, LEDs e buzzer para apresentar o estado do temporizador e
fornecer feedback ao usuário. O painel web permite consultar o
dispositivo, configurar os tempos e acessar o modo de jogo Simon Says.
------------------------------------------------------------------------

## Visão geral

O sistema está dividido em duas partes:

1.  **Dispositivo embarcado:** executa o temporizador, controla o
    display OLED, lê os botões, aciona LEDs e buzzer e executa o jogo
    Simon Says.
2.  **Painel web:** interface desenvolvida com React, com navegação
    entre as áreas Início, Foco, Simon Says, Meu LUMMI e Ajuda. A
    comunicação com o dispositivo é feita por requisições HTTP para a
    API executada no ESP32.

O firmware inicia uma rede Wi-Fi própria chamada `LUMMI` e também tenta
se conectar a uma rede externa usando as credenciais definidas em
`ProjectSecrets.h`. O servidor HTTP utiliza a porta **80**. O endereço
padrão configurado para o ponto de acesso do ESP32 é `192.168.4.1`.

## Funcionalidades

### Temporizador de foco e descanso

-   Configuração do tempo de foco entre **5 e 120 minutos**.
-   Configuração do tempo de descanso entre **1 e 30 minutos**.
-   Valores padrão definidos no firmware: **25 minutos de foco** e **5
    minutos de descanso**.
-   Estados do temporizador: `Idle`, `Focus`, `Break` e `Paused`.
-   Início, pausa e retomada pelo botão físico B1.
-   Reinicialização pelo pressionamento longo do botão B2, quando a tela
    de foco está aberta.
-   Registro de interrupções durante uma sessão de foco, acionado pelo
    botão B3.
-   Transição automática do foco para o descanso e retorno ao estado
    ocioso ao final do descanso.
-   Adição remota de um minuto à sessão de foco, quando o estado
    permite.

O controle do tempo utiliza `millis()` no `TimerManager`, sem depender
de `delay()` para a contagem do temporizador.

### Feedback visual e sonoro

O `SignalManager` controla:

-   LED vermelho durante o foco.
-   LED verde durante o descanso.
-   LED amarelo durante a pausa.
-   Buzzer para sinalizar início de foco, início de descanso, pausa e
    conclusão do ciclo.

### Menu e display OLED

O menu do dispositivo possui as opções:

-   **Foco**
-   **Simon Says**

O `DisplayManager` apresenta o menu, o temporizador, mensagens de
feedback, seleção de dificuldade, estado do Simon Says e tela de fim de
jogo.

A configuração do código utiliza um display OLED SSD1306 de **128 × 64
pixels**, comunicação I²C e endereço `0x3C`.

### Simon Says

O firmware contém um jogo de memória baseado em uma sequência de três
cores:

-   Vermelho
-   Amarelo
-   Verde

O jogo oferece três dificuldades:

-   Fácil
-   Normal
-   Difícil

A sequência começa com tamanhos diferentes conforme a dificuldade. A
velocidade aumenta conforme as rodadas avançam, respeitando um limite
mínimo configurado no código. O jogador responde usando os botões
físicos. A pontuação e o recorde são controlados pelo
`SimonSaysManager`, e o recorde é armazenado usando `Preferences` quando
a inicialização desse armazenamento é bem-sucedida.

### Painel web

O painel contém as seguintes áreas:

-   **Início:** apresentação do LUMMI e consulta do estado do
    dispositivo.
-   **Foco:** consulta e envio das configurações de foco e descanso,
    além da solicitação de início remoto.
-   **Simon Says:** seleção de dificuldade e solicitação de início do
    jogo.
-   **Meu LUMMI:** informações e atualização do estado do dispositivo.
-   **Ajuda:** orientações de utilização.

O mascote possui expressões e animações controladas pelo código React.

O serviço `deviceService.js` diferencia o modo de demonstração do modo
de comunicação real. Em modo de demonstração, as ações não são enviadas
ao ESP32 e o serviço retorna respostas identificadas como demonstração.

------------------------------------------------------------------------

## Arquitetura

``` text
                 USUÁRIO
             /             \
     Botões físicos       Painel web
          |               React + Vite
          |                   |
          |               HTTP / JSON
          |                   |
          +------ ESP32 ------+
                    |
        +-----------+-----------+
        |           |           |
    TimerManager  MenuManager  LummiHttpServer
        |           |           |
        |       DisplayManager  |
        |       SignalManager   |
        |       SimonSaysManager|
        |                       |
        +------ OLED / LEDs / Buzzer
```

O firmware é organizado em módulos para separar leitura de entradas,
lógica do temporizador, navegação, exibição, sinais e jogo. O servidor
HTTP acessa os módulos necessários para disponibilizar as operações ao
painel.

## Estrutura do projeto

No ZIP enviado, os diretórios principais estão organizados desta forma:

``` text
LUMMI ATUALIZADO/
├── lummi-faceweb/
│   └── nome-do-projeto/
│       ├── package.json
│       ├── package-lock.json
│       ├── vite.config.js
│       └── src/
│           ├── App.jsx
│           ├── App.css
│           ├── index.css
│           ├── components/
│           │   ├── lummiController.js
│           │   ├── Mascot.jsx
│           │   └── Mascot.css
│           ├── pages/
│           │   └── Pages.jsx
│           └── services/
│               └── deviceService.js
└── lummi-firware/
    └── LUMMI_Firmware/
        ├── LUMMI_Firmware.ino
        ├── ProjectConfig.h
        ├── ProjectSecrets.h
        ├── ButtonManager.h / .cpp
        ├── DisplayManager.h / .cpp
        ├── MenuManager.h / .cpp
        ├── TimerManager.h / .cpp
        ├── SignalManager.h / .cpp
        ├── SimonSaysManager.h / .cpp
        ├── LummiWiFiManager.h / .cpp
        └── LummiHttpServer.h / .cpp
```

Observação: o nome `lummi-firware` está escrito dessa forma no ZIP
recebido. Ao reorganizar o repositório, recomenda-se padronizar para
`firmware`, sem alterar o conteúdo dos arquivos sem necessidade.

------------------------------------------------------------------------

## Hardware e pinagem configurada

A pinagem abaixo foi lida de `ProjectConfig.h`. Ela representa a
configuração existente no código, não uma confirmação de que todos os
componentes estejam fisicamente conectados.

  Componente       Pino do ESP32
  -------------- ---------------
  OLED SDA               GPIO 21
  OLED SCL               GPIO 22
  Botão B1               GPIO 32
  Botão B2               GPIO 33
  Botão B3               GPIO 26
  LED vermelho           GPIO 18
  LED verde              GPIO 19
  LED amarelo            GPIO 23
  Buzzer                  GPIO 4

Configuração do display:

  Parâmetro     Valor
  ------------- ----------
  Controlador   SSD1306
  Resolução     128 × 64
  Comunicação   I²C
  Endereço      `0x3C`
  Reset         `-1`

------------------------------------------------------------------------

## Firmware ESP32

O firmware principal está em `LUMMI_Firmware.ino`.

### Inicialização

Na função `setup()`, o firmware:

1.  Inicializa a comunicação serial em 115200 baud.
2.  Inicializa o Wi-Fi.
3.  Inicializa os botões.
4.  Inicializa o display.
5.  Inicializa o temporizador.
6.  Inicializa os sinais.
7.  Inicializa o Simon Says.
8.  Inicializa o menu.
9.  Inicia o servidor HTTP se o ponto de acesso Wi-Fi estiver ativo.

### Ciclo principal

Na função `loop()`:

1.  Obtém o tempo atual com `millis()`.
2.  Atualiza a leitura dos botões.
3.  Atualiza o menu e os módulos associados.
4.  Processa as requisições recebidas pelo servidor HTTP.

### Responsabilidade dos módulos

  -----------------------------------------------------------------------
  Módulo                              Responsabilidade
  ----------------------------------- -----------------------------------
  `ButtonManager`                     Leitura dos três botões, debounce e
                                      geração de eventos de clique e
                                      pressão longa.

  `TimerManager`                      Estados do temporizador, contagem,
                                      pausa, retomada, configurações e
                                      interrupções.

  `MenuManager`                       Navegação entre Foco e Simon Says,
                                      tratamento de eventos e transições
                                      de tela.

  `DisplayManager`                    Exibição do menu, temporizador,
                                      mensagens, dificuldade e telas do
                                      Simon Says no OLED.

  `SignalManager`                     Controle dos LEDs e do buzzer de
                                      acordo com os eventos do sistema.

  `SimonSaysManager`                  Sequência de cores, dificuldade,
                                      respostas, pontuação e recorde do
                                      jogo.

  `LummiWiFiManager`                  Criação do ponto de acesso LUMMI e
                                      tentativa de conexão com uma rede
                                      externa.

  `LummiHttpServer`                   Servidor HTTP e endpoints para
                                      comunicação com o painel web.
  -----------------------------------------------------------------------

## Painel web

O painel utiliza React e Vite. O ponto de entrada da aplicação é
`src/main.jsx`, e a composição principal das telas está em `src/App.jsx`
e `src/pages/Pages.jsx`.

O serviço de comunicação está em:

``` text
src/services/deviceService.js
```

### Proxy de desenvolvimento

O arquivo `vite.config.js` configura um proxy para requisições iniciadas
com `/api`. O destino padrão definido no código é:

``` text
http://192.168.0.5
```

Esse destino pode ser substituído pela variável de ambiente
`VITE_LUMMI_API_TARGET`.

Exemplo de arquivo `.env.local` para desenvolvimento:

``` env
VITE_LUMMI_API_TARGET=http://192.168.4.1
```
------------------------------------------------------------------------

## API HTTP

O servidor é implementado em `LummiHttpServer.cpp` e utiliza a porta
**80**.

  -----------------------------------------------------------------------
  Método                  Endpoint                Finalidade
  ----------------------- ----------------------- -----------------------
  `GET`                   `/api/status`           Consulta o estado do
                                                  temporizador e
                                                  informações de Wi-Fi.

  `GET`                   `/api/config`           Consulta os tempos de
                                                  foco e descanso
                                                  configurados.

  `POST`                  `/api/config`           Atualiza os tempos de
                                                  foco e descanso.

  `POST`                  `/api/timer/start`      Solicita o início
                                                  remoto do foco.

  `POST`                  `/api/timer/cancel`     Cancela a sessão e
                                                  retorna o temporizador
                                                  para `idle`.

  `POST`                  `/api/timer/add-time`   Adiciona um minuto ao
                                                  foco, quando permitido.

  `GET`                   `/api/simon/status`     Consulta o estado e as
                                                  informações do Simon
                                                  Says.

  `POST`                  `/api/simon/config`     Configura a dificuldade
                                                  do Simon Says.

  `POST`                  `/api/simon/start`      Solicita o início do
                                                  Simon Says.
  -----------------------------------------------------------------------

### Exemplos de requisição

Consultar as configurações:

``` http
GET /api/config
```

Resposta esperada conforme o formato implementado:

``` json
{
  "focusMinutes": 25,
  "breakMinutes": 5
}
```

Atualizar as configurações:

``` http
POST /api/config
Content-Type: application/json
```

``` json
{
  "focusMinutes": 30,
  "breakMinutes": 10
}
```

Solicitar o início remoto do foco:

``` http
POST /api/timer/start
```

O firmware responde com `200` e `started: true` quando aceita o início.
Quando não pode iniciar, responde com `409` e informa o motivo, por
exemplo: foco já em andamento, descanso ativo, sessão pausada ou Simon
Says ativo.

------------------------------------------------------------------------

## Configuração e execução

### 1. Firmware

1.  Abra o Arduino IDE.
2.  Abra o arquivo `LUMMI_Firmware.ino` dentro da pasta
    `LUMMI_Firmware`.
3.  Selecione a placa ESP32 correspondente ao hardware utilizado.
4.  Confira as bibliotecas necessárias e a configuração dos pinos em
    `ProjectConfig.h`.
5.  Configure as credenciais locais em `ProjectSecrets.h`, sem publicar
    esse arquivo.
6.  Compile o firmware.
7.  Faça o upload para o ESP32.
8.  Abra o Monitor Serial em **115200 baud** para acompanhar a
    inicialização do Wi-Fi e do servidor.
9. Por segurança, o arquivo ProjectSecrets.h não é disponibilizado no repositório, pois contém credenciais de Wi-Fi.

Para configurar o firmware:

    1. Na pasta codigo fonte/firmware, faça uma cópia do arquivo ProjectSecrets.example.h.

    2. Renomeie a cópia para ProjectSecrets.h.

    3. Abra o novo arquivo e preencha os dados da rede Wi-Fi e a senha do ponto de acesso.

    4. Mantenha o arquivo ProjectSecrets.h apenas no ambiente local. Não o envie ao GitHub.

O arquivo ProjectSecrets.example.h contém somente valores de exemplo.

O servidor HTTP é iniciado quando o ponto de acesso próprio do LUMMI é
ativado. O código informa o endereço padrão `http://192.168.4.1`.

### 2. Painel web

Antes de executar em outra máquina:

1.  Entre na pasta `lummi-faceweb/nome-do-projeto`.
2.  Revise o `package.json`, pois o arquivo presente no ZIP não declara
    os scripts e as dependências do painel.
3.  Garanta que as dependências React, React DOM, Vite e o plugin React
    do Vite estejam corretamente declaradas e instaladas.
4.  Configure `VITE_LUMMI_API_TARGET` para o endereço do ESP32, se
    necessário.
5.  Inicie o servidor de desenvolvimento do Vite após completar a
    configuração do pacote.

O servidor Vite está configurado para aceitar conexões na rede local
(`host: 0.0.0.0`), permitindo acesso por outros dispositivos na mesma
rede, desde que a rede e o firewall permitam.

------------------------------------------------------------------------

## Bibliotecas e dependências

### Firmware

Pelos includes e APIs presentes no código, o firmware utiliza:

-   Arduino framework para ESP32.
-   `WiFi.h` e `WebServer.h` do ambiente ESP32.
-   `Wire.h` para comunicação I²C.
-   `Adafruit_GFX` para recursos gráficos.
-   `Adafruit_SSD1306` para o display OLED.
-   `ArduinoJson` para leitura e geração de JSON.
-   `Preferences` para armazenamento persistente do recorde do Simon
    Says.
-   `esp_system.h` para geração de valores aleatórios no ESP32.

As bibliotecas devem estar instaladas em versões compatíveis com a placa
e com o core ESP32 utilizado.

### Painel web

-   React.
-   React DOM.
-   Vite.
-   `@vitejs/plugin-react`.

As versões exatas e os scripts de execução precisam ser conferidos e
declarados no `package.json` antes de reproduzir a instalação em outro
ambiente.

------------------------------------------------------------------------

**LUMMI --- Projeto de Sistemas Embarcados.**
