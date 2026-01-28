#pragma once
#include "Contact.h"
#include "CompanyNameFields.h"

class CompanyContact :
	public Contact,
	public CompanyNameFields
{
public:
	CompanyContact();

	CompanyContact(const CompanyContact& companyContactSource);

	virtual ~CompanyContact();

	void copyFromCompanyContactFields(
		const CompanyContact& sourceIndividualContact);

	bool containsTextInCompanyContactProperties(
		const char* textToFind,
		bool ignoreCase,
		const TextConverter& textConverter) const;

	void setAllCompanyContactFieldsToEmpty();

	bool areAllCompanyContactFieldsEmpty() const;
};