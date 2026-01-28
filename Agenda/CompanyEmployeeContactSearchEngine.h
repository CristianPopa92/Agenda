#pragma once
#include "TextInputReader.h"
#include "CompanyEmployeeAgenda.h"
#include "ConsoleContactPrinter.h"

class CompanyEmployeeContactSearchEngine
{
	TextInputReader textInputReader;
public:
	void searchContact(
		const CompanyEmployeeAgenda& companyEmployeeAgenda,
		const TextConverter& textConverter,
		const ConsoleContactPrinter& consoleContactPrinter) const;
};