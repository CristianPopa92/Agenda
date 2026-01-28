#pragma once
#include "IndividualAgenda.h"
#include "ConsoleNotificationPrinter.h"
#include "ConsoleContactPrinter.h"
#include "ConsoleIndividualAgendaContactsPrinter.h"
#include "MenuPrinter.h"
#include "ContactValidator.h"
#include "LineDiscarder.h"
#include "CommandValidator.h"

class IndividualAgendaController
{
	IndividualAgenda& individualAgenda;
	ConsoleNotificationPrinter& notification;
	const ConsoleContactPrinter& consoleContactPrinter;
	const ConsoleIndividualAgendaContactsPrinter& consoleIndividualAgendaContactsPrinter;
	MenuPrinter& menuPrinter;
	ContactValidator contactValidator;
	LineDiscarder lineDiscarder{};
	const TextConverter textConverter{};
	const TextInputFormatter textInputFormatter{};
	const StringComparator stringComparator{};
public:
	IndividualAgendaController(IndividualAgenda& agendaParam,
		ConsoleNotificationPrinter& notificationParam,
		ConsoleContactPrinter& consoleContactPrinterParam,
		ConsoleIndividualAgendaContactsPrinter& consoleIndividualAgendaContactsPrinterParam,
		MenuPrinter& menuPrinterParam);

	IndividualContact createContactFromInput();

	void addContactFromInput();

	void inputFirstName(IndividualContact& newContact);

	void inputSurname(IndividualContact& newContact);

	void inputUniqueMobileNumber(
		IndividualContact& newContact,
		int indexToExclude = -1);

	void inputLandlineNumber(IndividualContact& newContact);

	void inputEmailAddress(IndividualContact& newContact);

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
