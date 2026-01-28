#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <cstring>
#include "Globals.h"
#include "ConsoleNotificationPrinter.h"
#include "MenuPrinter.h"
#include "LineDiscarder.h"
#include "TextInputReader.h"
#include "CharacterValidator.h"
#include "TextConverter.h"
#include "TextInputFormatter.h"
#include "StringComparator.h"
#include "IndexValidator.h"
#include "LetterHeadingPrinter.h"
#include "AgendaIndexPrinter.h"
#include "Contact.h"
#include "IndividualNameFields.h"
#include "IndividualContact.h"
#include "CompanyNameFields.h"
#include "CompanyContact.h"
#include "JobDescription.h"
#include "CompanyEmployeeContact.h"
#include "ConsoleContactPrinter.h"
#include "Command.h"
#include "CommandValidator.h"
#include "CommandReader.h"
#include "ContactValidator.h"
#include "AgendaBase.h"
//#include "CombinedAgenda.h"
#include "IndividualAgenda.h"
#include "CompanyAgenda.h"
#include "CompanyEmployeeAgenda.h"
#include "ConsoleIndividualAgendaContactsPrinter.h"
#include "ConsoleCompanyAgendaContactsPrinter.h"
#include "ConsoleCompanyEmployeeAgendaContactsPrinter.h"
#include "IndividualContactSearchEngine.h"
#include "CompanyContactSearchEngine.h"
#include "CompanyEmployeeContactSearchEngine.h"
#include "IndividualAgendaController.h"
#include "CompanyAgendaController.h"
#include "CompanyEmployeeAgendaController.h"
#include "ApplicationController.h"
#include "DeserializeEngine.h"
#include "SerializeEngine.h"

int main()
{
	IndividualAgenda individualAgenda;
	CompanyAgenda companyAgenda;
	CompanyEmployeeAgenda companyEmployeeAgenda;
	//CombinedAgenda combinedAgenda;

	ConsoleNotificationPrinter consoleNotificationPrinter;
	MenuPrinter menuPrinter;
	TextConverter textConverter;
	StringComparator stringComparator;
	TextInputFormatter textInputFormatter;
	ConsoleContactPrinter consoleContactPrinter;

	DeserializeEngine deserializeEngine;
	const char individualContactsFileName[24] = "individual_contacts.csv";
	const char companyContactsFileName[21] = "company_contacts.csv";
	const char companyEmployeeContactsFileName[30] = "company_employee_contacts.csv";
	deserializeEngine.loadIndividualContacts(
		individualContactsFileName, individualAgenda, textInputFormatter);
	deserializeEngine.loadCompanyContacts(
		companyContactsFileName, companyAgenda, textInputFormatter);
	deserializeEngine.loadCompanyEmployeeContacts(
		companyEmployeeContactsFileName, companyEmployeeAgenda, textInputFormatter);

	//for (unsigned int i = 0; i < individualAgenda.getContactCount(); i++)
	//{
	//	combinedAgenda.addContact(individualAgenda.getContactAtIndex(i));
	//}

	//for (unsigned int i = 0; i < companyAgenda.getContactCount(); i++)
	//{
	//	combinedAgenda.addContact(companyAgenda.getContactAtIndex(i));
	//}

	//for (unsigned int i = 0; i < companyEmployeeAgenda.getContactCount(); i++)
	//{
	//	combinedAgenda.addContact(companyEmployeeAgenda.getContactAtIndex(i));
	//}

	individualAgenda.sortAlphabeticallyByFullName(stringComparator, textConverter);
	companyAgenda.sortAlphabeticallyByCompanyName(stringComparator, textConverter);
	companyEmployeeAgenda.sortAlphabeticallyByFullName(stringComparator, textConverter);

	ConsoleIndividualAgendaContactsPrinter consoleIndividualAgendaContactsPrinter(
		individualAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter);

	ConsoleCompanyAgendaContactsPrinter consoleCompanyAgendaContactsPrinter(
		companyAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter
	);

	ConsoleCompanyEmployeeAgendaContactsPrinter consoleCompanyEmployeeAgendaContactsPrinter(
		companyEmployeeAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter
	);

	IndividualAgendaController individualAgendaController(
		individualAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter,
		consoleIndividualAgendaContactsPrinter,
		menuPrinter);

	CompanyAgendaController companyAgendaController(
		companyAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter,
		consoleCompanyAgendaContactsPrinter,
		menuPrinter);

	CompanyEmployeeAgendaController companyEmployeeAgendaController(
		companyEmployeeAgenda,
		consoleNotificationPrinter,
		consoleContactPrinter,
		consoleCompanyEmployeeAgendaContactsPrinter,
		menuPrinter);

	IndividualContactSearchEngine individualSearchEngine;
	CompanyContactSearchEngine companySearchEngine;
	CompanyEmployeeContactSearchEngine companyEmployeeSearchEngine;

	ApplicationController applicationController(
		individualAgenda,
		companyAgenda,
		companyEmployeeAgenda,
		individualAgendaController,
		companyAgendaController,
		companyEmployeeAgendaController,
		individualSearchEngine,
		companySearchEngine,
		companyEmployeeSearchEngine,
		menuPrinter,
		consoleNotificationPrinter,
		consoleContactPrinter,
		textConverter
	);

	applicationController.runMainMenu();

	SerializeEngine serializeEngine;
	serializeEngine.saveIndividualContacts(individualContactsFileName, individualAgenda);
	serializeEngine.saveCompanyContacts(companyContactsFileName, companyAgenda);
	serializeEngine.saveCompanyEmployeeContacts(companyEmployeeContactsFileName, companyEmployeeAgenda);

	return 0;
}