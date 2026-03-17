#pragma once
#include <Arduino.h>

class StepperDriver {
public:
    StepperDriver(int i1, int i2, int i3, int i4);

    void begin();
    void stepForward();
    void stepBackward();

private:
    int _pins[4];
    int _stepIndex;

    void applyStep(int step);
};