#include <ArduinoJson.h>
#include "include/Config.h"
#include "include/DisplayManager.h"
#include "include/SensorManager.h"
#include "include/MQTTManager.h"
#include "include/CommandHandler.h"
#include "include/TimeManager.h"
#include "include/WebManager.h"
#include "include/ButtonManager.h"
#include "include/OTAManager.h"

/*
 * main.ino
 *   Ponto de entrada do firmware.
 *   Coordena a inicialização dos módulos e o loop principal de execução.
 */

// Timestamp do último envio de dados via MQTT.
unsigned long ultimoEnvio = 0;

// Variáveis para manter o último estado conhecido e atualizar o display instantaneamente
static float ultimaTemp = 0.0;
static float ultimaUmid = 0.0;
static int ultimoModo = 1;

// Setup inicial do dispositivo: serial, LEDs, módulos de hardware e rede.
void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(pinoLED, OUTPUT);
  digitalWrite(pinoLED, LOW);

  initDisplay();
  initSensors();
  initNetwork();
  initNtp();
  initWebServer();
  initButtons();
  initOTA();
}

/*
 * loop()
 *   Função principal executada continuamente.
 *   Mantém a conexão MQTT, processa comandos locais/remotos,
 *   atualiza o servidor web e envia medições periodicamente.
 */
void loop() {
  maintainMqtt();
  processSerialCommands();
  processMqttCommands();
  handleWebClient();
  handleButtons();
  handleOTA();

  // Atualiza o display instantaneamente caso o modo tenha sido alterado (botões, serial, web)
  if (getPageMode() != ultimoModo) {
    ultimoModo = getPageMode();
    showSystemStatus(ultimaTemp, ultimaUmid, digitalRead(pinoLED), ultimoModo);
  }

  if (millis() - ultimoEnvio > INTERVALO_ENVIO) {
    float umidade = 0.0;
    float temperatura = 0.0;

    // Lê os sensores e mantém os dados atualizados para o cliente web.
    readDHT(temperatura, umidade);
    ultimaTemp = temperatura;
    ultimaUmid = umidade;
    updateWebSensorData(temperatura, umidade);
    showSystemStatus(temperatura, umidade, digitalRead(pinoLED), getPageMode());

    // Monta o pacote JSON contendo o estado atual do dispositivo.
    DynamicJsonDocument doc(256);
    doc["temperatura"] = temperatura;
    doc["umidade"] = umidade;
    doc["status_led"] = digitalRead(pinoLED);
    doc["pagina"] = getPageMode();
    doc["hora"] = getCurrentTimeString();
    doc["mensagem"] = "Dados lidos com sucesso";

    String pacoteJSON;
    serializeJson(doc, pacoteJSON);

    if (mqttSendJson(pacoteJSON)) {
      Serial.print("Dados enviados: ");
      Serial.println(pacoteJSON);
    }

    ultimoEnvio = millis();
  }
}
