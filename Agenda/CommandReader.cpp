#include <iostream>
#include "CommandReader.h"
#include "Globals.h"

Command CommandReader::readCommandInput() const
{
	char* commandInput = new char[GLOBAL_CONSTANT_CONFIG.MAX_COMMAND_INPUT_LENGTH] {0};
	textInputReader.readTextInput(commandInput, 21);
	textInputFormatter.trimInputSpaces(commandInput);
	return Command(commandInput);
}
Command CommandReader::readValidDigitCommand() const
{
	do
	{
		std::cout << "> ";
		Command command = readCommandInput();
		if (!commandValidator.isValidDigitCommand(command))
		{
			std::cout << "Invalid entry. You can only enter single digit commands. "
				<< "Please re-enter!" << std::endl;
		}
		else
		{
			return command;
		}

	} while (true);
}