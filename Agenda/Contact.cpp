#include <iostream>
#include "Contact.h"
#include "Globals.h"

Contact::Contact() :
	mobileNumber{ new char[GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH] {0} },
	landlineNumber{ new char[GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH] {0} },
	emailAddress{ new char[GLOBAL_CONSTANT_CONFIG.MAX_EMAIL_ADDRESS_LENGTH] {0} }
{
}

Contact::Contact(const Contact& individualContactSource) :
	Contact()
{
	setMobileNumber(individualContactSource.getMobileNumber());
	setLandlineNumber(individualContactSource.getLandlineNumber());
	setEmailAddress(individualContactSource.getEmailAddress());
}

Contact::~Contact()
{
	delete[] mobileNumber;
	delete[] landlineNumber;
	delete[] emailAddress;

	mobileNumber = nullptr;
	landlineNumber = nullptr;
	emailAddress = nullptr;
}

const char* Contact::getMobileNumber() const
{
	return mobileNumber;
}

void Contact::setMobileNumber(const char* newMobileNumber)
{
	strcpy_s(mobileNumber, GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH, newMobileNumber);
}

const char* Contact::getLandlineNumber() const
{
	return landlineNumber;
}

void Contact::setLandlineNumber(const char* newLandlineNumber)
{
	strcpy_s(landlineNumber, GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH, newLandlineNumber);
}

const char* Contact::getEmailAddress() const
{
	return emailAddress;
}

void Contact::setEmailAddress(const char* newEmailAddress)
{
	strcpy_s(emailAddress, GLOBAL_CONSTANT_CONFIG.MAX_EMAIL_ADDRESS_LENGTH, newEmailAddress);
}

void Contact::copyFromContactFields(const Contact& sourceContact)
{
	setMobileNumber(sourceContact.getMobileNumber());
	setLandlineNumber(sourceContact.getLandlineNumber());
	setEmailAddress(sourceContact.getEmailAddress());
}

bool Contact::containsTextInContactProperties(
	const char* textToFind,
	bool ignoreCase,
	const TextConverter& textConverter) const
{
	char* tempMobile = new char[GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH];
	char* tempLandline = new char[GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH];
	char* tempEmail = new char[GLOBAL_CONSTANT_CONFIG.MAX_EMAIL_ADDRESS_LENGTH];

	strcpy_s(tempMobile, GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH, mobileNumber);
	strcpy_s(tempLandline, GLOBAL_CONSTANT_CONFIG.MAX_TELEPHONE_NUMBER_LENGTH, landlineNumber);
	strcpy_s(tempEmail, GLOBAL_CONSTANT_CONFIG.MAX_EMAIL_ADDRESS_LENGTH, emailAddress);

	bool textFound = false;

	if (ignoreCase)
	{
		short textLength = std::strlen(textToFind);
		char* upperCaseTextToFind = new char[textLength + 1];
		strcpy_s(upperCaseTextToFind, strlen(textToFind) + 1, textToFind);
		textConverter.convertInputToUpperCase(upperCaseTextToFind);

		textFound =
			std::strstr(textConverter.convertInputToUpperCase(tempMobile), upperCaseTextToFind) ||
			std::strstr(textConverter.convertInputToUpperCase(tempLandline), upperCaseTextToFind) ||
			std::strstr(textConverter.convertInputToUpperCase(tempEmail), upperCaseTextToFind);

		delete[] upperCaseTextToFind;
		upperCaseTextToFind = nullptr;
	}
	else
	{
		textFound =
			std::strstr(tempMobile, textToFind) ||
			std::strstr(tempLandline, textToFind) ||
			std::strstr(tempEmail, textToFind);
	}

	delete[] tempMobile;
	tempMobile = nullptr;

	delete[] tempLandline;
	tempLandline = nullptr;

	delete[] tempEmail;
	tempEmail = nullptr;

	return textFound;
}

void Contact::setAllContactFieldsToEmpty()
{
	mobileNumber[0] = '\0';
	landlineNumber[0] = '\0';
	emailAddress[0] = '\0';
}

bool Contact::areAllContactFieldsEmpty() const
{
	return mobileNumber[0] == '\0' &&
		landlineNumber[0] == '\0' &&
		emailAddress[0] == '\0';
}