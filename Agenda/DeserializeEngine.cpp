#include <iostream>
#include "DeserializeEngine.h"
#include <fstream>
#include "Globals.h"

void DeserializeEngine::loadIndividualContacts(
	const char* filename,
	IndividualAgenda& agenda,
	const TextInputFormatter& textInputFormatter) const
{
	int contactIndex = 0;
	std::ifstream input{ filename };
	char row[300] = { 0 };

	while (input.getline(row, 300))
	{
		IndividualContact newContact;
		char* context = nullptr;

		char* mobile = strtok_s(row, ",", &context);
		char* landline = strtok_s(nullptr, ",", &context);
		char* firstName = strtok_s(nullptr, ",", &context);
		char* surname = strtok_s(nullptr, ",", &context);
		char* emailAddress = strtok_s(nullptr, ",", &context);

		if (mobile == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("mobile");
		}
		else if (surname == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("surname");
		}
		else
		{
			textInputFormatter.trimInputSpaces(mobile);
			newContact.setMobileNumber(mobile);

			textInputFormatter.trimInputSpaces(surname);
			newContact.setSurname(surname);

			if (firstName)
			{
				textInputFormatter.trimInputSpaces(firstName);
				newContact.setFirstName(firstName);
			}
			else
			{
				newContact.setFirstName("");
			}

			if (landline)
			{
				textInputFormatter.trimInputSpaces(landline);
				newContact.setLandlineNumber(landline);
			}
			else
			{
				newContact.setLandlineNumber("");
			}

			if (emailAddress) {
				textInputFormatter.trimInputSpaces(emailAddress);
				newContact.setEmailAddress(emailAddress);
			}
			else {
				newContact.setEmailAddress("");
			}

			if (!agenda.addContact(newContact))
			{
				std::cout << "Warning: Individual Agenda full at "
					<< GLOBAL_CONSTANT_CONFIG.MAX_AGENDA_CAPACITY
					<< " contacts. Remaining contacts not loaded.\n";
				break;
			}
			contactIndex++;
		}
	}

	std::cout << "Loaded " << contactIndex << " individual contacts from file.\n";
}

void DeserializeEngine::loadCompanyContacts(
	const char* filename,
	CompanyAgenda& companyAgenda,
	const TextInputFormatter& textInputFormatter) const
{
	int contactIndex = 0;
	std::ifstream input{ filename };
	char row[300] = { 0 };

	while (input.getline(row, 300))
	{
		CompanyContact newCompanyContact;
		char* context = nullptr;

		char* mobile = strtok_s(row, ",", &context);
		char* landline = strtok_s(nullptr, ",", &context);
		char* companyName = strtok_s(nullptr, ",", &context);
		char* emailAddress = strtok_s(nullptr, ",", &context);

		if (mobile == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("mobile");
		}
		else if (companyName == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("company name");
		}
		else
		{
			textInputFormatter.trimInputSpaces(mobile);
			newCompanyContact.setMobileNumber(mobile);

			textInputFormatter.trimInputSpaces(companyName);
			newCompanyContact.setCompanyName(companyName);

			if (landline)
			{
				textInputFormatter.trimInputSpaces(landline);
				newCompanyContact.setLandlineNumber(landline);
			}
			else
			{
				newCompanyContact.setLandlineNumber("");
			}

			if (emailAddress) {
				textInputFormatter.trimInputSpaces(emailAddress);
				newCompanyContact.setEmailAddress(emailAddress);
			}
			else {
				newCompanyContact.setEmailAddress("");
			}

			if (!companyAgenda.addContact(newCompanyContact))
			{
				std::cout << "Warning: Company Agenda full at "
					<< GLOBAL_CONSTANT_CONFIG.MAX_AGENDA_CAPACITY
					<< " contacts. Remaining contacts not loaded.\n";
				break;
			}
			contactIndex++;
		}
	}

	std::cout << "Loaded " << contactIndex << " company contacts from file.\n";
}

void DeserializeEngine::loadCompanyEmployeeContacts(
	const char* filename,
	CompanyEmployeeAgenda& agenda,
	const TextInputFormatter& textInputFormatter) const
{
	int contactIndex = 0;
	std::ifstream input{ filename };
	char row[300] = { 0 };

	while (input.getline(row, 300))
	{
		CompanyEmployeeContact newContact;
		char* context = nullptr;

		char* mobile = strtok_s(row, ",", &context);
		char* landline = strtok_s(nullptr, ",", &context);
		char* firstName = strtok_s(nullptr, ",", &context);
		char* surname = strtok_s(nullptr, ",", &context);
		char* emailAddress = strtok_s(nullptr, ",", &context);
		char* companyName = strtok_s(nullptr, ",", &context);
		char* jobTitle = strtok_s(nullptr, ",", &context);
		char* departmentName = strtok_s(nullptr, ",", &context);

		if (mobile == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("mobile");
		}
		else if (surname == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("surname");
		}
		else if (companyName == nullptr)
		{
			consoleNotificationPrinter.warnMissingContactRequiredField("company name");
		}
		else
		{
			textInputFormatter.trimInputSpaces(mobile);
			newContact.setMobileNumber(mobile);

			textInputFormatter.trimInputSpaces(surname);
			newContact.setSurname(surname);

			textInputFormatter.trimInputSpaces(companyName);
			newContact.setCompanyName(companyName);

			if (firstName)
			{
				textInputFormatter.trimInputSpaces(firstName);
				newContact.setFirstName(firstName);
			}
			else
			{
				newContact.setFirstName("");
			}

			if (landline)
			{
				textInputFormatter.trimInputSpaces(landline);
				newContact.setLandlineNumber(landline);
			}
			else
			{
				newContact.setLandlineNumber("");
			}

			if (emailAddress) {
				textInputFormatter.trimInputSpaces(emailAddress);
				newContact.setEmailAddress(emailAddress);
			}
			else {
				newContact.setEmailAddress("");
			}

			if (jobTitle) {
				textInputFormatter.trimInputSpaces(jobTitle);
				newContact.setJobTitle(jobTitle);
			}
			else {
				newContact.setJobTitle("");
			}

			if (departmentName) {
				textInputFormatter.trimInputSpaces(departmentName);
				newContact.setDepartmentName(departmentName);
			}
			else {
				newContact.setDepartmentName("");
			}

			if (!agenda.addContact(newContact))
			{
				std::cout << "Warning: Company Employee Agenda full at "
					<< GLOBAL_CONSTANT_CONFIG.MAX_AGENDA_CAPACITY
					<< " contacts. Remaining contacts not loaded.\n";
				break;
			}
			contactIndex++;
		}
	}

	std::cout << "Loaded " << contactIndex << " company employee contacts from file.\n";
}