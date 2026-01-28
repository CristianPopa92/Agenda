#include <iostream>
#include "IndividualAgendaController.h"
#include "CommandReader.h"
#include "Globals.h"

IndividualAgendaController::IndividualAgendaController(IndividualAgenda& agendaParam,
	ConsoleNotificationPrinter& notificationParam,
	ConsoleContactPrinter& consoleContactPrinterParam,
	ConsoleIndividualAgendaContactsPrinter& consoleIndividualAgendaContactsPrinterParam,
	MenuPrinter& menuPrinterParam) :
	individualAgenda{ agendaParam },
	notification{ notificationParam },
	consoleContactPrinter{ consoleContactPrinterParam },
	consoleIndividualAgendaContactsPrinter{ consoleIndividualAgendaContactsPrinterParam },
	menuPrinter{ menuPrinterParam },
	contactValidator{ notificationParam }
{
}

IndividualContact IndividualAgendaController::createContactFromInput()
{
	IndividualContact newContact;
	inputFirstName(newContact);
	inputSurname(newContact);
	inputUniqueMobileNumber(newContact);
	inputLandlineNumber(newContact);
	inputEmailAddress(newContact);
	return newContact;
}

void IndividualAgendaController::addContactFromInput()
{
	notification.displayTopHeader("Adding New Contact");
	const IndividualContact newContact = createContactFromInput();

	if (!individualAgenda.addContact(newContact))
	{
		std::cout << "Agenda is full. You cannot add new "
			<< "inidividual contacts unless you remove some of them." << std::endl;
		return;
	}

	individualAgenda.sortAlphabeticallyByFullName(stringComparator, textConverter);
	notification.displayHeader("New Individual Contact Added");
	consoleContactPrinter.displayNewIndividualContactInformation(newContact);
}

void IndividualAgendaController::inputFirstName(IndividualContact& newContact)
{
	char firstNamePrompt[] = "First name: ";
	char firstName[41] = { 0 };
	contactValidator.validateNameEntry(firstName, firstNamePrompt, false);
	newContact.setFirstName(firstName);
}

void IndividualAgendaController::inputSurname(IndividualContact& newContact)
{
	char surnamePrompt[] = "Surname: ";
	char surname[41] = { 0 };
	contactValidator.validateNameEntry(surname, surnamePrompt, false);
	newContact.setSurname(surname);
}

void IndividualAgendaController::inputUniqueMobileNumber(
	IndividualContact& newContact, 
	int indexToExclude)
{
	do
	{
		char mobileNumberPrompt[] = "Mobile Number: ";
		char mobileNumber[21] = { 0 };
		contactValidator.validateNumberEntry(mobileNumber, mobileNumberPrompt, true);

		if (individualAgenda.isUniqueMobileNumber(mobileNumber, indexToExclude))
		{
			newContact.setMobileNumber(mobileNumber);
			break;
		}

		notification.warnMobileNumberAlreadyExists();

	} while (true);
}

void IndividualAgendaController::inputLandlineNumber(IndividualContact& newContact)
{
	char landlineNumberPrompt[] = "Landline Number: ";
	char landlineNumber[21] = { 0 };
	contactValidator.validateNumberEntry(landlineNumber, landlineNumberPrompt, false);
	newContact.setLandlineNumber(landlineNumber);
}

void IndividualAgendaController::inputEmailAddress(IndividualContact& newContact)
{
	char emailAddressPrompt[] = "Email Address: ";
	char emailAddress[101] = { 0 };
	contactValidator.validateEmailEntry(emailAddress, emailAddressPrompt, false);
	newContact.setEmailAddress(emailAddress);
}

// Contact Helpers
void IndividualAgendaController::deleteContactFromInput(int contactIndex)
{
	std::cout << "Are you sure that you want to delete this contact?" << std::endl;
	consoleContactPrinter.displayIndividualContactSummary(individualAgenda.getContactAtIndex(contactIndex));
	std::cout << '\n';

	std::cout << "Type Y to confirm, or N to cancel" << std::endl;
	char confirmation = -1;

	do
	{
		std::cin >> confirmation;
		lineDiscarder.discardLine();
		if (confirmation == 'Y' || confirmation == 'y')
		{
			individualAgenda.deleteContactAtIndex(contactIndex);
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

void IndividualAgendaController::openContactWithIndex(int contactIndexToOpen)
{
	if (!individualAgenda.isValidAlphabeticalIndex(contactIndexToOpen))
	{
		std::cout << "Invalid contact index. Cannot open contact." << std::endl;
		return;
	}
	const IndividualContact& contactToOpen = individualAgenda.getContactWithAlphabeticalIndex(contactIndexToOpen);
	consoleContactPrinter.displayIndividualContactDetails(contactToOpen);
	runOpenContactMenu(contactIndexToOpen - 1);
}

void IndividualAgendaController::runAllContactsCommandInput()
{
	const CommandReader commandReader;
	CommandValidator commandValidator;

	const char NO_FILTER = '\0';
	char currentFilter = NO_FILTER;

	do
	{
		notification.displayTopHeader("All Individual Contacts");
		consoleIndividualAgendaContactsPrinter.displayAllContactsView(currentFilter, textConverter);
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

void IndividualAgendaController::runOpenContactMenu(int contactIndex)
{

	const CommandReader commandReader;

	do {
		menuPrinter.printIndividualContactMenu();
		Command command = commandReader.readValidDigitCommand();
		short option = textConverter.charToDigit(command.getCommandInput()[0]);

		switch (option)
		{
		case 1:
			inputFirstName(individualAgenda.getContactAtIndex(contactIndex));
			break;

		case 2:
			inputSurname(individualAgenda.getContactAtIndex(contactIndex));
			break;

		case 3:
			inputUniqueMobileNumber(individualAgenda.getContactAtIndex(contactIndex), contactIndex);
			break;

		case 4:
			inputLandlineNumber(individualAgenda.getContactAtIndex(contactIndex));
			break;

		case 5:
			inputEmailAddress(individualAgenda.getContactAtIndex(contactIndex));
			break;

		case 6:
			deleteContactFromInput(contactIndex);
			return;

		case 0:
			return;

		default:
			std::cout << "Invalid option. Please try again.";
		}
	} while (true);
}

void IndividualAgendaController::handleFilterCommand(const char* commandInput, char& currentFilter) const
{
	currentFilter = commandInput[0];
}

void IndividualAgendaController::handleOpenCommand(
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

	if (commandValidator.isValidContactIndex(contactIndexToOpen, individualAgenda.getContactCount()))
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

int IndividualAgendaController::getActualContactIndex(int displayIndex, char currentFilter) const
{
	if (currentFilter != '\0')
	{
		return individualAgenda.getArrayIndexFromFilteredIndex(
			displayIndex,
			currentFilter,
			textConverter);
	}
	else
	{
		return displayIndex - 1;
	}
}

bool IndividualAgendaController::handleBackCommand(char& currentFilter) const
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
