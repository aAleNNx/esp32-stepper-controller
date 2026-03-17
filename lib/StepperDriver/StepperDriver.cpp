#include "StepperDriver.h"

StepperDriver::StepperDriver(int i1, int i2, int i3, int i4) : _stepIndex(0) {
    _pins[0] = i1;
    _pins[1] = i2;
    _pins[2] = i3;
    _pins[3] = i4;
}

void StepperDriver::begin(){
    for (int i = 0; i < 4; i++){
        pinMode(_pins[i], OUTPUT);
        digitalWrite(_pins[i], LOW);
    }

    applyStep(_stepIndex);
}

void StepperDriver::applyStep(int step){
    static const int sequence[8][4] = {
        {1, 0, 0, 0},
        {1, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 1, 1},
        {0, 0, 0, 1},
        {1, 0, 0, 1}
    };

    for (int i = 0; i < 4; i++){
        digitalWrite(_pins[i], sequence[step][i]);
    }
}

void StepperDriver::stepForward(){
    _stepIndex = (_stepIndex + 1) % 8;
    applyStep(_stepIndex);
}

void StepperDriver::stepBackward(){
    _stepIndex = (_stepIndex + 7) % 8;
    applyStep(_stepIndex);
}
