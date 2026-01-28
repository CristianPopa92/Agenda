#include <iostream>
#include "CompanyContact.h"
#include "Globals.h"

CompanyContact::CompanyContact() :
	CompanyNameFields()
{
}

CompanyContact::CompanyContact(
	const CompanyContact& companyContactSource) :
	Contact(companyContactSource),
	CompanyNameFields(companyContactSource)
{
}

CompanyContact::~CompanyContact()
{
}

void CompanyContact::copyFromCompanyContactFields(const CompanyContact& sourceIndividualContact)
{
	copyFromContactFields(sourceIndividualContact);
	setCompanyName(sourceIndividualContact.getCompanyName());
}

bool CompanyContact::containsTextInCompanyContactProperties(
	const char* textToFind,
	bool ignoreCase,
	const TextConverter& textConverter) const
{
	if (containsTextInContactProperties(textToFind, ignoreCase, textConverter))
	{
		return true;
	}

	char* tempCompanyName = new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH];

	strcpy_s(tempCompanyName, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, companyName);

	bool textFound = false;

	if (ignoreCase)
	{
		short textLength = std::strlen(textToFind);
		char* upperCaseTextToFind = new char[textLength + 1];
		strcpy_s(upperCaseTextToFind, strlen(textToFind) + 1, textToFind);
		textConverter.convertInputToUpperCase(upperCaseTextToFind);

		textFound =
			std::strstr(
				textConverter.convertInputToUpperCase(tempCompanyName),
				upperCaseTextToFind);

		delete[] upperCaseTextToFind;
		upperCaseTextToFind = nullptr;
	}
	else
	{
		textFound = std::strstr(tempCompanyName, textToFind);
	}

	delete[] tempCompanyName;
	tempCompanyName = nullptr;

	return textFound;
}

void CompanyContact::setAllCompanyContactFieldsToEmpty()
{
	setAllContactFieldsToEmpty();
	companyName[0] = '\0';
}

bool CompanyContact::areAllCompanyContactFieldsEmpty() const
{
	return areAllContactFieldsEmpty() && companyName[0] == '\0';
}