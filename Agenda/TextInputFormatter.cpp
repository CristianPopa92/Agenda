#include <iostream>
#include "TextInputFormatter.h"

void TextInputFormatter::trimInputStartingSpaces(char* textInput) const
{
	short startingSpacesCount = 0;
	short initialTextInputSize = std::strlen(textInput);
	if (initialTextInputSize == 0)
	{
		return;
	}
	while (textInput[startingSpacesCount] == ' ')
	{
		startingSpacesCount++;
	}
	if (startingSpacesCount == 0)
	{
		return;
	}

	short i = 0;
	while (textInput[startingSpacesCount + i] != '\0')
	{
		textInput[i] = textInput[startingSpacesCount + i];
		i++;
	}
	textInput[i] = '\0';
}

void TextInputFormatter::trimInputEndingSpaces(char* textInput) const
{

	short initialTextInputSize = std::strlen(textInput);
	if (initialTextInputSize == 0)
	{
		return;
	}
	short index = initialTextInputSize - 1;
	while (index >= 0 && textInput[index] == ' ')
	{
		index--;
	}
	short endSpacesCount = initialTextInputSize - index - 1;
	if (endSpacesCount == 0)
	{
		return;
	}

	textInput[index + 1] = '\0';
}

void TextInputFormatter::trimInputSpaces(char* textInput) const
{
	trimInputStartingSpaces(textInput);
	trimInputEndingSpaces(textInput);
}