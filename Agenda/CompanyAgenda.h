#pragma once
#include "AgendaBase.h"
#include "CompanyContact.h"
#include "StringComparator.h"

class CompanyAgenda : public AgendaBase
{
	CompanyContact* companyContacts;

public:
	CompanyAgenda();
	~CompanyAgenda();

	// Core Operations
	bool addContact(const CompanyContact& newCompanyContact);

	void sortAlphabeticallyByCompanyName(
		const StringComparator& stringComparator,
		const TextConverter& textConverter);

	const CompanyContact& getContactWithAlphabeticalIndex(int contactIndex) const;

	void deleteContactAtIndex(int index);

	int getArrayIndexFromFilteredIndex(int filteredIndex,
		char filteringLetter, const TextConverter& textConverter) const;

	bool isUniqueMobileNumber(
		const char* mobileNumber, 
		int indexToExclude = -1) const;

	// Getters and Setters
	const CompanyContact* getContacts() const;

	CompanyContact* getContacts();

	const CompanyContact& getContactAtIndex(int index) const;

	CompanyContact& getContactAtIndex(int index);

private:

	bool mobileNumberMatches(
		const char* contactMobileNumber,
		const char* mobileNumberToCheck) const;
};