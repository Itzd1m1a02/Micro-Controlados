#include "../include/DisplayManager.h"
#include "../include/Config.h"
#include "../include/TimeManager.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Instancia o display com os parâmetros definidos no Config.h
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void initDisplay() {
    // Inicializa o barramento I2C com os pinos remapeados (SDA=D3, SCL=D4)
    Wire.begin(OLED_SDA, OLED_SCL);

    // Tenta inicializar o display no endereço I2C configurado
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println(F("Falha ao inicializar o display SSD1306"));
    }
    
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    
    display.setCursor(0, 10);
    display.println(F("Iniciando Sistema..."));
    display.display();
}

void showSystemStatus(float temperatura, float umidade, int statusLed, int modoAtual) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    
    // Renderiza o cabeçalho no display
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("Menu: ");
    display.print(modoAtual);
    display.print(" | LED: ");
    display.println(statusLed ? "ON" : "OFF");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    // Renderiza o corpo com base no modo selecionado
    display.setCursor(0, 16);
    
    if (modoAtual == 1) {
        // Modo 1: Apenas Hora e Data
        display.setTextSize(1);
        display.println("Hora Atual:");
        display.setTextSize(2);
        display.println(getCurrentTimeString());
        display.setTextSize(1);
        display.println("");
        display.println(getDateTimeString());
        
    } else if (modoAtual == 2) {
        // Modo 2: Apenas Clima
        display.setTextSize(1);
        display.println("Clima Atual:");
        display.println("");
        display.print("Temp: ");
        display.print(temperatura, 1);
        display.println(" C");
        display.println("");
        display.print("Umid: ");
        display.print(umidade, 1);
        display.println(" %");
        
    } else if (modoAtual == 3) {
        // Modo 3: Hora e Clima Resumidos
        display.setTextSize(1);
        display.print("Hora: ");
        display.println(getCurrentTimeString());
        display.println("");
        display.print("T: "); display.print(temperatura, 1); display.println(" C");
        display.print("U: "); display.print(umidade, 1); display.println(" %");
    }

    // Envia o frame final para a tela
    display.display();
}