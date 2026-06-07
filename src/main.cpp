#include <Arduino.h>

// 定义 LED 引脚
const int ledPins[] = {2, 4, 5, 18};
const int ledCount = sizeof(ledPins) / sizeof(ledPins[0]);

// LED 当前状态（用于切换）
bool ledState[4] = {false, false, false, false};

void setup() {
    // 初始化串口，波特率 9600
    Serial.begin(9600);
    
    // 初始化所有 LED 引脚为输出，初始低电平（灭）
    for (int i = 0; i < ledCount; i++) {
        pinMode(ledPins[i], OUTPUT);
        digitalWrite(ledPins[i], LOW);
    }
    
    Serial.println("System ready. Send '1'~'4' to toggle LED, other chars ignored.");
}

void loop() {
    // 检查是否有串口数据
    if (Serial.available() > 0) {
        // 读取字符串（遇到换行符结束）
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();                     // 去掉首尾空白（包括换行、回车）
        
        // 忽略空字符串
        if (cmd.length() == 0) return;
        
        // 根据指令执行
        bool valid = false;
        for (int i = 0; i < ledCount; i++) {
            // 比较字符串 "1", "2", "3", "4"
            if (cmd == String(i + 1)) {
                // 切换 LED 状态
                ledState[i] = !ledState[i];
                digitalWrite(ledPins[i], ledState[i] ? HIGH : LOW);
                
                // 发送反馈信息
                Serial.print("LED");
                Serial.print(i + 1);
                Serial.println(ledState[i] ? " on" : " off");
                
                valid = true;
                break;
            }
        }
        
        if (!valid) {
            // 无效指令，不做任何动作，但可选发送提示
            Serial.print("Invalid command: ");
            Serial.println(cmd);
        }
    }
}