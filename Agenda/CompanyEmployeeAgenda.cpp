#include <iostream>
#include "CompanyEmployeeAgenda.h"

CompanyEmployeeAgenda::CompanyEmployeeAgenda() :
	companyEmployeeContacts{ new CompanyEmployeeContact[contactCapacity]{} }
{
}
CompanyEmployeeAgenda::~CompanyEmployeeAgenda()
{
	delete[] companyEmployeeContacts;
}

// Core Operations
bool CompanyEmployeeAgenda::addContact(const CompanyEmployeeContact& newCompanyEmployeeContact)
{
	if (contactCount >= contactCapacity)
	{
		return false;
	}
	companyEmployeeContacts[contactCount].copyFromCompanyEmployeeContactFields(newCompanyEmployeeContact);
	contactCount++;
	return true;
}

void CompanyEmployeeAgenda::sortAlphabeticallyByFullName(
	const StringComparator& stringComparator,
	const TextConverter& textConverter)
{
	for (int i = 0; i < contactCount - 1; i++)
	{
		for (int j = i + 1; j < contactCount; j++)
		{
			if (stringComparator.isGreaterAlphabeticallyIgnoreCases(
				companyEmployeeContacts[i].getFirstName(),
				companyEmployeeContacts[j].getFirstName(),
				textConverter) ||
				(stringComparator.isEqualAlphabetically(
					companyEmployeeContacts[i].getFirstName(),
					companyEmployeeContacts[j].getFirstName(),
					textConverter) &&
					stringComparator.isGreaterAlphabeticallyIgnoreCases(
						companyEmployeeContacts[i].getSurname(),
						companyEmployeeContacts[j].getSurname(),
						textConverter))
				)
			{
				CompanyEmployeeContact temporaryContact = companyEmployeeContacts[i];
				companyEmployeeContacts[i].copyFromCompanyEmployeeContactFields(companyEmployeeContacts[j]);
				companyEmployeeContacts[j].copyFromCompanyEmployeeContactFields(temporaryContact);
			}
		}
	}
}

const CompanyEmployeeContact& CompanyEmployeeAgenda::getContactWithAlphabeticalIndex(int contactIndex) const
{
	return companyEmployeeContacts[contactIndex - 1];
}

void CompanyEmployeeAgenda::deleteContactAtIndex(int index)
{
	if (index < 0 || index >= contactCount)
	{
		std::cout << "Invalid contact index. Cannot delete contact." << std::endl;
		return;
	}

	for (int i = index; i < contactCount - 1; i++)
	{
		companyEmployeeContacts[i].copyFromCompanyEmployeeContactFields(
			companyEmployeeContacts[i + 1]);
	}

	contactCount--;
	companyEmployeeContacts[contactCount].setAllCompanyEmployeeContactFieldsToEmpty();
}

int CompanyEmployeeAgenda::getArrayIndexFromFilteredIndex(int filteredIndex,
	char filteringLetter, const TextConverter& textConverter) const
{
	int matches = 0;
	filteringLetter = textConverter.convertToUpperCase(filteringLetter);

	for (int i = 0; i < contactCount; i++)
	{
		char firstLetterOfFirstName =
			textConverter.convertToUpperCase(companyEmployeeContacts[i].getFirstName()[0]);
		if (firstLetterOfFirstName == filteringLetter)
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

bool CompanyEmployeeAgenda::isUniqueMobileNumber(
	const char* mobileNumber, 
	int indexToExclude) const
{
	for (int i = 0; i < contactCount; i++)
	{
		if (i != indexToExclude &&
			mobileNumberMatches(companyEmployeeContacts[i].getMobileNumber(), mobileNumber))
		{
			return false;
		}
	}
	return true;
}

// Getters and Setters
const CompanyEmployeeContact* CompanyEmployeeAgenda::getContacts() const
{
	return companyEmployeeContacts;
}

CompanyEmployeeContact* CompanyEmployeeAgenda::getContacts()
{
	return companyEmployeeContacts;
}

const CompanyEmployeeContact& CompanyEmployeeAgenda::getContactAtIndex(int index) const
{
	return companyEmployeeContacts[index];
}

CompanyEmployeeContact& CompanyEmployeeAgenda::getContactAtIndex(int index)
{
	return companyEmployeeContacts[index];
}

bool CompanyEmployeeAgenda::mobileNumberMatches(const char* contactMobileNumber, const char* mobileNumberToCheck) const
{
	return std::strcmp(contactMobileNumber, mobileNumberToCheck) == 0;
}