#pragma once
#include "TextInputReader.h"
#include "TextInputFormatter.h"
#include "CommandValidator.h"
#include "ConsoleNotificationPrinter.h"

class CommandReader
{
	TextInputReader textInputReader;
	TextInputFormatter textInputFormatter;
	CommandValidator commandValidator;
	ConsoleNotificationPrinter notification;
public:
	Command readCommandInput() const;
	Command readValidDigitCommand() const;
};