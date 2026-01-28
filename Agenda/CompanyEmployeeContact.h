#pragma once

#include "IndividualContact.h"
#include "CompanyNameFields.h"
#include "JobDescription.h"
#include "TextConverter.h"

class CompanyEmployeeContact :
	public IndividualContact,
	public CompanyNameFields,
	public JobDescription
{
public:
	CompanyEmployeeContact();

	CompanyEmployeeContact(
		const CompanyEmployeeContact& companyEmployeeContactSource);

	virtual ~CompanyEmployeeContact();

	void copyFromCompanyEmployeeContactFields(
		const CompanyEmployeeContact& sourceCompanyEmployeeContact);

	bool containsTextInCompanyEmployeeContactProperties(
		const char* textToFind,
		bool ignoreCase,
		const TextConverter& textConverter) const;

	void setAllCompanyEmployeeContactFieldsToEmpty();

	bool areAllCompanyEmployeeContactFieldsEmpty() const;
};