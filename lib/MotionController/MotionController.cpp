#include "MotionController.h"

MotionController::MotionController(StepperDriver& driver)
    : _driver(driver)
{
    _currentPosition = 0;
    _targetPosition = 0;
    _lastStepTime = 0;
    _stepInterval = 1000;
}

void MotionController::setTarget(long position)
{
    _targetPosition = position;
}

void MotionController::update()
{
    unsigned long currentTime = micros();
    if (currentTime - _lastStepTime < _stepInterval) {
        return;
    }
    _lastStepTime = currentTime;
    
    if (_targetPosition < _currentPosition)    {
        _driver.stepBackward();
        _currentPosition--;
    }
    else if(_currentPosition < _targetPosition){
        _driver.stepForward();
        _currentPosition++;
    }
}

void MotionController::setSpeed(int stepsPerSecond)
{
    if (stepsPerSecond > 0) {
        _stepIntervalUs = 1000000 / stepsPerSecond;
    }
}

long MotionController::getPosition(){
    return _currentPosition;
}

void MotionController::setCurrentPosition(long position){
    _currentPosition = position;
    _targetPosition = position;
}
