#include <iostream>
#include "ConsoleCompanyEmployeeAgendaContactsPrinter.h"
#include "LetterHeadingPrinter.h"
#include "AgendaIndexPrinter.h"

ConsoleCompanyEmployeeAgendaContactsPrinter::ConsoleCompanyEmployeeAgendaContactsPrinter(
	CompanyEmployeeAgenda& companyEmployeeAgendaParam,
	const ConsoleNotificationPrinter& consoleNotificationPrinterParam,
	const ConsoleContactPrinter& consoleContactPrinterParam) :
	companyEmployeeAgenda{ companyEmployeeAgendaParam },
	consoleNotificationPrinter{ consoleNotificationPrinterParam },
	consoleContactPrinter{ consoleContactPrinterParam }
{
}

void ConsoleCompanyEmployeeAgendaContactsPrinter::displayAllContacts() const
{
	int agendaIndex = 1;
	char contactLowercaseFirstLetter = 'a';
	char contactUppercaseFirstLetter = 'A';
	bool headingWasDisplayed = false;

	while (contactLowercaseFirstLetter <= 'z' && contactUppercaseFirstLetter <= 'Z')
	{
		for (int i = 0; i < companyEmployeeAgenda.getContactCount(); i++)
		{
			if (companyEmployeeAgenda.getContactAtIndex(i).getFirstName()[0] == contactLowercaseFirstLetter ||
				companyEmployeeAgenda.getContactAtIndex(i).getFirstName()[0] == contactUppercaseFirstLetter)
			{
				LetterHeadingPrinter letterHeadingPrinter;
				letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, contactUppercaseFirstLetter);
				AgendaIndexPrinter agendaIndexPrinter;
				agendaIndexPrinter.displayIndex(agendaIndex, companyEmployeeAgenda.getContactCount());
				consoleContactPrinter.displayIndividualContactFullName(companyEmployeeAgenda.getContactAtIndex(i));
				std::cout << '\n';
				agendaIndex++;
			}
		}
		contactLowercaseFirstLetter++;
		contactUppercaseFirstLetter++;
		headingWasDisplayed = false;
	}
}

void ConsoleCompanyEmployeeAgendaContactsPrinter::displayContactsStartingWith(
	char filteringLetter,
	const TextConverter& textConverter) const
{
	unsigned int matches = 0;
	int displayIndexCounter = 1;
	bool headingWasDisplayed = false;

	filteringLetter = textConverter.convertToUpperCase(filteringLetter);
	std::cout << '\n';
	LetterHeadingPrinter letterHeadingPrinter;
	letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, filteringLetter);

	for (unsigned int i = 0; i < companyEmployeeAgenda.getContactCount(); i++)
	{
		char firstLetterOfFirstName =
			textConverter.convertToUpperCase(
				companyEmployeeAgenda.getContactAtIndex(i).getFirstName()[0]);
		if (firstLetterOfFirstName == filteringLetter)
		{
			AgendaIndexPrinter agendaIndexPrinter;
			agendaIndexPrinter.displayIndex(
				displayIndexCounter,
				companyEmployeeAgenda.getContactCount());
			consoleContactPrinter.displayIndividualContactFullName(
				companyEmployeeAgenda.getContactAtIndex(i));
			std::cout << '\n';
			matches++;
			displayIndexCounter++;
		}
	}
	if (matches == 0)
	{
		consoleNotificationPrinter.warnNoContactsStartingWith(filteringLetter);
	}
}

void ConsoleCompanyEmployeeAgendaContactsPrinter::displayAllContactsView(
	const char currentFilter,
	const TextConverter& textConverter) const
{
	if (currentFilter == '\0')
	{
		displayAllContacts();
	}
	else
	{
		displayContactsStartingWith(currentFilter, textConverter);
	}
}