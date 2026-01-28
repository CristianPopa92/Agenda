#include <iostream>
#include "ConsoleNotificationPrinter.h"

void ConsoleNotificationPrinter::displayError(const char* message) const
{
	std::cout << "Error: " << message << std::endl;
}

void ConsoleNotificationPrinter::displayWarning(const char* message) const
{
	std::cout << "Warning: " << message << std::endl;
}

void ConsoleNotificationPrinter::displayInfo(const char* message) const
{
	std::cout << message << std::endl;
}

void ConsoleNotificationPrinter::displaySuccess(const char* message) const
{
	std::cout << message << std::endl;
}

void ConsoleNotificationPrinter::prompt(const char* message) const
{
	std::cout << message;
}

void ConsoleNotificationPrinter::displayTopHeader(const char* menuTitle) const
{
	std::cout << "\n===============================================================\n";
	std::cout << "                        Telephone Agenda";
	std::cout << "\n===============================================================\n";
	std::cout << menuTitle;
	std::cout << "\n===============================================================\n";
}

void ConsoleNotificationPrinter::displayHeader(const char* header) const
{
	std::cout << "\n===============================================================\n";
	std::cout << header;
	std::cout << "\n===============================================================\n";
}

// Contact Notifications
void ConsoleNotificationPrinter::warnTooLong(const char* inputFieldName, unsigned int maxLength) const
{
	std::cout << inputFieldName << " too long. Maximum " << maxLength << " characters allowed.\n";
}

void ConsoleNotificationPrinter::warnEmpty(const char* inputFieldName) const
{
	std::cout << inputFieldName << " field cannot be empty!\n";
}

void ConsoleNotificationPrinter::warnInvalidName() const
{
	std::cout << "Name must contain only letters or \"-\"(hyphen) characters.\n";
}

void ConsoleNotificationPrinter::warnInvalidPhoneNumber() const
{
	std::cout << "Telephone number can only contain digits and an "
		<< "optional '+' at the beginning!\n";
}

void ConsoleNotificationPrinter::warnInvalidEmailAddress() const
{
	std::cout << "Email address can only contain letters, digits or "
		<< "characters \".\", \"_\", \"-\", \"+\" in the username part.\n"
		<< "It must contain one and only one \"@\" symbol.\n"
		<< "The domain (after \"@\") can only contain letters, digits or "
		<< "characters \".\" and \"-\"";
}

void ConsoleNotificationPrinter::warnInvalidJobTitle() const
{
	std::cout << "Job title contains invalid or unsupported characters.\n";
}

void ConsoleNotificationPrinter::warnInvalidDepartmentName() const
{
	std::cout << "Department name contains invalid or unsupported characters.\n";
}

void ConsoleNotificationPrinter::warnMobileNumberAlreadyExists() const
{
	std::cout << "Mobile number already exists. Please enter a different number\n";
}

// Deserialize Engine Notifications
void ConsoleNotificationPrinter::warnMissingContactRequiredField(const char* requiredFieldName) const
{
	std::cout << "Warning: Skipped invalid line (missing "
		<< requiredFieldName << ")\n";
}

// Agenda Notifications
void ConsoleNotificationPrinter::warnNoContactsStartingWith(char firstCharacter) const
{
	std::cout << "There are no contacts starting with \""
		<< firstCharacter << "\"\n";
}

// Command Notifications
void ConsoleNotificationPrinter::warnInvalidCommand(const char* commandInput) const
{
	std::cout << "Command \"" << commandInput << "\" is invalid.\n";
}
