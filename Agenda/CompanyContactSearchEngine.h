#pragma once
#include "TextInputReader.h"
#include "CompanyAgenda.h"
#include "ConsoleContactPrinter.h"

class CompanyContactSearchEngine
{
	TextInputReader textInputReader;
public:
	void searchContact(
		const CompanyAgenda& companyAgenda,
		const TextConverter& textConverter,
		const ConsoleContactPrinter& consoleContactPrinter) const;
};