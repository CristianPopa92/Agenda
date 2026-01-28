#pragma once
#include "Contact.h"
#include "IndividualContact.h"
#include "CompanyNameFields.h"
#include "CompanyContact.h"
#include "JobDescription.h"
#include "CompanyEmployeeContact.h"

class ConsoleContactPrinter
{
public:

	// Common methods
	void displayMobileNumber(const Contact& contact) const;

	void displayLandlineNumber(const Contact& contact) const;

	void displayEmailAddress(const Contact& contact) const;

	// Components display
	void displayIndividualContactFullName(
		const IndividualNameFields& individualNameFields) const;

	void displayCompanyName(
		const CompanyNameFields& companyNameFields) const;

	// Individual Contact Methods
	void displayIndividualContactDetails(
		const IndividualContact& individualContact) const;

	void displayIndividualContactSummary(
		const IndividualContact& individualContact) const;

	void displayNewIndividualContactInformation(
		const IndividualContact& newIndividualContact) const;

	// Company Contact Methods
	void displayCompanyContactDetails(
		const CompanyContact& companyContact) const;

	void displayCompanyContactSummary(
		const CompanyContact& companyContact) const;

	void displayNewCompanyContactInformation(
		const CompanyContact& newCompanyContact) const;

	// Company Employee Methods
	void displayJobDescription(
		const JobDescription& jobDescription) const;

	void displayCompanyEmployeeContactDetails(
		const CompanyEmployeeContact& companyEmployeeContact) const;

	void displayCompanyEmployeeContactSummary(
		const CompanyEmployeeContact& companyEmployeeContact) const;

	void displayNewCompanyEmployeeContactInformation(
		const CompanyEmployeeContact& newCompanyEmployeeContact) const;

private:
	void displayContactFields(const Contact& contact) const;
};