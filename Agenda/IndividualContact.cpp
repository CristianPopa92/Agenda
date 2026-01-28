#include <iostream>
#include "IndividualContact.h"
#include "Globals.h"

IndividualContact::IndividualContact() :
	Contact(),
	IndividualNameFields()
{
}

IndividualContact::IndividualContact(
	const IndividualContact& individualContactSource): 
	Contact(individualContactSource),
	IndividualNameFields(individualContactSource)
{
}

IndividualContact::~IndividualContact()
{
}

void IndividualContact::copyFromIndividualContactFields(
	const IndividualContact& sourceIndividualContact)
{
	copyFromContactFields(sourceIndividualContact);
	setFirstName(sourceIndividualContact.getFirstName());
	setSurname(sourceIndividualContact.getSurname());

}

bool IndividualContact::containsTextInIndividualContactProperties(
	const char* textToFind,
	bool ignoreCase,
	const TextConverter& textConverter) const
{
	if (containsTextInContactProperties(textToFind, ignoreCase, textConverter))
	{
		return true;
	}

	char* tempFirstName = new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH];
	char* tempSurname = new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH];

	strcpy_s(tempFirstName, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, firstName);
	strcpy_s(tempSurname, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, surname);

	bool textFound = false;

	if (ignoreCase)
	{
		short textLength = std::strlen(textToFind);
		char* upperCaseTextToFind = new char[textLength + 1];
		strcpy_s(upperCaseTextToFind, strlen(textToFind) + 1, textToFind);
		textConverter.convertInputToUpperCase(upperCaseTextToFind);

		textFound =
			std::strstr(textConverter.convertInputToUpperCase(tempFirstName), upperCaseTextToFind) ||
			std::strstr(textConverter.convertInputToUpperCase(tempSurname), upperCaseTextToFind);

		delete[] upperCaseTextToFind;
		upperCaseTextToFind = nullptr;
	}
	else
	{
		textFound =
			std::strstr(tempFirstName, textToFind) ||
			std::strstr(tempSurname, textToFind);
	}

	delete[] tempFirstName;
	tempFirstName = nullptr;

	delete[] tempSurname;
	tempSurname = nullptr;

	return textFound;
}

void IndividualContact::setAllIndividualContactFieldsToEmpty()
{
	setAllContactFieldsToEmpty();
	firstName[0] = '\0';
	surname[0] = '\0';
}

bool IndividualContact::areAllIndividualContactFieldsEmpty() const
{
	return areAllContactFieldsEmpty() && firstName[0] == '\0' && surname[0] == '\0';
}