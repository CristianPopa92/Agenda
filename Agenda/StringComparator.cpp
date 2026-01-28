#include "StringComparator.h"

bool StringComparator::isGreaterAlphabeticallyIgnoreCases(const char* firstInput,
	const char* secondInput, const TextConverter& textConverter) const
{
	int index = 0;
	while (firstInput[index] != '\0' && secondInput[index] != '\0')
	{
		char firstInputConvertedChar = textConverter.convertToUpperCase(firstInput[index]);
		char secondInputConvertedChar = textConverter.convertToUpperCase(secondInput[index]);

		if (firstInputConvertedChar != secondInputConvertedChar)
		{
			return firstInputConvertedChar > secondInputConvertedChar;
		}

		index++;
	}

	return firstInput[index] != '\0';
}

bool StringComparator::isEqualAlphabetically(const char* firstInput, const char* secondInput,
	const TextConverter& textConverter) const
{
	int index = 0;
	while (firstInput[index] != '\0' && secondInput[index] != '\0')
	{
		char firstInputConvertedChar = textConverter.convertToUpperCase(firstInput[index]);
		char secondInputConvertedChar = textConverter.convertToUpperCase(secondInput[index]);

		if (firstInputConvertedChar != secondInputConvertedChar)
		{
			return false;
		}
		index++;
	}
	return firstInput[index] == '\0' && secondInput[index] == '\0';
}