#include "../include/OTAManager.h"
#include "../include/Config.h"
#include <ArduinoOTA.h>
#include <Arduino.h>

void initOTA() {
    ArduinoOTA.setHostname(OTA_HOSTNAME);
    ArduinoOTA.setPassword(OTA_PASSWORD);
    
    ArduinoOTA.onStart([]() {
        Serial.println("Inicio da atualizacao via OTA...");
    });
    ArduinoOTA.onEnd([]() {
        Serial.println("\nFim da atualizacao via OTA.");
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("Progresso OTA: %u%%\r", (progress / (total / 100)));
    });
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("Erro OTA [%u]\n", error);
    });
    
    ArduinoOTA.begin();
}

void handleOTA() {
    ArduinoOTA.handle();
}