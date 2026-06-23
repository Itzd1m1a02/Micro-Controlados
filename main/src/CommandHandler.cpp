#include <Arduino.h>
#include "../include/Config.h"
#include "../include/MQTTManager.h"
#include "../include/CommandHandler.h"
#include "../include/WebManager.h"

/*
 * CommandHandler.cpp
 *   Processa comandos recebidos tanto pela serial quanto pela camada MQTT.
 *   Comandos alteram o modo de exibição ou o estado do LED do dispositivo.
 */

bool executeCommand(const String& command) {
  if (command == "ligar") {
    digitalWrite(pinoLED, HIGH);
    Serial.println("Ação: LED Ligado!");
    return true;
  } else if (command == "desligar") {
    digitalWrite(pinoLED, LOW);
    Serial.println("Ação: LED Desligado!");
    return true;
  }
  return false; // Comando não reconhecido
}

void processSerialCommands() {
  if (Serial.available() > 0) {
    char comandoSerial = Serial.read();

    // Comandos de página via teclado serial.
    if (comandoSerial == '1' || comandoSerial == '2' || comandoSerial == '3') {
      int modo = comandoSerial - '0';
      setPageMode(modo);
      Serial.print("Modo da pagina alterado para: ");
      Serial.println(modo);
    } else if (comandoSerial == 'u' || comandoSerial == 'U') {
      setPageMode(getPageMode() + 1);
      Serial.print("Modo da pagina incrementado para: ");
      Serial.println(getPageMode());
    } else if (comandoSerial == 'd' || comandoSerial == 'D') {
      setPageMode(getPageMode() - 1);
      Serial.print("Modo da pagina decrementado para: ");
      Serial.println(getPageMode());
    }
    // Liga/desliga o LED físico via serial.
    else if (comandoSerial == 'l' || comandoSerial == 'L') {
      executeCommand("ligar");
    } else if (comandoSerial == 'o' || comandoSerial == 'O') {
      executeCommand("desligar");
    }
    // Ignora quebras de linha e reporta comandos inválidos.
    else if (comandoSerial != '\n' && comandoSerial != '\r') {
      Serial.println("Comando serial inválido! Use 1,2,3 para paginas, U/D para navegar, L/O para LED.");
    }
  }
}

void processMqttCommands() {
  if (mqttHasCommand()) {
    String comandoMQTT = mqttGetCommand();

    Serial.print("\nCOMANDO MQTT RECEBIDO: ");
    Serial.println(comandoMQTT);

    if (!executeCommand(comandoMQTT)) {
      Serial.println("Ação: Comando não reconhecido.");
    }
  }
}
