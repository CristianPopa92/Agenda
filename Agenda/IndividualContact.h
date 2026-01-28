#pragma once
#include "Contact.h"
#include "IndividualNameFields.h"

class IndividualContact :
	public Contact,
	public IndividualNameFields
{
public:
	IndividualContact();
	
	IndividualContact(const IndividualContact& individualContactCopy);

	virtual ~IndividualContact();

	void copyFromIndividualContactFields(
		const IndividualContact& sourceIndividualContact);

	bool containsTextInIndividualContactProperties(
		const char* textToFind,
		bool ignoreCase,
		const TextConverter& textConverter) const;

	void setAllIndividualContactFieldsToEmpty();

	bool areAllIndividualContactFieldsEmpty() const;
};