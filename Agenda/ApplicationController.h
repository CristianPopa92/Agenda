#pragma once
#include "IndividualAgenda.h"
#include "CompanyAgenda.h"
#include "CompanyEmployeeAgenda.h"
#include "IndividualAgendaController.h"
#include "CompanyAgendaController.h"
#include "CompanyEmployeeAgendaController.h"
#include "IndividualContactSearchEngine.h"
#include "CompanyContactSearchEngine.h"
#include "CompanyEmployeeContactSearchEngine.h"
#include "CommandReader.h"

class ApplicationController
{
	IndividualAgenda& individualAgenda;
	CompanyAgenda& companyAgenda;
	CompanyEmployeeAgenda& companyEmployeeAgenda;

	IndividualAgendaController& individualAgendaController;
	CompanyAgendaController& companyAgendaController;
	CompanyEmployeeAgendaController& companyEmployeeAgendaController;
	IndividualContactSearchEngine& individualContactSearchEngine;
	CompanyContactSearchEngine& companyContactSearchEngine;
	CompanyEmployeeContactSearchEngine& companyEmployeeContactSearchEngine;

	MenuPrinter& menuPrinter;
	ConsoleNotificationPrinter& consoleNotificationPrinter;
	TextConverter& textConverter;
	ConsoleContactPrinter& consoleContactPrinter;
	CommandReader commandReader;

public:
	ApplicationController(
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
	);

	void runMainMenu();
};