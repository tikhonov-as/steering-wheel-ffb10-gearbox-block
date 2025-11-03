#include "Arduino.h"
#include "Wire.h"
//#include <avr/io.h>  // Добавляем для работы с портами

#define I2C_ADDRESS 0x10

#if defined(__AVR_ATmega328P__) || defined(__ARDUINO_AVR_NANO__)
    #define R_BTN_PIN A1
    #define GY_PIN A3
    #define GX_PIN A2
#elif defined(__AVR_ATtiny414__)
    #define R_BTN_PIN 0
    #define GY_PIN 1     // аналоговый пин 7
    #define GX_PIN 2     // аналоговый пин 6
#else
    #error "Неподдерживаемая платформа!"
#endif

#define GX_MIN 808
#define GX_MAX 190
#define GY_MIN 33
#define GY_MAX 890

// Матрица соответствий передач
const uint8_t gears[3][3] = {
    {1, 3, 5},  // нечетные передачи
    {0, 0, 0},  // нейтраль
    {2, 4, 6}   // четные передачи
};

uint8_t gear;

// Функция определения диапазона
uint8_t getAxisPosition(uint16_t value, uint16_t min, uint16_t max) {
    uint8_t result = constrain(map(value, min, max, 0, 8), 0, 8);
    if (result < 3) {
        return 0;
    }
    if (result > 5) {
        return 2;
    }
    return 1;
}

void setup() {
    Serial.begin(115200);
    Wire.begin(I2C_ADDRESS);

    Wire.onRequest(requestEvent);

    pinMode(GX_PIN, INPUT);
    pinMode(GY_PIN, INPUT);
    pinMode(R_BTN_PIN, INPUT_PULLUP);

    gear = 0;
}

void loop() {
    gear = readGear();
}

uint8_t readGear() {
    uint8_t rx = getAxisPosition(analogRead(GX_PIN), GX_MIN, GX_MAX);
    uint8_t ry = getAxisPosition(analogRead(GY_PIN), GY_MIN, GY_MAX);

    uint8_t gear = gears[ry][rx];

    bool isR = !digitalRead(R_BTN_PIN);

    if (gear == 6 && isR) {
        gear = 8;
    }

    return gear;
}

void sendGear(uint8_t gear)
{
    Wire.write(gear);
}

void requestEvent() {
    sendGear(gear);
}