#pragma once
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "IndividualAgenda.h"

class ConsoleIndividualAgendaContactsPrinter
{
	const ConsoleNotificationPrinter& consoleNotificationPrinter{};
	const ConsoleContactPrinter& consoleContactPrinter{};
	IndividualAgenda& individualAgenda;
public:
	ConsoleIndividualAgendaContactsPrinter(
		IndividualAgenda& individualAgendaParam,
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