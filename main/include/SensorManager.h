#pragma once

/*
 * SensorManager.h
 *   Interface do módulo de leitura do sensor DHT11.
 *   Proporciona inicialização e leitura de temperatura e umidade.
 */

// Inicializa o sensor DHT11.
bool initSensors();

// Lê o sensor DHT11 e retorna temperatura e umidade.
bool readDHT(float &temperatura, float &umidade);
