#include <iostream>
#include "ConsoleIndividualAgendaContactsPrinter.h"
#include "LetterHeadingPrinter.h"
#include "AgendaIndexPrinter.h"

ConsoleIndividualAgendaContactsPrinter::ConsoleIndividualAgendaContactsPrinter(
	IndividualAgenda& individualAgendaParam,
	const ConsoleNotificationPrinter& consoleNotificationPrinterParam,
	const ConsoleContactPrinter& consoleContactPrinterParam) :
	individualAgenda{ individualAgendaParam },
	consoleNotificationPrinter{ consoleNotificationPrinterParam },
	consoleContactPrinter{ consoleContactPrinterParam }
{
}

void ConsoleIndividualAgendaContactsPrinter::displayAllContacts() const
{
	int agendaIndex = 1;
	char contactLowercaseFirstLetter = 'a';
	char contactUppercaseFirstLetter = 'A';
	bool headingWasDisplayed = false;

	while (contactLowercaseFirstLetter <= 'z' && contactUppercaseFirstLetter <= 'Z')
	{
		for (int i = 0; i < individualAgenda.getContactCount(); i++)
		{
			if (individualAgenda.getContactAtIndex(i).getFirstName()[0] == contactLowercaseFirstLetter ||
				individualAgenda.getContactAtIndex(i).getFirstName()[0] == contactUppercaseFirstLetter)
			{
				LetterHeadingPrinter letterHeadingPrinter;
				letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, contactUppercaseFirstLetter);
				AgendaIndexPrinter agendaIndexPrinter;
				agendaIndexPrinter.displayIndex(agendaIndex, individualAgenda.getContactCount());
				consoleContactPrinter.displayIndividualContactFullName(individualAgenda.getContactAtIndex(i));
				std::cout << '\n';
				agendaIndex++;
			}
		}
		contactLowercaseFirstLetter++;
		contactUppercaseFirstLetter++;
		headingWasDisplayed = false;
	}
}

void ConsoleIndividualAgendaContactsPrinter::displayContactsStartingWith(char filteringLetter, const TextConverter& textConverter) const
{
	unsigned int matches = 0;
	int displayIndexCounter = 1;
	bool headingWasDisplayed = false;

	filteringLetter = textConverter.convertToUpperCase(filteringLetter);
	std::cout << '\n';
	LetterHeadingPrinter letterHeadingPrinter;
	letterHeadingPrinter.displayLetterHeading(headingWasDisplayed, filteringLetter);

	for (unsigned int i = 0; i < individualAgenda.getContactCount(); i++)
	{
		char firstLetterOfFirstName =
			textConverter.convertToUpperCase(individualAgenda.getContactAtIndex(i).getFirstName()[0]);
		if (firstLetterOfFirstName == filteringLetter)
		{
			AgendaIndexPrinter agendaIndexPrinter;
			agendaIndexPrinter.displayIndex(displayIndexCounter, individualAgenda.getContactCount());
			consoleContactPrinter.displayIndividualContactFullName(individualAgenda.getContactAtIndex(i));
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

void ConsoleIndividualAgendaContactsPrinter::displayAllContactsView(const char currentFilter, const TextConverter& textConverter) const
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