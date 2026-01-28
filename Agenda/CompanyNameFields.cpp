#include <iostream>
#include "CompanyNameFields.h"
#include "Globals.h"

CompanyNameFields::CompanyNameFields() :
	companyName{ new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH] {0} }
{
}

CompanyNameFields::CompanyNameFields(
	const CompanyNameFields& companyNameFieldsSource) :
	CompanyNameFields()
{
	setCompanyName(companyNameFieldsSource.getCompanyName());
}

CompanyNameFields::~CompanyNameFields()
{
	delete[] companyName;
	companyName = nullptr;
}

const char* CompanyNameFields::getCompanyName() const
{
	return companyName;
}

void CompanyNameFields::setCompanyName(const char* newCompanyName)
{
	strcpy_s(companyName, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, newCompanyName);
}