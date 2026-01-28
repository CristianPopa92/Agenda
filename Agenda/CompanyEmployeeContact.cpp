#include <iostream>
#include "CompanyEmployeeContact.h"
#include "Globals.h"

CompanyEmployeeContact::CompanyEmployeeContact() :
	IndividualContact(),
	CompanyNameFields(),
	JobDescription()
{
}

CompanyEmployeeContact::CompanyEmployeeContact(
	const CompanyEmployeeContact& companyEmployeeContactSource) :
	IndividualContact(companyEmployeeContactSource),
	CompanyNameFields(companyEmployeeContactSource),
	JobDescription(companyEmployeeContactSource)
{
}

CompanyEmployeeContact::~CompanyEmployeeContact()
{
}

void CompanyEmployeeContact::copyFromCompanyEmployeeContactFields(
	const CompanyEmployeeContact& sourceCompanyEmployeeContact)
{
	copyFromIndividualContactFields(sourceCompanyEmployeeContact);
	setCompanyName(sourceCompanyEmployeeContact.getCompanyName());
	setJobTitle(sourceCompanyEmployeeContact.getJobTitle());
	setDepartmentName(sourceCompanyEmployeeContact.getDepartmentName());
}

bool CompanyEmployeeContact::containsTextInCompanyEmployeeContactProperties(
	const char* textToFind,
	bool ignoreCase,
	const TextConverter& textConverter) const
{
	if (containsTextInIndividualContactProperties(textToFind, ignoreCase, textConverter))
	{
		return true;
	}

	char* tempCompanyName = new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH];
	char* tempJobTitle = new char[GLOBAL_CONSTANT_CONFIG.MAX_JOB_TITLE_LENGTH];
	char* tempDepartmentName = new char[GLOBAL_CONSTANT_CONFIG.MAX_DEPARTMENT_NAME_LENGTH];

	strcpy_s(tempCompanyName, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, companyName);
	strcpy_s(tempJobTitle, GLOBAL_CONSTANT_CONFIG.MAX_JOB_TITLE_LENGTH, jobTitle);
	strcpy_s(tempDepartmentName, GLOBAL_CONSTANT_CONFIG.MAX_DEPARTMENT_NAME_LENGTH,
		departmentName);

	bool textFound = false;

	if (ignoreCase)
	{
		short textLength = std::strlen(textToFind);
		char* upperCaseTextToFind = new char[textLength + 1];
		strcpy_s(upperCaseTextToFind, strlen(textToFind) + 1, textToFind);
		textConverter.convertInputToUpperCase(upperCaseTextToFind);

		textFound =
			std::strstr(textConverter.convertInputToUpperCase(tempCompanyName), upperCaseTextToFind) ||
			std::strstr(textConverter.convertInputToUpperCase(tempJobTitle), upperCaseTextToFind) ||
			std::strstr(textConverter.convertInputToUpperCase(tempDepartmentName), upperCaseTextToFind);

		delete[] upperCaseTextToFind;
		upperCaseTextToFind = nullptr;
	}
	else
	{
		textFound =
			std::strstr(tempCompanyName, textToFind) ||
			std::strstr(tempJobTitle, textToFind) ||
			std::strstr(tempDepartmentName, textToFind);
	}

	delete[] tempCompanyName;
	tempCompanyName = nullptr;

	delete[] tempJobTitle;
	tempJobTitle = nullptr;

	delete[] tempDepartmentName;
	tempDepartmentName = nullptr;

	return textFound;
}

void CompanyEmployeeContact::setAllCompanyEmployeeContactFieldsToEmpty()
{
	setAllIndividualContactFieldsToEmpty();
	companyName[0] = '\0';
	jobTitle[0] = '\0';
	departmentName[0] = '\0';
}

bool CompanyEmployeeContact::areAllCompanyEmployeeContactFieldsEmpty() const
{
	return
		areAllIndividualContactFieldsEmpty() &&
		companyName[0] == '\0' &&
		jobTitle[0] == '\0' &&
		departmentName[0] == '\0';
}