# Pinout do Projeto

Este arquivo descreve todos os pinos (GPIOs) utilizados no projeto com o ESP8266 (NodeMCU/Wemos D1 Mini).

| Componente | Pino ESP8266 | Pino Físico (Placa) | Função / Notas |
| :--- | :--- | :--- | :--- |
| **LED Status / Controle** | GPIO16 | D0 | Controlado via página Web ou comando MQTT |
| **Sensor DHT11** | GPIO14 | D5 | Leitura de Temperatura e Umidade |
| **Display OLED (SDA)** | GPIO0 | D3 | Comunicação I2C remanejada (Dados) |
| **Display OLED (SCL)** | GPIO2 | D4 | Comunicação I2C remanejada (Clock) |
| **Botão Próximo (Next)** | GPIO5 | D1 | Avança o modo atual exibido no Display e Painel Web |
| **Botão Anterior (Prev)** | GPIO4 | D2 | Retrocede o modo atual exibido no Display e Painel Web |

*Obs: Por padrão, o ESP8266 usa D1 e D2 para o I2C. Como esses pinos foram dedicados aos botões, a inicialização do I2C foi remapeada manualmente utilizando a instrução `Wire.begin(D3, D4);`.*