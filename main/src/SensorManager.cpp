#include <Arduino.h>
#include <DHT.h>
#include "../include/Config.h"
#include "../include/SensorManager.h"

/*
 * SensorManager.cpp
 *   Inicializa o sensor DHT11 e fornece leituras de temperatura e umidade.
 */
DHT dht(DHTPIN, DHTTYPE);

bool initSensors() {
  dht.begin();
  return true;
}

// Lê o sensor DHT11 e valida as leituras.
// Em caso de erro, retorna false e zera os valores.
bool readDHT(float &temperatura, float &umidade) {
  umidade = dht.readHumidity();
  temperatura = dht.readTemperature();

  if (isnan(umidade) || isnan(temperatura)) {
    Serial.println(F("Falha ao ler o sensor DHT!"));
    temperatura = 0.0;
    umidade = 0.0;
    return false;
  }

  return true;
}
