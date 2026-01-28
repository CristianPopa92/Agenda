#pragma once

class CompanyNameFields {
protected:
	char* companyName;

	CompanyNameFields();

	CompanyNameFields(const CompanyNameFields& companyNameFieldsSource);

	virtual ~CompanyNameFields();
public:

	const char* getCompanyName() const;

	void setCompanyName(const char* newCompanyName);
};