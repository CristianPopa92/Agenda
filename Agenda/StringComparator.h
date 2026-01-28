#pragma once
#include "TextConverter.h"

class StringComparator
{
public:
	bool isGreaterAlphabeticallyIgnoreCases(const char* firstInput,
		const char* secondInput, const TextConverter& textConverter) const;

	bool isEqualAlphabetically(const char* firstInput, const char* secondInput,
		const TextConverter& textConverter) const;
};