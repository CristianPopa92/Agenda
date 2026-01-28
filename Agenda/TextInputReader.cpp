#include <iostream>
#include "TextInputReader.h"

bool TextInputReader::readTextInput(char* textInput, short maxLength) const
{
	char character = 0;
	short index = 0;

	do
	{
		std::cin.get(character);

		if (character == '\n')
		{
			break;
		}

		if (index < maxLength - 1)
		{
			textInput[index] = character;
			index++;
		}
		else
		{
			lineDiscarder.discardLine();
			textInput[0] = '\0';
			return true;
		}

	} while (character != '\n');

	textInput[index] = '\0';
	return false;
}
