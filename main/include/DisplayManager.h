#pragma once

// Inicializa o display OLED.
void initDisplay();

// Atualiza o conteúdo do display com os status atuais do sistema.
// Recebe a temperatura, umidade, estado do LED e o modo atual da página.
void showSystemStatus(float temperatura, float umidade, int statusLed, int modoAtual);