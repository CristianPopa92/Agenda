#pragma once

class CharacterValidator
{
public:
	bool isLowerCase(char letter) const;

	bool isNumericString(const char* text) const;

	bool isAllDigits(const char* text) const;

	bool isLetter(const char& character) const;

	bool isDigit(char digit) const;
};