#include <iostream>
#include "CompanyAgendaController.h"
#include "CommandReader.h"
#include "Globals.h"

CompanyAgendaController::CompanyAgendaController(
	CompanyAgenda& companyAgendaParam,
	ConsoleNotificationPrinter& notificationParam,
	ConsoleContactPrinter& consoleContactPrinterParam,
	ConsoleCompanyAgendaContactsPrinter& consoleCompanyAgendaContactsPrinterParam,
	MenuPrinter& menuPrinterParam) :
	companyAgenda{ companyAgendaParam },
	notification{ notificationParam },
	consoleContactPrinter{ consoleContactPrinterParam },
	consoleCompanyAgendaContactsPrinter{ consoleCompanyAgendaContactsPrinterParam },
	menuPrinter{ menuPrinterParam },
	contactValidator{ notificationParam }
{
}

CompanyContact CompanyAgendaController::createContactFromInput()
{
	CompanyContact newContact;
	inputCompanyName(newContact);
	inputUniqueMobileNumber(newContact);
	inputLandlineNumber(newContact);
	inputEmailAddress(newContact);
	return newContact;
}

void CompanyAgendaController::addContactFromInput()
{
	notification.displayTopHeader("Adding New Company Contact");
	const CompanyContact newContact = createContactFromInput();

	if (!companyAgenda.addContact(newContact))
	{
		std::cout << "Agenda is full. You cannot add new "
			<< "company contacts unless you remove some of them." << std::endl;
		return;
	}

	companyAgenda.sortAlphabeticallyByCompanyName(stringComparator, textConverter);
	notification.displayHeader("New Contact Added");
	consoleContactPrinter.displayNewCompanyContactInformation(newContact);
}

void CompanyAgendaController::inputCompanyName(CompanyContact& newContact)
{
	char companyNamePrompt[] = "Company name: ";
	char companyName[41] = { 0 };
	contactValidator.validateNameEntry(companyName, companyNamePrompt, false);
	newContact.setCompanyName(companyName);
}

void CompanyAgendaController::inputUniqueMobileNumber(
	CompanyContact& newContact, 
	int indexToExclude)
{
	do
	{
		char mobileNumberPrompt[] = "Mobile Number: ";
		char mobileNumber[21] = { 0 };
		contactValidator.validateNumberEntry(mobileNumber, mobileNumberPrompt, true);

		if (companyAgenda.isUniqueMobileNumber(mobileNumber, indexToExclude))
		{
			newContact.setMobileNumber(mobileNumber);
			break;
		}

		notification.warnMobileNumberAlreadyExists();

	} while (true);
}

void CompanyAgendaController::inputLandlineNumber(CompanyContact& newContact)
{
	char landlineNumberPrompt[] = "Landline Number: ";
	char landlineNumber[21] = { 0 };
	contactValidator.validateNumberEntry(landlineNumber, landlineNumberPrompt, false);
	newContact.setLandlineNumber(landlineNumber);
}

void CompanyAgendaController::inputEmailAddress(CompanyContact& newContact)
{
	char emailAddressPrompt[] = "Email Address: ";
	char emailAddress[101] = { 0 };
	contactValidator.validateEmailEntry(emailAddress, emailAddressPrompt, false);
	newContact.setEmailAddress(emailAddress);
}

// Contact Helpers
void CompanyAgendaController::deleteContactFromInput(int contactIndex)
{
	std::cout << "Are you sure that you want to delete this contact?" << std::endl;
	consoleContactPrinter.displayCompanyContactSummary(companyAgenda.getContactAtIndex(contactIndex));
	std::cout << '\n';

	std::cout << "Type Y to confirm, or N to cancel" << std::endl;
	char confirmation = -1;

	do
	{
		std::cin >> confirmation;
		lineDiscarder.discardLine();
		if (confirmation == 'Y' || confirmation == 'y')
		{
			companyAgenda.deleteContactAtIndex(contactIndex);
			std::cout << "Contact was deleted successfully." << std::endl;
			break;
		}
		else if (confirmation == 'N' || confirmation == 'n')
		{
			std::cout << "Contact deletion cancelled." << std::endl;
			break;
		}
		else
		{
			std::cout << "Invalid input. Please type Y to confirm, or N to cancel."
				<< std::endl;
		}
	} while (true);
}

void CompanyAgendaController::openContactWithIndex(int contactIndexToOpen)
{
	if (!companyAgenda.isValidAlphabeticalIndex(contactIndexToOpen))
	{
		std::cout << "Invalid contact index. Cannot open contact." << std::endl;
		return;
	}
	const CompanyContact& contactToOpen = companyAgenda.getContactWithAlphabeticalIndex(contactIndexToOpen);
	consoleContactPrinter.displayCompanyContactDetails(contactToOpen);
	runOpenContactMenu(contactIndexToOpen - 1);
}

void CompanyAgendaController::runAllContactsCommandInput()
{
	const CommandReader commandReader;
	CommandValidator commandValidator;

	const char NO_FILTER = '\0';
	char currentFilter = NO_FILTER;

	do
	{
		notification.displayTopHeader("All Company Contacts");
		consoleCompanyAgendaContactsPrinter.displayAllContactsView(currentFilter, textConverter);
		notification.displayHeader("All Company Contacts Menu");
		menuPrinter.printAllContactsMenu();

		std::cout << "> ";
		Command command = commandReader.readCommandInput();
		char commandInput[21] = { 0 };
		strcpy_s(commandInput, 21, command.getCommandInput());


		if (!command.isEmptyCommandInput())
		{
			textInputFormatter.trimInputSpaces(commandInput);

			if (commandValidator.isSingleLetterCommand(command))
			{
				handleFilterCommand(commandInput, currentFilter);
			}
			else if (commandValidator.isOpenCommand(command))
			{

				handleOpenCommand(commandInput, currentFilter, commandValidator);
			}
			else if (commandValidator.isBackCommand(command))
			{
				if (handleBackCommand(currentFilter))
				{
					break;
				}
			}
			else
			{
				notification.warnInvalidCommand(commandInput);
			}
		}

	} while (true);
}

void CompanyAgendaController::runOpenContactMenu(int contactIndex)
{

	const CommandReader commandReader;

	do {
		menuPrinter.printCompanyContactMenu();
		Command command = commandReader.readValidDigitCommand();
		short option = textConverter.charToDigit(command.getCommandInput()[0]);

		switch (option)
		{
		case 1:
			inputCompanyName(companyAgenda.getContactAtIndex(contactIndex));
			break;

		case 2:
			inputUniqueMobileNumber(companyAgenda.getContactAtIndex(contactIndex), contactIndex);
			break;

		case 3:
			inputLandlineNumber(companyAgenda.getContactAtIndex(contactIndex));
			break;

		case 4:
			inputEmailAddress(companyAgenda.getContactAtIndex(contactIndex));
			break;

		case 5:
			deleteContactFromInput(contactIndex);
			return;

		case 0:
			return;

		default:
			std::cout << "Invalid option. Please try again.";
		}
	} while (true);
}

void CompanyAgendaController::handleFilterCommand(const char* commandInput, char& currentFilter) const
{
	currentFilter = commandInput[0];
}

void CompanyAgendaController::handleOpenCommand(
	const char* commandInput,
	char& currentFilter,
	CommandValidator& commandValidator
)
{
	char* contactIndexToOpen =
		new char[GLOBAL_CONSTANT_CONFIG.MAX_COMMAND_INPUT_LENGTH] {0};
	strncpy_s(contactIndexToOpen, GLOBAL_CONSTANT_CONFIG.MAX_COMMAND_INPUT_LENGTH,
		commandInput + 4, GLOBAL_CONSTANT_CONFIG.MAX_COMMAND_INPUT_LENGTH - 4);
	textInputFormatter.trimInputSpaces(contactIndexToOpen);

	if (commandValidator.isValidContactIndex(contactIndexToOpen, companyAgenda.getContactCount()))
	{
		int displayIndex = textConverter.charArrayToInt(contactIndexToOpen);
		int actualIndex = getActualContactIndex(displayIndex, currentFilter);

		if (actualIndex != -1)
		{
			openContactWithIndex(actualIndex + 1);
			currentFilter = '\0';
		}
		else
		{
			std::cout << "Invalid contact index." << std::endl;
		}
	}
	delete[] contactIndexToOpen;
}

int CompanyAgendaController::getActualContactIndex(int displayIndex, char currentFilter) const
{
	if (currentFilter != '\0')
	{
		return companyAgenda.getArrayIndexFromFilteredIndex(
			displayIndex,
			currentFilter,
			textConverter);
	}
	else
	{
		return displayIndex - 1;
	}
}

bool CompanyAgendaController::handleBackCommand(char& currentFilter) const
{
	if (currentFilter != '\0')
	{
		currentFilter = '\0';
		return false;
	}
	else
	{
		return true;
	}
}