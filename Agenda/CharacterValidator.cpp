#include "CharacterValidator.h"

bool CharacterValidator::isLowerCase(char letter) const
{
	return letter >= 'a' && letter <= 'z';
}

bool CharacterValidator::isNumericString(const char* text) const
{
	if (text == nullptr || text[0] == '\0')
	{
		return false;
	}

	return isAllDigits(text);
}

bool CharacterValidator::isAllDigits(const char* text) const
{
	for (short i = 0; text[i] != '\0'; i++)
	{
		if (!isDigit(text[i]))
		{
			return false;
		}
	}
	return true;
}

bool CharacterValidator::isLetter(const char& character) const
{
	return (character >= 'A' && character <= 'Z') ||
		(character >= 'a' && character <= 'z');
}

bool CharacterValidator::isDigit(char digit) const
{
	return digit >= '0' && digit <= '9';
}
