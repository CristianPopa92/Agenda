#pragma once
#include "ConsoleNotificationPrinter.h"
#include "IndividualAgenda.h"
#include "CompanyAgenda.h"
#include "CompanyEmployeeAgenda.h"
#include "TextInputFormatter.h"

class DeserializeEngine
{
	ConsoleNotificationPrinter consoleNotificationPrinter;
public:
	void loadIndividualContacts(
		const char* filename,
		IndividualAgenda& agenda,
		const TextInputFormatter& textInputFormatter) const;

	void loadCompanyContacts(
		const char* filename,
		CompanyAgenda& companyAgenda,
		const TextInputFormatter& textInputFormatter) const;

	void loadCompanyEmployeeContacts(
		const char* filename,
		CompanyEmployeeAgenda& agenda,
		const TextInputFormatter& textInputFormatter) const;
};