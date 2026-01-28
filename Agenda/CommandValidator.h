#pragma once
#include "CharacterValidator.h"
#include "IndexValidator.h"
#include "TextConverter.h"
#include "Command.h"

class CommandValidator
{
	const CharacterValidator characterValidator{};
	const IndexValidator indexValidator{};
	TextConverter textConverter;
public:
	bool isValidDigitCommand(const Command& commandParam) const;

	bool isSingleLetterCommand(const Command& commandParam) const;

	bool isOpenCommand(const Command& commandParam) const;

	bool isBackCommand(const Command& commandParam) const;

	bool isValidContactIndex(
		const char* contactIndexToOpen, 
		int contactCount) const;
};