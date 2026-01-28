#pragma once

#include "ConsoleNotificationPrinter.h"
#include "TextInputReader.h"
#include "TextInputFormatter.h"
#include "TextConverter.h"
//#include "CharacterValidator.h"

class ContactValidator
{
	ConsoleNotificationPrinter& notification;
	TextInputReader textInputReader;
	const TextInputFormatter textInputFormatter{};
	TextConverter textConverter;
	const CharacterValidator characterValidator{};
public:
	ContactValidator(ConsoleNotificationPrinter& notificationParam);

	bool isValidName(const char* name) const;

	bool isAllDigits(const char* text) const;

	bool isValidPhoneNumber(const char* phoneNumber) const;

	bool isValidEmailUsername(const char* username) const;

	bool hasExactlyOneAtSymbol(const char* text) const;

	bool isValidEmailDomain(const char* domain) const;

	bool isValidEmailAddress(const char* emailAddress) const;

	bool isValidJobTitle(const char* jobTitle) const;

	bool isValidDepartmentName(const char* departmentName) const;

	bool isCancelCommand(const char* commandInput) const;

	// Validations with user prompts
	void validateNameEntry(
		char* name,
		const char* inputFieldName,
		bool isCompulsoryField) const;

	void validateNumberEntry(
		char* number,
		const char* inputFieldName,
		bool isCompulsoryField) const;

	void validateEmailEntry(
		char* email,
		const char* inputFieldName,
		bool isCompulsoryField) const;

	void validateJobTitleEntry(
		char* jobTitle,
		const char* inputFieldName,
		bool isCompulsoryField) const;

	void validateDepartmentNameEntry(
		char* departmentName,
		const char* inputFieldName,
		bool isCompulsoryField) const;

private:
	bool isEmpty(const char* text) const;

	bool isValidJobDescriptionComponent(
		const char* jobDescriptionComponent) const;
};