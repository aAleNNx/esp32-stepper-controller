#pragma once
#include "StepperDriver.h"

class MotionController{
public:
    MotionController(StepperDriver& driver);

    void setTarget(long position);
    void update();

    void setSpeed(int stepsPerSecond);

    long getPosition();
    void setCurrentPosition(long position);

private:
    StepperDriver& _driver;

    long _currentPosition;
    long _targetPosition;
    unsigned long _lastStepTime;
    unsigned long _stepInterval;
};