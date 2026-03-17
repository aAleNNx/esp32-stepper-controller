#include <Arduino.h>
#include "StepperDriver.h"
#include "MotionController.h"
#include "UartInterface.h"
#include "CommandParser.h"

StepperDriver stepper(19,18,5,17);
MotionController motion(stepper);
UartInterface uart;

CommandParser parser;

void commandHandler(const String& command);

void setup() 
{
  uart.begin();
  stepper.begin();

  motion.setTarget(4096); 
  motion.setSpeed(600);
}

void loop() 
{
  String line;
  if (uart.readLine(line)) {
    uart.send("Received: " + line);
    commandHandler(line);
  }
  motion.update();
}

void commandHandler(const String& command){
    Command cmd = parser.parse(command);
    switch (cmd.type) {
        case CommandType::SetPosition:
            motion.setTarget(cmd.value);
            uart.send("Setting target position to " + String(cmd.value));
            break;
        case CommandType::MoveRelative:
            motion.setTarget(motion.getPosition() + cmd.value);
            uart.send("Moving relative by " + String(cmd.value));
            break;
        case CommandType::SetSpeed:
            motion.setSpeed(cmd.value);
            uart.send("Setting speed to " + String(cmd.value) + " steps/s");
            break;
        case CommandType::SetCurrentPosition:
            motion.setCurrentPosition(cmd.value);
            uart.send("Setting current position to " + String(cmd.value));
            break;
        case CommandType::GetPosition:
            uart.send("Current position: " + String(motion.getPosition()));
            break;
        case CommandType::Stop:
            motion.setTarget(motion.getPosition());
            uart.send("Stopping motion");
            break;
        case CommandType::Help:
            uart.send("Available commands:\n"
                      "pos <value> - Set absolute position\n"
                      "move <value> - Move relative by value\n"
                      "speed <value> - Set speed in steps/s\n"
                      "setpos <value> - Set current position\n"
                      "pos? - Get current position\n"
                      "stop - Stop motion\n"
                      "help - Show this message");
            break;
        default:
            uart.send("Unknown command. Type 'help' for a list of commands.");
    }
}