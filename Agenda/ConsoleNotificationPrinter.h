#pragma once

class ConsoleNotificationPrinter
{
public:
	void displayError(const char* message) const;

	void displayWarning(const char* message) const;

	void displayInfo(const char* message) const;

	void displaySuccess(const char* message) const;

	void prompt(const char* message) const;

	void displayTopHeader(const char* menuTitle) const;

	void displayHeader(const char* header) const;

	// Contact Notifications
	void warnTooLong(
		const char* inputFieldName,
		unsigned int maxLength) const;

	void warnEmpty(const char* inputFieldName) const;

	void warnInvalidName() const;

	void warnInvalidPhoneNumber() const;

	void warnInvalidEmailAddress() const;

	void warnInvalidJobTitle() const;

	void warnInvalidDepartmentName() const;

	void warnMobileNumberAlreadyExists() const;

	// Deserialize Engine Notifications
	void warnMissingContactRequiredField(const char* requiredFieldName) const;

	// Agenda Notifications
	void warnNoContactsStartingWith(char firstCharacter) const;

	// Command Notifications
	void warnInvalidCommand(const char* commandInput) const;
};