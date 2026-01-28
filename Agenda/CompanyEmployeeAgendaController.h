#pragma once
#include "CompanyEmployeeAgenda.h"
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "ConsoleCompanyEmployeeAgendaContactsPrinter.h"
#include "MenuPrinter.h"
#include "ContactValidator.h"
#include "LineDiscarder.h"
#include "CommandValidator.h"

class CompanyEmployeeAgendaController
{
	CompanyEmployeeAgenda& companyEmployeeAgenda;
	ConsoleNotificationPrinter& notification;
	const ConsoleContactPrinter& consoleContactPrinter;
	const ConsoleCompanyEmployeeAgendaContactsPrinter&
		consoleCompanyEmployeeAgendaContactsPrinter;
	MenuPrinter& menuPrinter;
	ContactValidator contactValidator;
	LineDiscarder lineDiscarder{};
	const TextConverter textConverter{};
	const TextInputFormatter textInputFormatter{};
	const StringComparator stringComparator{};
public:
	CompanyEmployeeAgendaController(
		CompanyEmployeeAgenda& companyEmployeeAgendaParam,
		ConsoleNotificationPrinter& notificationParam,
		ConsoleContactPrinter& consoleContactPrinterParam,
		ConsoleCompanyEmployeeAgendaContactsPrinter& consoleCompanyEmployeeAgendaContactsPrinterParam,
		MenuPrinter& menuPrinterParam);

	CompanyEmployeeContact createContactFromInput();

	void addContactFromInput();

	void inputFirstName(CompanyEmployeeContact& newContact);

	void inputSurname(CompanyEmployeeContact& newContact);

	void inputCompanyName(CompanyEmployeeContact& newContact);

	void inputUniqueMobileNumber(
		CompanyEmployeeContact& newContact,
		int indexToExclude = -1);

	void inputLandlineNumber(CompanyEmployeeContact& newContact);

	void inputEmailAddress(CompanyEmployeeContact& newContact);

	void inputJobTitle(CompanyEmployeeContact& newContact);

	void inputDepartmentName(CompanyEmployeeContact& newContact);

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