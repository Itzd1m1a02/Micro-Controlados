#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <scMQTTLib.h>
#include "../include/Config.h"
#include "../include/MQTTManager.h"

/*
 * MQTTManager.cpp
 *   Gerencia a conexão Wi-Fi e troca de mensagens MQTT.
 *   Expondo uma API simples para o loop principal.
 */
scMQTTLib mqtt_sc(MQTT_USUARIO, MQTT_SENHA);

bool initNetwork() {
  Serial.print("\nConectando a ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }

  Serial.println("\nConectado com sucesso!");
  mqtt_sc.iniciar();
  return true;
}

// Mantém a sessão MQTT ativa.
void maintainMqtt() {
  mqtt_sc.manterConexao();
}

// Retorna true se houver comando disponível na fila MQTT.
bool mqttHasCommand() {
  return mqtt_sc.temComando();
}

// Obtém o comando recebido pelo broker MQTT.
String mqttGetCommand() {
  return mqtt_sc.obterComando();
}

// Envia um pacote JSON para o broker MQTT.
bool mqttSendJson(const String &json) {
  return mqtt_sc.enviarJSON(json);
}
