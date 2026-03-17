#include "CommandParser.h"

Command CommandParser::parse(String input){
    Command cmd;
    cmd.type = CommandType::Unknown;
    cmd.value = 0;

    String command, argument;
    long value;

    input.trim();
    input.toLowerCase();

    int spaceIndex = input.indexOf(' ');
    if (spaceIndex == -1){
        command = input;
        value = 0;
    }
    else
    {
        command = input.substring(0, spaceIndex);
        argument = input.substring(spaceIndex + 1);
        argument.trim();
        value = argument.toInt();
    }

    if (command == "pos"){
        cmd.type = CommandType::SetPosition;
        cmd.value = value;
    }

    else if (command == "move"){
        cmd.type = CommandType::MoveRelative;
        cmd.value = value;
    }

    else if (command == "speed"){
        cmd.type = CommandType::SetSpeed;
        cmd.value = value;
    }

    else if (command == "setpos"){
        cmd.type = CommandType::SetCurrentPosition;
        cmd.value = value;
    }

    else if (command == "pos?"){
        cmd.type = CommandType::GetPosition;
        cmd.value = 0;
    }

    else if (command == "getpos"){
        cmd.type = CommandType::GetPosition;
        cmd.value = 0;
    }

    else if (command == "stop"){
        cmd.type = CommandType::Stop;
        cmd.value = 0;
    }

    else if (command == "help"){
        cmd.type = CommandType::Help;
        cmd.value = 0;
    }

    else{
        cmd.type = CommandType::Unknown;
        cmd.value = 0;
    }

    return cmd;
}