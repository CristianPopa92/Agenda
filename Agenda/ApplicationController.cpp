#include <iostream>
#include "ApplicationController.h"

ApplicationController::ApplicationController(
	IndividualAgenda& individualAgendaParam,
	CompanyAgenda& companyAgendaParam,
	CompanyEmployeeAgenda& companyEmployeeAgendaParam,
	IndividualAgendaController& individualAgendaControllerParam,
	CompanyAgendaController& companyAgendaControllerParam,
	CompanyEmployeeAgendaController& companyEmployeeAgendaControllerParam,
	IndividualContactSearchEngine& individualContactSearchEngineParam,
	CompanyContactSearchEngine& companyContactSearchEngineParam,
	CompanyEmployeeContactSearchEngine& companyEmployeeSearchEngineParam,
	MenuPrinter& menuPrinterParam,
	ConsoleNotificationPrinter& consoleNotificationPrinterParam,
	ConsoleContactPrinter& consoleContactPrinterParam,
	TextConverter& textConverterParam
) :
	individualAgenda{ individualAgendaParam },
	companyAgenda{ companyAgendaParam },
	companyEmployeeAgenda{ companyEmployeeAgendaParam },
	individualAgendaController{ individualAgendaControllerParam },
	companyAgendaController{ companyAgendaControllerParam },
	companyEmployeeAgendaController{ companyEmployeeAgendaControllerParam },
	individualContactSearchEngine{ individualContactSearchEngineParam },
	companyContactSearchEngine{ companyContactSearchEngineParam },
	companyEmployeeContactSearchEngine{ companyEmployeeSearchEngineParam },
	menuPrinter{ menuPrinterParam },
	consoleNotificationPrinter{ consoleNotificationPrinterParam },
	textConverter{ textConverterParam },
	consoleContactPrinter{ consoleContactPrinterParam }
{
}

void ApplicationController::runMainMenu()
{
	const CommandReader commandReader;
	char singleDigitCommand = -1;
	do
	{
		consoleNotificationPrinter.displayTopHeader("Main Menu");
		menuPrinter.printMainMenu();

		Command command = commandReader.readValidDigitCommand();
		singleDigitCommand = textConverter.charToDigit(command.getCommandInput()[0]);

		switch (singleDigitCommand)
		{
		case 1:
			individualAgendaController.addContactFromInput();
			break;

		case 2:
			consoleNotificationPrinter.displayTopHeader("Search Individual Contact");
			individualContactSearchEngine.searchContact(individualAgenda, textConverter,
				consoleContactPrinter);
			break;

		case 3:
			individualAgendaController.runAllContactsCommandInput();
			break;

		case 4:
			companyAgendaController.addContactFromInput();
			break;

		case 5:
			consoleNotificationPrinter.displayTopHeader("Search Company Contact");
			companyContactSearchEngine.searchContact(companyAgenda, textConverter,
				consoleContactPrinter);
			break;

		case 6:
			companyAgendaController.runAllContactsCommandInput();
			break;

		case 7:
			companyEmployeeAgendaController.addContactFromInput();
			break;

		case 8:
			consoleNotificationPrinter.displayTopHeader("Search Company Employee Contact");
			companyEmployeeContactSearchEngine.searchContact(companyEmployeeAgenda, textConverter,
				consoleContactPrinter);
			break;

		case 9:
			companyEmployeeAgendaController.runAllContactsCommandInput();
			break;

		case 0:
			break;

		default:
			std::cout << "Invalid option!\n";

		}

	} while (singleDigitCommand != 0);
}