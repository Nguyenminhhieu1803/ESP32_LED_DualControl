#include <Arduino.h>
#include <OneButton.h>

#define BTN_PIN 22
#define LED1    2
#define LED2    5

OneButton button(BTN_PIN, true);

bool ledMode = true;      // true = LED1, false = LED2
bool ledState1 = false;   // trạng thái LED1
bool ledState2 = false;   // trạng thái LED2
bool blinkState = false;  // LED đang nhấp nháy
unsigned long lastBlink = 0;

void singleClick() {
    if (ledMode) {
        ledState1 = !ledState1;
        digitalWrite(LED1, ledState1 ? LOW : HIGH);
    } else {
        ledState2 = !ledState2;
        digitalWrite(LED2, ledState2 ? LOW : HIGH);
    }
}

void doubleClick() {
    ledMode = !ledMode;  // chuyển LED đang điều khiển
}

void longPressStart() {
    blinkState = true;
}

void longPressStop() {
    blinkState = false;
    // khôi phục trạng thái LED đang điều khiển
    if (ledMode) digitalWrite(LED1, ledState1 ? LOW : HIGH);
    else         digitalWrite(LED2, ledState2 ? LOW : HIGH);
}

void setup() {
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);

    button.attachClick(singleClick);
    button.attachDoubleClick(doubleClick);
    button.attachLongPressStart(longPressStart);
    button.attachLongPressStop(longPressStop);

    Serial.begin(115200);
}

void loop() {
    button.tick();

    if (blinkState) {
        unsigned long now = millis();
        if (now - lastBlink >= 200) {
            lastBlink = now;
            if (ledMode) digitalWrite(LED1, !digitalRead(LED1));
            else         digitalWrite(LED2, !digitalRead(LED2));
        }
    }
}
