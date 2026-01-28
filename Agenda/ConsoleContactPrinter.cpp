#include <iostream>
#include "ConsoleContactPrinter.h"

// Common methods
void ConsoleContactPrinter::displayMobileNumber(const Contact& contact) const
{
	std::cout << contact.getMobileNumber();
}

void ConsoleContactPrinter::displayLandlineNumber(const Contact& contact) const
{
	std::cout << contact.getLandlineNumber();
}

void ConsoleContactPrinter::displayEmailAddress(const Contact& contact) const
{
	std::cout << contact.getEmailAddress();
}

// Components display
void ConsoleContactPrinter::displayIndividualContactFullName(
	const IndividualNameFields& individualNameFields) const
{
	std::cout << individualNameFields.getFirstName() << " " 
		      << individualNameFields.getSurname();
}

void ConsoleContactPrinter::displayCompanyName(
	const CompanyNameFields& companyNameFields) const
{
	std::cout << companyNameFields.getCompanyName();
}

// Individual Contact Methods
void ConsoleContactPrinter::displayIndividualContactDetails(
	const IndividualContact& individualContact) const
{
	std::cout << "Name : ";
	displayIndividualContactFullName(individualContact);
	std::cout << '\n';

	displayContactFields(individualContact);
}

void ConsoleContactPrinter::displayIndividualContactSummary(
	const IndividualContact& individualContact) const
{
	displayIndividualContactFullName(individualContact); std::cout << '\n';
	displayMobileNumber(individualContact); std::cout << '\n';
	displayLandlineNumber(individualContact); std::cout << '\n';
}

void ConsoleContactPrinter::displayNewIndividualContactInformation(
	const IndividualContact& newIndividualContact) const
{
	std::cout << "New Individual Contact Added\n";
	displayIndividualContactDetails(newIndividualContact);
}

// Company Contact Methods
void ConsoleContactPrinter::displayCompanyContactDetails(
	const CompanyContact& companyContact) const
{
	std::cout << "Company Name : ";
	displayCompanyName(companyContact);
	std::cout << '\n';

	displayContactFields(companyContact);
}

void ConsoleContactPrinter::displayCompanyContactSummary(
	const CompanyContact& companyContact) const
{
	displayCompanyName(companyContact); std::cout << '\n';
	displayMobileNumber(companyContact); std::cout << '\n';
	displayLandlineNumber(companyContact); std::cout << '\n';
}

void ConsoleContactPrinter::displayNewCompanyContactInformation(
	const CompanyContact& newCompanyContact) const
{
	std::cout << "New Company Contact Added\n";
	displayCompanyContactDetails(newCompanyContact);
}

// Company Employee Methods
void ConsoleContactPrinter::displayJobDescription(
	const JobDescription& jobDescription) const
{
	std::cout << "Job Title: " << jobDescription.getJobTitle() << '\n';
	std::cout << "Department: " << jobDescription.getDepartmentName() << '\n';
}

void ConsoleContactPrinter::displayCompanyEmployeeContactDetails(
	const CompanyEmployeeContact& companyEmployeeContact) const
{
	displayIndividualContactDetails(companyEmployeeContact);
	displayCompanyName(companyEmployeeContact);std::cout << '\n';
	displayJobDescription(companyEmployeeContact);
}

void ConsoleContactPrinter::displayCompanyEmployeeContactSummary(
	const CompanyEmployeeContact& companyEmployeeContact) const
{
	displayIndividualContactFullName(companyEmployeeContact);
	std::cout << '\n';
	displayCompanyName(companyEmployeeContact);
	std::cout << '\n';
	displayMobileNumber(companyEmployeeContact);
	std::cout << '\n';
}

void ConsoleContactPrinter::displayNewCompanyEmployeeContactInformation(
	const CompanyEmployeeContact& newCompanyEmployeeContact) const
{
	std::cout << "New Company Employee Contact Added\n";
	displayCompanyEmployeeContactDetails(newCompanyEmployeeContact);
}

void ConsoleContactPrinter::displayContactFields(const Contact& contact) const
{
	std::cout << "Mobile Number: ";
	displayMobileNumber(contact);
	std::cout << '\n';

	std::cout << "Landline Number: ";
	displayLandlineNumber(contact);
	std::cout << '\n';

	std::cout << "Email Address: ";
	displayEmailAddress(contact);
	std::cout << '\n';
}