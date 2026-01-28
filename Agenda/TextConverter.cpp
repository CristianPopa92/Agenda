#include <iostream>
#include "TextConverter.h"

short TextConverter::charToDigit(char character) const
{
	return character - '0';
}

unsigned int TextConverter::charArrayToInt(const char* charArray) const
{
	unsigned int integer = 0;
	unsigned short length = std::strlen(charArray);
	for (unsigned short i = 0; i < length; i++)
	{
		integer = integer * 10 + charToDigit(charArray[i]);
	}
	return integer;
}

char TextConverter::convertToUpperCase(const char letter) const

{
	if (characterValidator.isLetter(letter) &&
		characterValidator.isLowerCase(letter))
	{
		return letter - 32;
	}
	return letter;
}

char* TextConverter::convertInputToUpperCase(char* input) const
{
	for (short i = 0; input[i] != '\0'; i++)
	{
		input[i] = convertToUpperCase(input[i]);
	}
	return input;
}
