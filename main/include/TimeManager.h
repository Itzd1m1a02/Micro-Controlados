#pragma once

#include <Arduino.h>

/*
 * TimeManager.h
 *   Interface de sincronização NTP e formatação de data/hora.
 */

// Inicializa a sincronização NTP.
bool initNtp();

// Retorna a hora atual formatada como HH:MM:SS.
String getCurrentTimeString();

// Retorna a data e hora atual formatadas como YYYY/MM/DD HH:MM:SS.
String getDateTimeString();
