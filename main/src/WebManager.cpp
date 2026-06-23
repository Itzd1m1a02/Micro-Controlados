#include "../include/WebManager.h"
#include "../include/Config.h"
#include "../include/TimeManager.h"
#include "../include/CommandHandler.h"
#include <ESP8266WebServer.h>

/*
 * WebManager.cpp
 *   Implementa o servidor HTTP embarcado e as rotas do painel web.
 *   O servidor exibe páginas estáticas e aceita comandos de controle remoto.
 */

// Objeto de servidor HTTP usado pelo ESP8266.
static ESP8266WebServer server(WEB_SERVER_PORT);

// Estado atual do modo da página e dados de sensor.
static int currentPageMode = 1;
static float currentTemperature = 0.0;
static float currentHumidity = 0.0;

// Página única dinâmica que se adapta ao modo selecionado no microcontrolador.
static const char index_html[] = R"HTML(<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Painel IoT Dinâmico</title>
  <style>
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background-color: #1e1e2f;
      color: #ffffff;
      display: flex;
      justify-content: center;
      align-items: center;
      height: 100vh;
      margin: 0;
    }

    .card {
      background-color: #2a2a40;
      border-radius: 12px;
      padding: 30px;
      box-shadow: 0 8px 16px rgba(0, 0, 0, 0.4);
      text-align: center;
      width: 300px;
    }

    h2 {
      margin-top: 0;
      color: #00d2ff;
      transition: color 0.3s;
    }

    .dados-sensor {
      background-color: #1e1e2f;
      padding: 15px;
      border-radius: 8px;
      margin-bottom: 20px;
    }

    .dados-sensor p {
      margin: 10px 0;
      font-size: 1.2rem;
    }

    .destaque {
      font-weight: bold;
      color: #00ea5e;
    }

    .controles {
      display: flex;
      gap: 10px;
      justify-content: center;
    }

    button {
      padding: 10px 20px;
      border: none;
      border-radius: 6px;
      font-size: 1rem;
      font-weight: bold;
      cursor: pointer;
      transition: background-color 0.2s;
    }

    .btn-ligar {
      background-color: #00ea5e;
      color: #1e1e2f;
    }

    .btn-ligar:hover {
      background-color: #00c24e;
    }

    .btn-desligar {
      background-color: #ff4757;
      color: #ffffff;
    }

    .btn-desligar:hover {
      background-color: #df3846;
    }
  </style>
</head>
<body>

  <div class="card">
    <h2 id="titulo-pagina">Carregando Sistema...</h2>

    <div class="dados-sensor">
      <p>Modo: <span id="modo" class="destaque">--</span></p>
      <p id="p-data">Data: <span id="data" class="destaque">--/--/----</span></p>
      <p id="p-hora">Hora: <span id="hora" class="destaque">--:--:--</span></p>
      <p id="p-temp">Temperatura: <span id="temperatura" class="destaque">--</span> °C</p>
      <p id="p-umid">Umidade: <span id="umidade" class="destaque">--</span> %</p>
    </div>

    <div class="controles">
      <button class="btn-ligar" onclick="enviarComando('ligar')">Ligar LED</button>
      <button class="btn-desligar" onclick="enviarComando('desligar')">Desligar LED</button>
    </div>
  </div>

  <script>
    const URL_INFO = "/info";
    const URL_COMMAND = "/command?cmd=";

    function formatModo(modo) {
      switch (modo) {
        case 1:
          return 'Hora Atual';
        case 2:
          return 'Clima';
        case 3:
          return 'Hora e Clima';
        default:
          return 'Desconhecido';
      }
    }

    async function buscarDados() {
      try {
        const resposta = await fetch(URL_INFO);
        if (!resposta.ok) throw new Error('Falha ao buscar dados: ' + resposta.status);

        const dados = await resposta.json();
        const nomeModo = formatModo(dados.mode);
        
        // Atualiza o título dinamicamente com base no modo
        document.getElementById('titulo-pagina').innerText = 'Modo ' + dados.mode + ': ' + nomeModo;
        document.getElementById('modo').innerText = nomeModo;

        // Atualiza os valores textuais
        document.getElementById('hora').innerText = dados.time;
        document.getElementById('data').innerText = dados.date.substring(0, 10); // Extrai apenas "YYYY/MM/DD"
        document.getElementById('temperatura').innerText = dados.temperature.toFixed(1);
        document.getElementById('umidade').innerText = dados.humidity.toFixed(1);

        // Mostra/Oculta as linhas inteiras de acordo com o modo
        if (dados.mode === 1) {
          document.getElementById('p-data').style.display = 'block';
          document.getElementById('p-hora').style.display = 'block';
          document.getElementById('p-temp').style.display = 'none';
          document.getElementById('p-umid').style.display = 'none';
        } else if (dados.mode === 2) {
          document.getElementById('p-data').style.display = 'none';
          document.getElementById('p-hora').style.display = 'none';
          document.getElementById('p-temp').style.display = 'block';
          document.getElementById('p-umid').style.display = 'block';
        } else {
          document.getElementById('p-data').style.display = 'block';
          document.getElementById('p-hora').style.display = 'block';
          document.getElementById('p-temp').style.display = 'block';
          document.getElementById('p-umid').style.display = 'block';
        }

      } catch (erro) {
        console.warn('Erro ao buscar dados:', erro.message);
      }
    }

    async function enviarComando(acao) {
      try {
        const resposta = await fetch(URL_COMMAND + acao);
        if (resposta.ok) {
          console.log("Comando enviado: " + acao);
        }
      } catch (erro) {
        console.error('Falha ao enviar comando:', erro);
      }
    }

    buscarDados();
    // Atualiza os dados na tela a cada 2 segundos, captando qualquer mudança do Monitor Serial
    setInterval(buscarDados, 2000);
  </script>
</body>
</html>)HTML";

// Retorna o nome legível do modo de página.
static const char *modeName(int mode) {
  switch (mode) {
    case 1: return "Hora Atual";
    case 2: return "Clima";
    case 3: return "Hora e Clima";
    default: return "Desconhecido";
  }
}

// Ajusta o modo de exibição do dispositivo, limitando aos valores válidos.
void setPageMode(int mode) {
  if (mode < PAGE_MIN) mode = PAGE_MIN;
  if (mode > PAGE_MAX) mode = PAGE_MAX;
  currentPageMode = mode;
}

// Retorna o modo atual de exibição.
int getPageMode() {
  return currentPageMode;
}

// Atualiza os valores de temperatura e umidade que serão exibidos na interface web.
void updateWebSensorData(float temperatura, float umidade) {
  currentTemperature = temperatura;
  currentHumidity = umidade;
}

// Rota responsável por alterar o modo atual através da URL /setMode?mode=X.
static void handleSetMode() {
  if (!server.hasArg("mode")) {
    server.send(400, "text/plain", "Parametro mode ausente");
    return;
  }

  int mode = server.arg("mode").toInt();
  setPageMode(mode);
  server.send(200, "text/plain", "OK");
}

// Rota responsável por executar comandos no dispositivo via HTTP.
// Suporta ligar/desligar o LED e responde com texto simples.
static void handleCommand() {
  if (!server.hasArg("cmd")) {
    server.send(400, "text/plain", "Parametro cmd ausente");
    return;
  }

  String cmd = server.arg("cmd");
  if (executeCommand(cmd)) {
    server.send(200, "text/plain", "Comando " + cmd + " executado.");
  } else {
    server.send(400, "text/plain", "Comando invalido");
  }
}

// Rota que retorna o estado atual do dispositivo como JSON.
// Inclui modo de exibição, horário e medições de sensores.
static void handleInfo() {
  String json = "{";
  json += "\"mode\":" + String(currentPageMode) + ",";
  json += "\"time\":\"" + getCurrentTimeString() + "\",";
  json += "\"date\":\"" + getDateTimeString() + "\",";
  json += "\"temperature\":" + String(currentTemperature, 1) + ",";
  json += "\"humidity\":" + String(currentHumidity, 1);
  json += "}";
  server.send(200, "application/json", json);
}

// Envia o conteúdo HTML fornecido para o cliente.
static void servePage(const char *html) {
  server.send(200, "text/html", html);
}

// Inicializa as rotas HTTP do servidor e o coloca em escuta.
void initWebServer() {
  server.on("/", HTTP_GET, []() {
    servePage(index_html); // Agora serve diretamente nossa página única
  });

  server.on("/setMode", HTTP_GET, handleSetMode);
  server.on("/command", HTTP_GET, handleCommand);
  server.on("/info", HTTP_GET, handleInfo);
  server.onNotFound([]() {
    server.sendHeader("Location", "/");
    server.send(302, "text/plain", "");
  });

  server.begin();
  Serial.print("Servidor web iniciado em: http://");
  Serial.println(WiFi.localIP());
}

// Processa as requisições pendentes do cliente web.
void handleWebClient() {
  server.handleClient();
}
