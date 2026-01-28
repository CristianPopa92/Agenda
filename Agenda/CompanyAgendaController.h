#pragma once
#include "CompanyAgenda.h"
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "ConsoleCompanyAgendaContactsPrinter.h"
#include "MenuPrinter.h"
#include "ContactValidator.h"
#include "LineDiscarder.h"
#include "CommandValidator.h"

class CompanyAgendaController
{
	CompanyAgenda& companyAgenda;
	ConsoleNotificationPrinter& notification;
	const ConsoleContactPrinter& consoleContactPrinter;
	const ConsoleCompanyAgendaContactsPrinter& consoleCompanyAgendaContactsPrinter;
	MenuPrinter& menuPrinter;
	ContactValidator contactValidator;
	LineDiscarder lineDiscarder{};
	const TextConverter textConverter{};
	const TextInputFormatter textInputFormatter{};
	const StringComparator stringComparator{};
public:
	CompanyAgendaController(
		CompanyAgenda& companyAgendaParam,
		ConsoleNotificationPrinter& notificationParam,
		ConsoleContactPrinter& consoleContactPrinterParam,
		ConsoleCompanyAgendaContactsPrinter& consoleCompanyAgendaContactsPrinterParam,
		MenuPrinter& menuPrinterParam);

	CompanyContact createContactFromInput();

	void addContactFromInput();

	void inputCompanyName(CompanyContact& newContact);

	void inputUniqueMobileNumber(CompanyContact& newContact, int indexToExclude = -1);

	void inputLandlineNumber(CompanyContact& newContact);

	void inputEmailAddress(CompanyContact& newContact);

	// Contact Helpers
	void deleteContactFromInput(int contactIndex);

	void openContactWithIndex(int contactIndexToOpen);

	void runAllContactsCommandInput();

	void runOpenContactMenu(int contactIndex);

private:

	void handleFilterCommand(const char* commandInput, char& currentFilter) const;

	void handleOpenCommand(
		const char* commandInput,
		char& currentFilter,
		CommandValidator& commandValidator
	);

	int getActualContactIndex(int displayIndex, char currentFilter) const;

	bool handleBackCommand(char& currentFilter) const;
};