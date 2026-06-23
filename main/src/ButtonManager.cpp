#include "../include/ButtonManager.h"
#include "../include/Config.h"
#include "../include/WebManager.h"

static unsigned long lastDebounceTimeNext = 0;
static unsigned long lastDebounceTimePrev = 0;

static int buttonStateNext = HIGH;
static int lastReadingNext = HIGH;

static int buttonStatePrev = HIGH;
static int lastReadingPrev = HIGH;

static bool modeChangedFlag = true; // Inicia true para forçar a primeira atualização

void initButtons() {
    pinMode(PIN_BTN_NEXT, INPUT_PULLUP);
    pinMode(PIN_BTN_PREV, INPUT_PULLUP);

    // Dá um tempinho (10ms) para o resistor de pull-up interno estabilizar a tensão
    delay(10);

    // Atualiza as leituras com o estado real atual do pino (que deve ser HIGH)
    buttonStateNext = digitalRead(PIN_BTN_NEXT);
    lastReadingNext = buttonStateNext;
    
    buttonStatePrev = digitalRead(PIN_BTN_PREV);
    lastReadingPrev = buttonStatePrev;

    // Sincroniza os temporizadores de debounce com o tempo de boot já decorrido
    lastDebounceTimeNext = millis();
    lastDebounceTimePrev = millis();
}

void handleButtons() {
    // Leitura e debounce do botão "Próximo Modo"
    int readingNext = digitalRead(PIN_BTN_NEXT);
    if (readingNext != lastReadingNext) {
        lastDebounceTimeNext = millis();
    }
    if ((millis() - lastDebounceTimeNext) > DEBOUNCE_DELAY) {
        if (readingNext != buttonStateNext) {
            buttonStateNext = readingNext;
            if (buttonStateNext == LOW) { // Detectou botão pressionado
                Serial.println("Botão NEXT (Próximo) pressionado!");
                int mode = getPageMode() + 1;
                if (mode > PAGE_MAX) mode = PAGE_MIN;
                setPageMode(mode);
                modeChangedFlag = true;
            }
        }
    }
    lastReadingNext = readingNext;

    // Leitura e debounce do botão "Modo Anterior"
    int readingPrev = digitalRead(PIN_BTN_PREV);
    if (readingPrev != lastReadingPrev) {
        lastDebounceTimePrev = millis();
    }
    if ((millis() - lastDebounceTimePrev) > DEBOUNCE_DELAY) {
        if (readingPrev != buttonStatePrev) {
            buttonStatePrev = readingPrev;
            if (buttonStatePrev == LOW) { // Detectou botão pressionado
                Serial.println("Botão PREV (Anterior) pressionado!");
                int mode = getPageMode() - 1;
                if (mode < PAGE_MIN) mode = PAGE_MAX;
                setPageMode(mode);
                modeChangedFlag = true;
            }
        }
    }
    lastReadingPrev = readingPrev;
}

bool checkModeChanged() {
    if (modeChangedFlag) {
        modeChangedFlag = false;
        return true;
    }
    return false;
}