# ESP32 LED Dual Control

## Mô tả dự án

Project này sử dụng **ESP32 DevKit V1** để điều khiển **2 LED** bằng **1 nút bấm** với thư viện **OneButton**.  

- LED1: trên devboard hoặc nối ngoài GPIO2  
- LED2: nối ngoài GPIO5  
- Nút bấm: GPIO22  

Chức năng:

- **Single click** → bật/tắt LED đang được chọn  
- **Double click** → chuyển LED đang điều khiển  
- **Long press** → nhấp nháy LED đang điều khiển, tần số 200ms  

---

## Phần cứng

| Linh kiện        | Chân GPIO        | Ghi chú                                      |
|-----------------|-----------------|---------------------------------------------|
| LED1 (đỏ)        | GPIO2           | Active-low, nối qua trở 220Ω hoặc 1kΩ      |
| LED2 (xanh)      | GPIO5           | Active-low, nối qua trở 220Ω               |
| Button           | GPIO22          | Nối với GND, sử dụng INPUT_PULLUP          |

Sơ đồ kết nối:

lua
Sao chép mã
   3.3V
    |
   ---
   | | 220Ω/1kΩ
   ---
    |
GPIO2 ---|> LED1
GPIO5 ---|> LED2
GND --- Button --- GPIO22

arduino
Sao chép mã

> Lưu ý: LED **active-low** → LOW = LED sáng, HIGH = LED tắt.

---

## Phần mềm

- **Framework**: Arduino trên PlatformIO  
- **Thư viện**: OneButton để phát hiện single click, double click và long press  

### Mã nguồn chính (`main.cpp`)

```cpp
#include <Arduino.h>
#include <OneButton.h>

#define BTN_PIN 22
#define LED1    2
#define LED2    5

OneButton button(BTN_PIN, true);

bool ledMode = true;      // true = LED1, false = LED2
bool ledState1 = false;
bool ledState2 = false;
bool blinkState = false;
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
    ledMode = !ledMode;
}

void longPressStart() {
    blinkState = true;
}

void longPressStop() {
    blinkState = false;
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