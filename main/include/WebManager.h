#pragma once

#include <Arduino.h>

/*
 * WebManager.h
 *   Interface do servidor HTTP embarcado.
 *   Controla páginas web, ações remotas e dados retornados ao cliente.
 */

// Inicializa o servidor web e configura as rotas HTTP.
void initWebServer();

// Processa novas requisições HTTP.
void handleWebClient();

// Define o modo de exibição atual do dispositivo.
void setPageMode(int mode);

// Recupera o modo de exibição atual.
int getPageMode();

// Atualiza os dados de temperatura e umidade exibidos na web.
void updateWebSensorData(float temperatura, float umidade);
