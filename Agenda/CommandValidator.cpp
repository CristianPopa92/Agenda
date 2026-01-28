#include <iostream>
#include "CommandValidator.h"

bool CommandValidator::isValidDigitCommand(const Command& commandParam) const
{
	const char* command = commandParam.getCommandInput();
	return std::strlen(command) == 1 && characterValidator.isDigit(command[0]);
}

bool CommandValidator::isSingleLetterCommand(const Command& commandParam) const
{
	const char* command = commandParam.getCommandInput();
	return std::strlen(command) == 1 && characterValidator.isLetter(command[0]);
}

bool CommandValidator::isOpenCommand(const Command& commandParam) const
{
	const char* command = commandParam.getCommandInput();
	short lengthOfOpenCommand = 4;
	char firstFourCharacters[5] = { 0 };
	for (short i = 0; i < lengthOfOpenCommand; i++)
	{
		firstFourCharacters[i] = command[i];
	}
	firstFourCharacters[lengthOfOpenCommand] = '\0';

	return std::strcmp(firstFourCharacters, "Open") == 0 ||
		std::strcmp(firstFourCharacters, "open") == 0;
}

bool CommandValidator::isBackCommand(const Command& commandParam) const
{
	const char* command = commandParam.getCommandInput();
	char upperCommand[21] = { 0 };
	strcpy_s(upperCommand, 21, command);
	textConverter.convertInputToUpperCase(upperCommand);
	return std::strcmp(upperCommand, "B") == 0 || command[0] == '0';
}

bool CommandValidator::isValidContactIndex(const char* contactIndexToOpen, int contactCount) const
{
	if (!characterValidator.isNumericString(contactIndexToOpen))
	{
		return false;
	}
	int indexToCheck = textConverter.charArrayToInt(contactIndexToOpen);
	return indexValidator.isExistingIndex(indexToCheck, contactCount);
}