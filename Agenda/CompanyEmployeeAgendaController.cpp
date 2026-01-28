#include <iostream>
#include "CompanyEmployeeAgendaController.h"
#include "CommandReader.h"
#include "Globals.h"

CompanyEmployeeAgendaController::CompanyEmployeeAgendaController(
	CompanyEmployeeAgenda& companyEmployeeAgendaParam,
	ConsoleNotificationPrinter& notificationParam,
	ConsoleContactPrinter& consoleContactPrinterParam,
	ConsoleCompanyEmployeeAgendaContactsPrinter& consoleCompanyEmployeeAgendaContactsPrinterParam,
	MenuPrinter& menuPrinterParam) :
	companyEmployeeAgenda{ companyEmployeeAgendaParam },
	notification{ notificationParam },
	consoleContactPrinter{ consoleContactPrinterParam },
	consoleCompanyEmployeeAgendaContactsPrinter{ consoleCompanyEmployeeAgendaContactsPrinterParam },
	menuPrinter{ menuPrinterParam },
	contactValidator{ notificationParam }
{
}

CompanyEmployeeContact CompanyEmployeeAgendaController::createContactFromInput()
{
	CompanyEmployeeContact newContact;
	inputFirstName(newContact);
	inputSurname(newContact);
	inputCompanyName(newContact);
	inputUniqueMobileNumber(newContact);
	inputLandlineNumber(newContact);
	inputEmailAddress(newContact);
	inputJobTitle(newContact);
	inputDepartmentName(newContact);
	return newContact;
}

void CompanyEmployeeAgendaController::addContactFromInput()
{
	notification.displayTopHeader("Adding New Contact");
	const CompanyEmployeeContact newContact = createContactFromInput();

	if (!companyEmployeeAgenda.addContact(newContact))
	{
		std::cout << "Agenda is full. You cannot add new "
			<< "inidividual contacts unless you remove some of them." << std::endl;
		return;
	}

	companyEmployeeAgenda.sortAlphabeticallyByFullName(stringComparator, textConverter);
	notification.displayHeader("New Individual Contact Added");
	consoleContactPrinter.displayNewIndividualContactInformation(newContact);
}

void CompanyEmployeeAgendaController::inputFirstName(CompanyEmployeeContact& newContact)
{
	char firstNamePrompt[] = "First name: ";
	char firstName[41] = { 0 };
	contactValidator.validateNameEntry(firstName, firstNamePrompt, false);
	newContact.setFirstName(firstName);
}

void CompanyEmployeeAgendaController::inputSurname(CompanyEmployeeContact& newContact)
{
	char surnamePrompt[] = "Surname: ";
	char surname[41] = { 0 };
	contactValidator.validateNameEntry(surname, surnamePrompt, false);
	newContact.setSurname(surname);
}

void CompanyEmployeeAgendaController::inputCompanyName(CompanyEmployeeContact& newContact)
{
	char companyNamePrompt[] = "Company name: ";
	char companyName[41] = { 0 };
	contactValidator.validateNameEntry(companyName, companyNamePrompt, false);
	newContact.setCompanyName(companyName);
}

void CompanyEmployeeAgendaController::inputUniqueMobileNumber(
	CompanyEmployeeContact& newContact, 
	int indexToExclude)
{
	do
	{
		char mobileNumberPrompt[] = "Mobile Number: ";
		char mobileNumber[21] = { 0 };
		contactValidator.validateNumberEntry(mobileNumber, mobileNumberPrompt, true);

		if (companyEmployeeAgenda.isUniqueMobileNumber(mobileNumber, indexToExclude))
		{
			newContact.setMobileNumber(mobileNumber);
			break;
		}

		notification.warnMobileNumberAlreadyExists();

	} while (true);
}

void CompanyEmployeeAgendaController::inputLandlineNumber(CompanyEmployeeContact& newContact)
{
	char landlineNumberPrompt[] = "Landline Number: ";
	char landlineNumber[21] = { 0 };
	contactValidator.validateNumberEntry(landlineNumber, landlineNumberPrompt, false);
	newContact.setLandlineNumber(landlineNumber);
}

void CompanyEmployeeAgendaController::inputEmailAddress(CompanyEmployeeContact& newContact)
{
	char emailAddressPrompt[] = "Email Address: ";
	char emailAddress[101] = { 0 };
	contactValidator.validateEmailEntry(emailAddress, emailAddressPrompt, false);
	newContact.setEmailAddress(emailAddress);
}

void CompanyEmployeeAgendaController::inputJobTitle(CompanyEmployeeContact& newContact)
{
	char jobTitlePrompt[] = "Job Title: ";
	char jobTitle[81] = { 0 };
	contactValidator.validateJobTitleEntry(jobTitle, jobTitlePrompt, false);
	newContact.setJobTitle(jobTitle);
}

void CompanyEmployeeAgendaController::inputDepartmentName(CompanyEmployeeContact& newContact)
{
	char departmentNamePrompt[] = "Department: ";
	char departmentName[81] = { 0 };
	contactValidator.validateDepartmentNameEntry(departmentName, departmentNamePrompt, false);
	newContact.setDepartmentName(departmentName);
}

// Contact Helpers
void CompanyEmployeeAgendaController::deleteContactFromInput(int contactIndex)
{
	std::cout << "Are you sure that you want to delete this contact?" << std::endl;
	consoleContactPrinter.displayCompanyEmployeeContactSummary(
		companyEmployeeAgenda.getContactAtIndex(contactIndex));
	std::cout << '\n';

	std::cout << "Type Y to confirm, or N to cancel" << std::endl;
	char confirmation = -1;

	do
	{
		std::cin >> confirmation;
		lineDiscarder.discardLine();
		if (confirmation == 'Y' || confirmation == 'y')
		{
			companyEmployeeAgenda.deleteContactAtIndex(contactIndex);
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

void CompanyEmployeeAgendaController::openContactWithIndex(int contactIndexToOpen)
{
	if (!companyEmployeeAgenda.isValidAlphabeticalIndex(contactIndexToOpen))
	{
		std::cout << "Invalid contact index. Cannot open contact." << std::endl;
		return;
	}
	const CompanyEmployeeContact& contactToOpen = 
		companyEmployeeAgenda.getContactWithAlphabeticalIndex(contactIndexToOpen);
	consoleContactPrinter.displayCompanyEmployeeContactDetails(contactToOpen);
	runOpenContactMenu(contactIndexToOpen - 1);
}

void CompanyEmployeeAgendaController::runAllContactsCommandInput()
{
	const CommandReader commandReader;
	CommandValidator commandValidator;

	const char NO_FILTER = '\0';
	char currentFilter = NO_FILTER;

	do
	{
		notification.displayTopHeader("All Individual Contacts");
		consoleCompanyEmployeeAgendaContactsPrinter.displayAllContactsView(
			currentFilter, 
			textConverter);
		notification.displayHeader("All Individual Contacts Menu");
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

void CompanyEmployeeAgendaController::runOpenContactMenu(int contactIndex)
{

	const CommandReader commandReader;

	do {
		menuPrinter.printCompanyEmployeeContactMenu();
		Command command = commandReader.readValidDigitCommand();
		short option = textConverter.charToDigit(command.getCommandInput()[0]);

		switch (option)
		{
		case 1:
			inputFirstName(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 2:
			inputSurname(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 3:
			inputCompanyName(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 4:
			inputUniqueMobileNumber(companyEmployeeAgenda.getContactAtIndex(contactIndex), contactIndex);
			break;

		case 5:
			inputLandlineNumber(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 6:
			inputEmailAddress(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 7:
			inputJobTitle(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 8:
			inputDepartmentName(companyEmployeeAgenda.getContactAtIndex(contactIndex));
			break;

		case 9:
			deleteContactFromInput(contactIndex);
			return;

		case 0:
			return;

		default:
			std::cout << "Invalid option. Please try again.";
		}
	} while (true);
}

void CompanyEmployeeAgendaController::handleFilterCommand(
	const char* commandInput, 
	char& currentFilter) const
{
	currentFilter = commandInput[0];
}

void CompanyEmployeeAgendaController::handleOpenCommand(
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

	if (commandValidator.isValidContactIndex(
		contactIndexToOpen, 
		companyEmployeeAgenda.getContactCount()))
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

int CompanyEmployeeAgendaController::getActualContactIndex(
	int displayIndex, 
	char currentFilter) const
{
	if (currentFilter != '\0')
	{
		return companyEmployeeAgenda.getArrayIndexFromFilteredIndex(
			displayIndex,
			currentFilter,
			textConverter);
	}
	else
	{
		return displayIndex - 1;
	}
}

bool CompanyEmployeeAgendaController::handleBackCommand(
	char& currentFilter) const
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