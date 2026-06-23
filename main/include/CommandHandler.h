#pragma once

#include <Arduino.h>

/*
 * CommandHandler.h
 *   Interface para processamento de comandos locais e remotos.
 *   Inclui comandos de terminal serial e sinais recebidos via MQTT.
 */

// Processa comandos recebidos pela interface Serial.
void processSerialCommands();

// Processa comandos recebidos via MQTT.
void processMqttCommands();

// Executa uma ação de comando baseada em uma string. Retorna true se o comando for conhecido.
bool executeCommand(const String& command);
