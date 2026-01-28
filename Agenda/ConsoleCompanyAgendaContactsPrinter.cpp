#include <iostream>
#include "ConsoleCompanyAgendaContactsPrinter.h"
#include "LetterHeadingPrinter.h"
#include "AgendaIndexPrinter.h"

ConsoleCompanyAgendaContactsPrinter::ConsoleCompanyAgendaContactsPrinter(
	CompanyAgenda& companyAgendaParam,
	const ConsoleNotificationPrinter& consoleNotificationPrinterParam,
	const ConsoleContactPrinter& consoleContactPrinterParam) :
	companyAgenda{ companyAgendaParam },
	consoleNotificationPrinter{ consoleNotificationPrinterParam },
	consoleContactPrinter{ consoleContactPrinterParam }
{
}

void ConsoleCompanyAgendaContactsPrinter::displayAllContacts() const
{
	int agendaIndex = 1;
	char contactLowercaseFirstLetter = 'a';
	char contactUppercaseFirstLetter = 'A';
	bool headingWasDisplayed = false;

	while (contactLowercaseFirstLetter <= 'z' && contactUppercaseFirstLetter <= 'Z')
	{
		for (int i = 0; i < companyAgenda.getContactCount(); i++)
		{
			if (companyAgenda.getContactAtIndex(i).getCompanyName()[0] == contactLowercaseFirstLetter ||
				companyAgenda.getContactAtIndex(i).getCompanyName()[0] == contactUppercaseFirstLetter)
			{
				LetterHeadingPrinter letterHeadingPrinter;
				letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, contactUppercaseFirstLetter);
				AgendaIndexPrinter agendaIndexPrinter;
				agendaIndexPrinter.displayIndex(agendaIndex, companyAgenda.getContactCount());
				consoleContactPrinter.displayCompanyName(companyAgenda.getContactAtIndex(i));
				std::cout << '\n';
				agendaIndex++;
			}
		}
		contactLowercaseFirstLetter++;
		contactUppercaseFirstLetter++;
		headingWasDisplayed = false;
	}
}

void ConsoleCompanyAgendaContactsPrinter::displayContactsStartingWith(char filteringLetter, const TextConverter& textConverter) const
{
	unsigned int matches = 0;
	int displayIndexCounter = 1;
	bool headingWasDisplayed = false;

	filteringLetter = textConverter.convertToUpperCase(filteringLetter);
	std::cout << '\n';
	LetterHeadingPrinter letterHeadingPrinter;
	letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, filteringLetter);

	for (unsigned int i = 0; i < companyAgenda.getContactCount(); i++)
	{
		char firstLetterOfCompanyName =
			textConverter.convertToUpperCase(companyAgenda.getContactAtIndex(i).getCompanyName()[0]);
		if (firstLetterOfCompanyName == filteringLetter)
		{
			AgendaIndexPrinter agendaIndexPrinter;
			agendaIndexPrinter.displayIndex(displayIndexCounter, companyAgenda.getContactCount());
			consoleContactPrinter.displayCompanyName(companyAgenda.getContactAtIndex(i));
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

void ConsoleCompanyAgendaContactsPrinter::displayAllContactsView(const char currentFilter, const TextConverter& textConverter) const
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