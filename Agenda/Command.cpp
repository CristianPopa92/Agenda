#include "Command.h"
#include "Globals.h"

Command::Command() :
	commandInput{ new char[GLOBAL_CONSTANT_CONFIG.MAX_COMMAND_INPUT_LENGTH] {0} }
{
}
Command::Command(char*& commandInputParam) : 
	commandInput{ commandInputParam }
{
	commandInputParam = nullptr;
}

Command::~Command()
{
	delete[] commandInput;
}

const char* Command::getCommandInput() const
{
	return commandInput;
}

bool Command::isEmptyCommandInput() const
{
	return commandInput[0] == '\0';
}