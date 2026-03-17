#include "UartInterface.h"

bool UartInterface::readLine(String& line){
    if (Serial.available()){
        line = Serial.readStringUntil('\n');
        line.trim();
        return true;
    }
    return false;
}

void UartInterface::begin(){
    Serial.begin(9600);
    Serial.println("Stepper controller ready");
}

void UartInterface::send(const String& message){
    Serial.println(message);
}