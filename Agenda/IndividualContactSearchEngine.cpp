#include <iostream>
#include "IndividualContactSearchEngine.h"
#include "Globals.h"

void IndividualContactSearchEngine::searchContact(
	const IndividualAgenda& individualAgenda,
	const TextConverter& textConverter,
	const ConsoleContactPrinter& consoleContactPrinter) const
{
	char* searchFieldContent =
		new char[GLOBAL_CONSTANT_CONFIG.MAX_SEARCH_FIELD_INPUT_LENGTH];
	std::cout << "Search contact by first name, surname, mobile or landline\n"
		<< "in full : " << std::endl;
	textInputReader.readTextInput(
		searchFieldContent,
		GLOBAL_CONSTANT_CONFIG.MAX_SEARCH_FIELD_INPUT_LENGTH);
	std::cout << "Search Results:" << std::endl; std::cout << '\n';
	bool found = false;

	for (unsigned int i = 0;i < individualAgenda.getContactCount();i++)
	{
		if (individualAgenda.getContacts()[i].containsTextInIndividualContactProperties(searchFieldContent, true, textConverter))
		{
			consoleContactPrinter.displayIndividualContactSummary(individualAgenda.getContacts()[i]); std::cout << '\n';
			found = true;
		}
	}

	if (found == false)
	{
		std::cout << "Contact does not exist\n";
	}

	delete[] searchFieldContent;
	searchFieldContent = nullptr;
}