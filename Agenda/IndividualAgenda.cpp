#include <iostream>
#include "IndividualAgenda.h"

IndividualAgenda::IndividualAgenda() :
	individualContacts{ new IndividualContact[contactCapacity]{} }
{
}
IndividualAgenda::~IndividualAgenda()
{
	delete[] individualContacts;
}

// Core Operations
bool IndividualAgenda::addContact(const IndividualContact& newIndividualContact)
{
	if (contactCount >= contactCapacity)
	{
		return false;
	}
	individualContacts[contactCount].copyFromIndividualContactFields(
		newIndividualContact);
	contactCount++;
	return true;
}

void IndividualAgenda::sortAlphabeticallyByFullName(
	const StringComparator& stringComparator,
	const TextConverter& textConverter)
{
	for (int i = 0; i < contactCount - 1; i++)
	{
		for (int j = i + 1; j < contactCount; j++)
		{
			if (stringComparator.isGreaterAlphabeticallyIgnoreCases(
				individualContacts[i].getFirstName(),
				individualContacts[j].getFirstName(),
				textConverter) ||
				(stringComparator.isEqualAlphabetically(
					individualContacts[i].getFirstName(),
					individualContacts[j].getFirstName(),
					textConverter) &&
					stringComparator.isGreaterAlphabeticallyIgnoreCases(
						individualContacts[i].getSurname(),
						individualContacts[j].getSurname(),
						textConverter))
				)
			{
				IndividualContact temporaryContact = individualContacts[i];
				individualContacts[i].copyFromIndividualContactFields(individualContacts[j]);
				individualContacts[j].copyFromIndividualContactFields(temporaryContact);
			}
		}
	}
}

const IndividualContact& IndividualAgenda::getContactWithAlphabeticalIndex(
	int contactIndex) const
{
	return individualContacts[contactIndex - 1];
}

void IndividualAgenda::deleteContactAtIndex(int index)
{
	if (index < 0 || index >= contactCount)
	{
		std::cout << "Invalid contact index. Cannot delete contact." << std::endl;
		return;
	}

	for (int i = index; i < contactCount - 1; i++)
	{
		individualContacts[i].copyFromIndividualContactFields(individualContacts[i + 1]);
	}

	contactCount--;
	individualContacts[contactCount].setAllIndividualContactFieldsToEmpty();
}

int IndividualAgenda::getArrayIndexFromFilteredIndex(int filteredIndex,
	char filteringLetter, const TextConverter& textConverter) const
{
	int matches = 0;
	filteringLetter = textConverter.convertToUpperCase(filteringLetter);

	for (int i = 0; i < contactCount; i++)
	{
		char firstLetterOfFirstName =
			textConverter.convertToUpperCase(individualContacts[i].getFirstName()[0]);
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

bool IndividualAgenda::isUniqueMobileNumber(
	const char* mobileNumber, 
	int indexToExclude) const
{
	for (int i = 0; i < contactCount; i++)
	{
		if (i != indexToExclude &&
			mobileNumberMatches(individualContacts[i].getMobileNumber(), mobileNumber))
		{
			return false;
		}
	}
	return true;
}

// Getters and Setters
const IndividualContact* IndividualAgenda::getContacts() const
{
	return individualContacts;
}

IndividualContact* IndividualAgenda::getContacts()
{
	return individualContacts;
}

const IndividualContact& IndividualAgenda::getContactAtIndex(int index) const
{
	return individualContacts[index];
}

IndividualContact& IndividualAgenda::getContactAtIndex(int index)
{
	return individualContacts[index];
}

bool IndividualAgenda::mobileNumberMatches(
	const char* contactMobileNumber, 
	const char* mobileNumberToCheck) const
{
	return std::strcmp(contactMobileNumber, mobileNumberToCheck) == 0;
}