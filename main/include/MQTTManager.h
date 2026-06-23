#pragma once

#include <Arduino.h>

/*
 * MQTTManager.h
 *   Interface do módulo de conectividade MQTT para ESP8266.
 *   Responsável por conectar à rede, manter a sessão MQTT e transmitir dados.
 */

// Conecta ao Wi-Fi e inicializa a biblioteca MQTT.
bool initNetwork();

// Executa o loop de manutenção da conexão MQTT.
void maintainMqtt();

// Verifica se há comandos MQTT recebidos.
bool mqttHasCommand();

// Obtém o comando MQTT mais recente.
String mqttGetCommand();

// Envia um payload JSON via MQTT.
bool mqttSendJson(const String &json);
