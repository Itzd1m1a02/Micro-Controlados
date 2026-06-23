#pragma once

// Configura as credenciais e inicializa o serviço OTA no ESP8266.
void initOTA();

// Deve ser chamado continuamente no loop() para processar possíveis
// pedidos de atualização de firmware via rede.
void handleOTA();