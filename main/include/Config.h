#pragma once

#include <Arduino.h>

/*
 * Config.h
 *   Configurações globais para o firmware IoT.
 *   Este arquivo centraliza constantes que definem:
 *   - credenciais Wi-Fi e MQTT,
 *   - parâmetros do sensor DHT11,
 *   - dimensões e endereço do display OLED,
 *   - fuso horário NTP,
 *   - porta do servidor web,
 *   - limites de modo de página e debounce de botões.
 */

// Tenta incluir um arquivo de configuração local. 
// Este arquivo não deve ser enviado para o Git e deve conter as credenciais reais.
#if __has_include("Config.local.h")
#include "Config.local.h"
#endif

// Exemplo Wi-Fi e MQTT
#ifndef WIFI_SSID
    #define WIFI_SSID "Exemplo De Nome De Rede"
    #define WIFI_PASSWORD "Exemplo De Senha"
#endif
#ifndef MQTT_USUARIO
    #define MQTT_USUARIO "Seu Usuario Da API"
    #define MQTT_SENHA "Senha Do Seu Usuario Da API"
#endif

// Exemplo OTA
#ifndef OTA_HOSTNAME
    #define OTA_HOSTNAME "OTA HOSTNAME"
    #define OTA_PASSWORD "OTA PASSWORD"
#endif

// Intervalo de envio de dados em milissegundos.
#define INTERVALO_ENVIO 10000

// Configuração do display OLED SSD1306.
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Configuração de NTP e servidor web.
#define GMT_OFFSET_SEC -10800
#define DST_OFFSET_SEC 0
#define NTP_SERVER "pool.ntp.org"
#define WEB_SERVER_PORT 80

// Modos válidos de página e debounce de botões.
#define PAGE_MIN 1
#define PAGE_MAX 3

#define DEBOUNCE_DELAY 50

// ==========================================
// MAPEAMENTO DE PINOS (HARDWARE) Mude conforme a necessidade do seu projeto. ultilizei um ESP8266 NodeMCU, mas você pode usar outro microcontrolador compatível com Arduino.
// ==========================================

// --- LED de Status / Controle ---
// Controlado via página Web, Serial ou comando MQTT.
const int pinoLED = D0; // GPIO16

// --- Sensor de Clima (DHT11) ---
// Pino de leitura de Temperatura e Umidade.
#define DHTPIN D5 // GPIO14
#define DHTTYPE DHT11

// --- Comunicação I2C (Display OLED) ---
// Pinos customizados para I2C pois D1 e D2 foram alocados para os botões.
#define OLED_SDA D3 // GPIO0
#define OLED_SCL D4 // GPIO2

// --- Botões Físicos (Navegação) ---
// Responsáveis por avançar ou retroceder os modos do painel.
#define PIN_BTN_NEXT D1 // GPIO5
#define PIN_BTN_PREV D2 // GPIO4
