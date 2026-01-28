#pragma once

#include "AgendaBase.h"
#include "CompanyEmployeeContact.h"
#include "StringComparator.h"

class CompanyEmployeeAgenda : public AgendaBase
{
	CompanyEmployeeContact* companyEmployeeContacts;

public:
	CompanyEmployeeAgenda();
	~CompanyEmployeeAgenda();

	// Core Operations
	bool addContact(const CompanyEmployeeContact& newCompanyEmployeeContact);

	void sortAlphabeticallyByFullName(
		const StringComparator& stringComparator,
		const TextConverter& textConverter);

	const CompanyEmployeeContact& getContactWithAlphabeticalIndex(
		int contactIndex) const;

	void deleteContactAtIndex(int index);

	int getArrayIndexFromFilteredIndex(int filteredIndex,
		char filteringLetter, const TextConverter& textConverter) const;

	bool isUniqueMobileNumber(const char* mobileNumber, int indexToExclude = -1) const;

	// Getters and Setters
	const CompanyEmployeeContact* getContacts() const;

	CompanyEmployeeContact* getContacts();

	const CompanyEmployeeContact& getContactAtIndex(int index) const;

	CompanyEmployeeContact& getContactAtIndex(int index);

private:

	bool mobileNumberMatches(
		const char* contactMobileNumber,
		const char* mobileNumberToCheck) const;
};