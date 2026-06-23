#pragma once

#include <Arduino.h>

// Inicializa os pinos configurados para os botões.
void initButtons();

// Deve ser chamada continuamente no loop() para monitorar e debouncar 
// as interações dos botões físicos e mudar as páginas.
void handleButtons();

// Verifica se houve troca de modo através dos botões.
// Retorna true uma única vez após a mudança, útil para atualizar o display imediatamente.
bool checkModeChanged();