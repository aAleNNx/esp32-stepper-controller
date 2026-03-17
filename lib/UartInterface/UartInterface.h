#pragma once
#include <Arduino.h>

class UartInterface{
public:
    UartInterface() = default;
    void begin();
    bool readLine(String& line);
    void send(const String& message);
};