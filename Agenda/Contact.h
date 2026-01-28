#pragma once
#include "TextConverter.h"

class Contact
{
protected:

	char* mobileNumber;
	char* landlineNumber;
	char* emailAddress;

	Contact();

	Contact(const Contact& individualContactSource);

	virtual ~Contact();

public:

	const char* getMobileNumber() const;

	void setMobileNumber(const char* newMobileNumber);

	const char* getLandlineNumber() const;

	void setLandlineNumber(const char* newLandlineNumber);

	const char* getEmailAddress() const;

	void setEmailAddress(const char* newEmailAddress);

	void copyFromContactFields(const Contact& sourceContact);

	bool containsTextInContactProperties(
		const char* textToFind,
		bool ignoreCase,
		const TextConverter& textConverter) const;

	void setAllContactFieldsToEmpty();

	bool areAllContactFieldsEmpty() const;
};