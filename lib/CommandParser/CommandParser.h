#pragma once
#include <Arduino.h>

enum class CommandType
{
    SetPosition,
    MoveRelative,
    SetSpeed,
    SetCurrentPosition,
    GetPosition,
    Help,
    Unknown
};

struct Command
{
    CommandType type;
    long value;
};

class CommandParser
{
public:
    Command parse(String input);
};