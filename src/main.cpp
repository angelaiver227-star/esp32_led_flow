#include <Arduino.h>

// 定义 LED 所接的 GPIO 引脚
const int ledPins[] = {2, 4, 5, 18};  // 至少 4 个引脚
const int ledCount = sizeof(ledPins) / sizeof(ledPins[0]);

void setup() {
    // 将所有引脚设置为输出模式，初始为低电平（熄灭）
    for (int i = 0; i < ledCount; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);
    }
}

void loop() {
    // 依次点亮每个 LED（从左到右）
    for (int i = 0; i < ledCount; i++) {
        digitalWrite(ledPins[i], HIGH);
        delay(100);          // 修改这里的数值可以改变流动速度
    }
    // 依次熄灭每个 LED（从左到右）
    for (int i = 0; i < ledCount; i++) {
        digitalWrite(ledPins[i], LOW);
        delay(100);          // 同样可修改延时
    }
}