#pragma once
#include "CharacterValidator.h"

class TextConverter
{
	const CharacterValidator characterValidator{};
public:

	short charToDigit(char character) const;

	unsigned int charArrayToInt(const char* charArray) const;

	char convertToUpperCase(const char letter) const;

	char* convertInputToUpperCase(char* input) const;
};