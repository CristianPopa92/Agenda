#include <iostream>
#include "MenuPrinter.h"

void MenuPrinter::printMainMenu() const
{
	std::cout << "Enter a number [1-9] to select corresponding option, or 0 to\n"
		<< "exit: \n";
	std::cout << "--- Individual Contacts ---\n";
	std::cout << "[1] Add Individual Contact\n";
	std::cout << "[2] Search Individual Contacts\n";
	std::cout << "[3] List All Individual Contacts\n\n";

	std::cout << "--- Company Contacts ---\n";
	std::cout << "[4] Add Company Contact\n";
	std::cout << "[5] Search Company Contacts\n";
	std::cout << "[6] List All Company Contacts\n\n";

	std::cout << "--- Company Employee Contacts ---\n";
	std::cout << "[7] Add Company Employee Contact\n";
	std::cout << "[8] Search Company Employee Contacts\n";
	std::cout << "[9] List All Company Employee Contacts\n\n";

	std::cout << "--- General ---\n";
	std::cout << "[0] Save & Exit\n";
	std::cout << "\n===============================================================\n";
}

void MenuPrinter::printAllContactsMenu() const
{
	std::cout << "Type a letter [A-Z] to filter contacts by first name.\n";
	std::cout << "Contacts are numbered starting from 1.\n"
		<< "Type \"open <index>\" (e.g. open 5) to view contact details.\n";
	std::cout << "Type 0 (or 'B'/'b') to go back to the main menu.\n";
	std::cout << "\n===============================================================\n";
}

void MenuPrinter::printIndividualContactMenu() const
{
	std::cout << "Please input one of the options:\n";
	std::cout << "[1] Edit first name\n";
	std::cout << "[2] Edit surname\n";
	std::cout << "[3] Edit mobile number\n";
	std::cout << "[4] Edit landline number\n";
	std::cout << "[5] Edit email address\n";
	std::cout << "[6] Delete contact\n";
	std::cout << "[0] Return to all contacts\n";
	std::cout << "\n===============================================================\n";
}

void MenuPrinter::printCompanyContactMenu() const
{
	std::cout << "Please input one of the options:\n";
	std::cout << "[1] Edit company name\n";
	std::cout << "[2] Edit mobile number\n";
	std::cout << "[3] Edit landline number\n";
	std::cout << "[4] Edit email address\n";
	std::cout << "[5] Delete contact\n";
	std::cout << "[0] Return to all contacts\n";
	std::cout << "\n===============================================================\n";
}

void MenuPrinter::printCompanyEmployeeContactMenu() const
{
	std::cout << "Please input one of the options:\n";
	std::cout << "[1] Edit first name\n";
	std::cout << "[2] Edit surname\n";
	std::cout << "[3] Edit company name\n";
	std::cout << "[4] Edit mobile number\n";
	std::cout << "[5] Edit landline number\n";
	std::cout << "[6] Edit email address\n";
	std::cout << "[7] Edit job title\n";
	std::cout << "[8] Edit department name\n";
	std::cout << "[9] Delete contact\n";
	std::cout << "[0] Return to all contacts\n";
	std::cout << "\n===============================================================\n";
}
