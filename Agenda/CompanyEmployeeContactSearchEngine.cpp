#include <iostream>
#include "CompanyEmployeeContactSearchEngine.h"
#include "Globals.h"

void CompanyEmployeeContactSearchEngine::searchContact(
	const CompanyEmployeeAgenda& companyEmployeeAgenda,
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

	for (unsigned int i = 0;i < companyEmployeeAgenda.getContactCount();i++)
	{
		if (companyEmployeeAgenda.getContacts()[i].containsTextInIndividualContactProperties(searchFieldContent, true, textConverter))
		{
			consoleContactPrinter.displayIndividualContactSummary(companyEmployeeAgenda.getContacts()[i]); std::cout << '\n';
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