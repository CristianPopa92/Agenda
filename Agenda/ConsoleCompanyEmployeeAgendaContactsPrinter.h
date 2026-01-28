#pragma once
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "CompanyEmployeeAgenda.h"

class ConsoleCompanyEmployeeAgendaContactsPrinter
{
	const ConsoleNotificationPrinter& consoleNotificationPrinter{};
	const ConsoleContactPrinter& consoleContactPrinter{};
	CompanyEmployeeAgenda& companyEmployeeAgenda;
public:
	ConsoleCompanyEmployeeAgendaContactsPrinter(
		CompanyEmployeeAgenda& companyEmployeeAgendaParam,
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