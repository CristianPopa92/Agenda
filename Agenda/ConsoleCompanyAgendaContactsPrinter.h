#pragma once
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "CompanyAgenda.h"

class ConsoleCompanyAgendaContactsPrinter
{
	const ConsoleNotificationPrinter& consoleNotificationPrinter{};
	const ConsoleContactPrinter& consoleContactPrinter{};
	CompanyAgenda& companyAgenda;
public:
	ConsoleCompanyAgendaContactsPrinter(
		CompanyAgenda& companyAgendaParam,
		const ConsoleNotificationPrinter& consoleNotificationPrinterParam,
		const ConsoleContactPrinter& consoleContactPrinterParam);

	void displayAllContacts() const;

	void displayContactsStartingWith(
		char filteringLetter,
		const TextConverter& textConverter) const;

	void displayAllContactsView(
		const char currentFilter,
		const TextConverter& textConverter) const;
};