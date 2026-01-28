#pragma once
#include "TextInputReader.h"
#include "IndividualAgenda.h"
#include "ConsoleContactPrinter.h"

class IndividualContactSearchEngine
{
	TextInputReader textInputReader;
public:
	void searchContact(
		const IndividualAgenda& individualAgenda,
		const TextConverter& textConverter,
		const ConsoleContactPrinter& consoleContactPrinter) const;
};