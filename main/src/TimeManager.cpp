#include "../include/TimeManager.h"
#include <time.h>
#include "../include/Config.h"

/*
 * TimeManager.cpp
 *   Gerencia a sincronização NTP e formatação de data/hora.
 */

bool initNtp() {
  configTime(GMT_OFFSET_SEC, DST_OFFSET_SEC, NTP_SERVER);

  Serial.print("Sincronizando NTP...");
  time_t now = time(nullptr);
  unsigned long start = millis();

  while (now < 100000 && millis() - start < 10000) {
    delay(500);
    Serial.print('.');
    now = time(nullptr);
  }

  if (now < 100000) {
    Serial.println(" falhou.");
    return false;
  }

  Serial.println(" OK");
  return true;
}

// Retorna a hora atual no formato HH:MM:SS.
String getCurrentTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return String("--:--:--");
  }

  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
  return String(buffer);
}

// Retorna a data e hora atual no formato YYYY/MM/DD HH:MM:SS.
String getDateTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return String("----/--/-- --:--:--");
  }

  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%04d/%02d/%02d %02d:%02d:%02d",
           timeinfo.tm_year + 1900,
           timeinfo.tm_mon + 1,
           timeinfo.tm_mday,
           timeinfo.tm_hour,
           timeinfo.tm_min,
           timeinfo.tm_sec);
  return String(buffer);
}
