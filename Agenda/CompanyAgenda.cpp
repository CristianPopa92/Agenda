#include <iostream>
#include "CompanyAgenda.h"

CompanyAgenda::CompanyAgenda() :
	companyContacts{ new CompanyContact[contactCapacity]{} }
{
}
CompanyAgenda::~CompanyAgenda()
{
	delete[] companyContacts;
}

// Core Operations
bool CompanyAgenda::addContact(const CompanyContact& newCompanyContact)
{
	if (contactCount >= contactCapacity)
	{
		return false;
	}
	companyContacts[contactCount].copyFromCompanyContactFields(newCompanyContact);
	contactCount++;
	return true;
}

void CompanyAgenda::sortAlphabeticallyByCompanyName(
	const StringComparator& stringComparator,
	const TextConverter& textConverter)
{
	for (int i = 0; i < contactCount - 1; i++)
	{
		for (int j = i + 1; j < contactCount; j++)
		{
			if (stringComparator.isGreaterAlphabeticallyIgnoreCases(
				companyContacts[i].getCompanyName(),
				companyContacts[j].getCompanyName(),
				textConverter))
			{
				CompanyContact temporaryContact = companyContacts[i];
				companyContacts[i].copyFromCompanyContactFields(companyContacts[j]);
				companyContacts[j].copyFromCompanyContactFields(temporaryContact);
			}
		}
	}
}

const CompanyContact& CompanyAgenda::getContactWithAlphabeticalIndex(int contactIndex) const
{
	return companyContacts[contactIndex - 1];
}

void CompanyAgenda::deleteContactAtIndex(int index)
{
	if (index < 0 || index >= contactCount)
	{
		std::cout << "Invalid contact index. Cannot delete contact." << std::endl;
		return;
	}

	for (int i = index; i < contactCount - 1; i++)
	{
		companyContacts[i].copyFromCompanyContactFields(companyContacts[i + 1]);
	}

	contactCount--;
	companyContacts[contactCount].setAllCompanyContactFieldsToEmpty();
}

int CompanyAgenda::getArrayIndexFromFilteredIndex(int filteredIndex,
	char filteringLetter, const TextConverter& textConverter) const
{
	int matches = 0;
	filteringLetter = textConverter.convertToUpperCase(filteringLetter);

	for (int i = 0; i < contactCount; i++)
	{
		char firstLetterOfCompanyName =
			textConverter.convertToUpperCase(companyContacts[i].getCompanyName()[0]);
		if (firstLetterOfCompanyName == filteringLetter)
		{
			matches++;
			if (matches == filteredIndex)
			{
				return i;
			}
		}
	}
	return -1;
}

bool CompanyAgenda::isUniqueMobileNumber(
	const char* mobileNumber, 
	int indexToExclude) const
{
	for (int i = 0; i < contactCount; i++)
	{
		if (i != indexToExclude &&
			mobileNumberMatches(companyContacts[i].getMobileNumber(), mobileNumber))
		{
			return false;
		}
	}
	return true;
}

// Getters and Setters
const CompanyContact* CompanyAgenda::getContacts() const
{
	return companyContacts;
}

CompanyContact* CompanyAgenda::getContacts()
{
	return companyContacts;
}

const CompanyContact& CompanyAgenda::getContactAtIndex(int index) const
{
	return companyContacts[index];
}

CompanyContact& CompanyAgenda::getContactAtIndex(int index)
{
	return companyContacts[index];
}

bool CompanyAgenda::mobileNumberMatches(
	const char* contactMobileNumber, 
	const char* mobileNumberToCheck) const
{
	return std::strcmp(contactMobileNumber, mobileNumberToCheck) == 0;
}