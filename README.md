# Projeto IoT - Painel Dinâmico e Estação Climática com ESP8266

Este projeto implementa um sistema embarcado completo utilizando o microcontrolador ESP8266. Ele é capaz de capturar dados de um sensor de temperatura e umidade (DHT11), sincronizar o horário mundial via protocolo NTP, apresentar informações diretamente num Display OLED local e abrigar um servidor Web moderno. Adicionalmente, possui conectividade MQTT, atualizações remotas via OTA (Over-The-Air) e botões físicos para interagir com os menus.

## Funcionalidades Principais

- **Monitoramento Ambiental**: Leitura da temperatura e umidade do ar através do DHT11.
- **Horário Sincronizado**: Obtém automaticamente as informações de relógio/data através do servidor NTP.
- **Painel Web (Web Server Embarcado)**: O ESP8266 hospeda uma aplicação Web em formato de interface única (Single Page), acessível via navegador, para a visualização dos dados em tempo real. As requisições ocorrem de forma fluida via AJAX.
- **Navegação Sincronizada (Display e Site)**: Os menus podem ser alterados através de botões físicos que contam com técnica de *debouncing*. Mudar de modo no hardware reflete imediatamente no Painel Web.
- **Atuação e Controle**: Através do painel Web, há botões para atuar diretamente nos componentes de hardware do projeto (ex: navegar entre infotmações no display).
- **Integração MQTT**: Capacidade de transmitir pacotes JSON via MQTT para registro na nuvem e receber comandos remotos externos.
- **Atualizações OTA**: Capacidade de atualizar o firmware sem fio via rede local (Over-The-Air).

## Estrutura do Código

- `Config.h`: Centraliza credenciais de Wi-Fi, configurações de MQTT, intervalos e mapeamento de pinos do hardware.
- `WebManager`: Fornece a infraestrutura de servidor Web, entregando o arquivo `.html` e expondo endpoints API (ex: `/info` ou `/command`).
- `SensorManager`: Gerencia a rotina de inicialização e as aquisições de valores de temperatura e umidade.
- `MQTTManager`: Executa a manutenção da conexão, publicando logs e escutando por tópicos inscritos.
- `ButtonManager`: Aplica leitura contínua do estado dos botões, trocando em segurança as páginas e visuais do sistema.
- `DisplayManager`: Renderiza as interfaces visuais e os menus no Display OLED, exibindo o status do sistema (temperatura, umidade, estado do LED e modo atual) e atualizando instantaneamente as interações do hardware.
- `CommandHandler`: Interpreta e gerencia os comandos recebidos seja pela porta Serial ou via tópicos MQTT (ex: ligar/desligar atuadores).
- `TimeManager`: Estabelece comunicação NTP e lida com o formato padrão das datas/horas para a tela.
- `OTAManager`: Configura as rotinas do ArduinoOTA para que a placa possa receber código novo via Wi-Fi.

## Requisitos de Hardware

- 1x Microcontrolador ESP8266 (Recomendado NodeMCU ou Wemos D1 Mini)
- 1x Sensor DHT11 (Pino D5)
- 1x Display OLED SSD1306 (Comunicação I2C remapeada para os pinos D3 e D4)
- 2x Push-Buttons
- 1x LED (Tanto faz interno ou externo para efeitos de demonstração)

### Nota sobre a ausência do RFID

Durante as fases de testes deste projeto, a implementação de um leitor de cartões RFID (módulo MFRC522) chegou a ser elaborada. No entanto, o ESP8266 possui portas fixas em hardware para o barramento de alta velocidade SPI (pinos D5 a D8). Como o pino **D5 (SCK)** precisaria ser compartilhado ou entraria em conflito com o pino de pulsos do sensor **DHT11**, a operação simultânea causaria interferência elétrica e perda de dados. Optou-se por remover a funcionalidade do RFID do escopo final para garantir estabilidade e precisão total nas aquisições de temperatura e umidade.

### Arquitetura do Software e a Ausência de um RTOS

Este projeto foi desenvolvido utilizando a arquitetura de *super-loop*, um padrão comum no ecossistema Arduino. O `loop()` principal é responsável por orquestrar e chamar sequencialmente as funções de cada módulo (Web, MQTT, Sensores, etc.).

A escolha por não utilizar um Sistema Operacional de Tempo Real (RTOS), como o FreeRTOS (que está disponível para o ESP8266), foi deliberada e baseada nos seguintes pontos:

*   **Simplicidade e Foco:** A abordagem de *super-loop* é mais simples de implementar e depurar para a escala deste projeto. O foco é demonstrar a integração de diferentes periféricos e protocolos de forma clara e direta.
*   **Desempenho Suficiente:** As tarefas executadas (ler sensor, atualizar display, responder a requisições web) não possuem requisitos de tempo real estritos. A execução cooperativa dentro do `loop()` é rápida o suficiente para garantir uma experiência de usuário fluida e sem atrasos perceptíveis, desde que se evitem funções de bloqueio (`delay()`).
*   **Baixo Overhead:** Embora o ESP8266 seja capaz de rodar um RTOS, a arquitetura atual consome menos recursos de memória e processamento, o que é sempre uma boa prática em sistemas embarcados.

Em resumo, um RTOS seria uma camada de complexidade desnecessária para os objetivos deste projeto, que são atendidos com eficiência pela arquitetura de *loop* cooperativo.

## Instalação e Uso

1. **Configuração de Rede**: Altere as constantes `WIFI_SSID` e `WIFI_PASSWORD` dentro do `Config.h`. Configure também seus dados do broker MQTT (`MQTT_USUARIO` / `MQTT_SENHA`).
2. **Montagem Física**: Monte os componentes de acordo com a pinagem especificada no arquivo `PINOUT.md`.
3. **Gravação**: Instale as bibliotecas necessárias listadas em seu PlatformIO ou Arduino IDE (DHT, ESP8266WebServer, Adafruit SSD1306, etc) e grave no ESP8266.
4. **Uso**:
   - Abra o Monitor Serial e veja o IP atribuído ao ESP8266.
   - Em um dispositivo na mesma rede Wi-Fi, digite o IP em seu navegador web para visualizar o painel.
   - Interaja com os botões físicos e perceba que as atualizações ocorrem não só localmente no display, mas automaticamente no site (via AJAX poll).

---