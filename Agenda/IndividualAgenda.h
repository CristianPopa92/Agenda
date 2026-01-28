#pragma once
#include "AgendaBase.h"
#include "IndividualContact.h"
#include "StringComparator.h"

class IndividualAgenda : public AgendaBase
{
	IndividualContact* individualContacts;

public:
	IndividualAgenda();
	~IndividualAgenda();

	// Core Operations
	bool addContact(const IndividualContact& newIndividualContact);

	void sortAlphabeticallyByFullName(
		const StringComparator& stringComparator,
		const TextConverter& textConverter);

	const IndividualContact& getContactWithAlphabeticalIndex(
		int contactIndex) const;

	void deleteContactAtIndex(int index);

	int getArrayIndexFromFilteredIndex(int filteredIndex,
		char filteringLetter, const TextConverter& textConverter) const;

	bool isUniqueMobileNumber(
		const char* mobileNumber, 
		int indexToExclude = -1) const;

	// Getters and Setters
	const IndividualContact* getContacts() const;

	IndividualContact* getContacts();

	const IndividualContact& getContactAtIndex(int index) const;

	IndividualContact& getContactAtIndex(int index);

private:

	bool mobileNumberMatches(
		const char* contactMobileNumber, 
		const char* mobileNumberToCheck) const;
};