#include <iostream>
#include "ContactValidator.h"

ContactValidator::ContactValidator(ConsoleNotificationPrinter& notificationParam) :
	notification(notificationParam)
{
}

bool ContactValidator::isValidName(const char* name) const
{
	if (isEmpty(name))
	{
		return false;
	}

	short hyphenCount = 0;
	for (int i = 0; name[i] != '\0'; i++)
	{
		if (name[i] == '-')
		{
			hyphenCount++;
			if (i == 0 || name[i + 1] == '\0' || hyphenCount > 1)
			{
				return false;
			}
		}
		else if (!characterValidator.isLetter(name[i]))
		{
			return false;
		}
	}
	return true;
}

bool ContactValidator::isAllDigits(const char* text) const
{
	if (isEmpty(text))
	{
		return false;
	}

	for (short i = 0; text[i] != '\0'; i++)
	{
		if (!characterValidator.isDigit(text[i]))
		{
			return false;
		}
	}
	return true;
}

bool ContactValidator::isValidPhoneNumber(const char* phoneNumber) const
{
	if (isEmpty(phoneNumber))
	{
		return false;
	}

	if (phoneNumber[0] == '+')
	{
		if (phoneNumber[1] == '\0')
		{
			return false;
		}
		return isAllDigits(phoneNumber + 1);
	}

	return isAllDigits(phoneNumber);
}

bool ContactValidator::isValidEmailUsername(const char* username) const
{
	if (isEmpty(username))
	{
		return false;
	}

	for (short i = 0; username[i] != '\0'; i++)
	{
		if (!(characterValidator.isLetter(username[i]) ||
			characterValidator.isDigit(username[i]) ||
			username[i] == '.' || username[i] == '_' ||
			username[i] == '-' || username[i] == '+'))
		{
			return false;
		}
	}

	return true;
}

bool ContactValidator::hasExactlyOneAtSymbol(const char* text) const
{
	if (isEmpty(text))
	{
		return false;
	}

	short atSymobolCount = 0;

	for (int i = 0; text[i] != '\0'; i++)
	{
		if (text[i] == '@')
		{
			atSymobolCount++;
			if (atSymobolCount > 1)
			{
				return false;
			}
		}
	}

	return atSymobolCount == 1;
}

bool ContactValidator::isValidEmailDomain(const char* domain) const
{
	if (isEmpty(domain))
	{
		return false;
	}

	bool hasDot = false;

	for (short i = 0; domain[i] != '\0'; i++)
	{
		if (!(characterValidator.isLetter(domain[i]) ||
			characterValidator.isDigit(domain[i]) ||
			domain[i] == '.' || domain[i] == '-'))
		{
			return false;
		}

		if (domain[i] == '.')
		{
			if (i == 0 || domain[i + 1] == '\0')
			{
				return false;
			}

			if (domain[i + 1] == '.')
			{
				return false;
			}

			hasDot = true;
		}

		if (domain[i] == '-')
		{
			if (i == 0 || domain[i + 1] == '\0')
			{
				return false;
			}
		}
	}

	return hasDot;
}

bool ContactValidator::isValidEmailAddress(const char* emailAddress) const
{
	if (isEmpty(emailAddress))
	{
		return false;
	}

	short indexOfAtSymbol = -1;

	if (!hasExactlyOneAtSymbol(emailAddress))
	{
		return false;
	}

	for (int i = 0; emailAddress[i] != '\0'; i++)
	{
		if (emailAddress[i] == '@')
		{
			indexOfAtSymbol = i;
		}
	}

	if (indexOfAtSymbol <= 0)
	{
		return false;
	}

	char username[101] = { 0 };
	char domain[101] = { 0 };

	strncpy_s(username, 101, emailAddress, indexOfAtSymbol);
	strncpy_s(domain, 101, emailAddress + indexOfAtSymbol + 1, 101 - indexOfAtSymbol);

	if (!isValidEmailUsername(username) || !isValidEmailDomain(domain))
	{
		return false;
	}

	return true;
}

bool ContactValidator::isValidJobTitle(const char* jobTitle) const
{
	return isValidJobDescriptionComponent(jobTitle);
}

bool ContactValidator::isValidDepartmentName(const char* departmentName) const
{
	return isValidJobDescriptionComponent(departmentName);
}

bool ContactValidator::isCancelCommand(const char* commandInput) const
{
	if (!commandInput)
	{
		return false;
	}

	char upperCommand[101] = { 0 };
	strcpy_s(upperCommand, 101, commandInput);
	textConverter.convertInputToUpperCase(upperCommand);
	return std::strcmp(upperCommand, "CANCEL") == 0;
}

// Validations with user prompts
void ContactValidator::validateNameEntry(
	char* name,
	const char* inputFieldName,
	bool isCompulsoryField) const
{
	do
	{
		std::cout << inputFieldName;
		bool isTooLong = textInputReader.readTextInput(name, 41);
		textInputFormatter.trimInputSpaces(name);

		if (isTooLong)
		{
			notification.warnTooLong("Name", 40);
		}
		else if (isEmpty(name))
		{
			if (isCompulsoryField)
			{
				notification.warnEmpty("Name ");
			}
			else
			{
				break;
			}
		}
		else if (!isValidName(name))
		{
			notification.warnInvalidName();
		}
		else
		{
			break;
		}
	} while (true);
}

void ContactValidator::validateNumberEntry(
	char* number,
	const char* inputFieldName,
	bool isCompulsoryField) const
{
	do
	{
		std::cout << inputFieldName;
		bool isTooLong = textInputReader.readTextInput(number, 21);
		textInputFormatter.trimInputSpaces(number);

		if (isTooLong)
		{
			notification.warnTooLong("Telephone number", 20);
		}
		else if (isEmpty(number))
		{
			if (isCompulsoryField)
			{
				notification.warnEmpty("Telephone number");
			}
			else
			{
				break;
			}
		}
		else if (!isValidPhoneNumber(number))
		{
			notification.warnInvalidPhoneNumber();
		}
		else
		{
			break;
		}
	} while (true);
}

void ContactValidator::validateEmailEntry(
	char* email,
	const char* inputFieldName,
	bool isCompulsoryField) const
{
	do
	{
		std::cout << inputFieldName;
		bool isTooLong = textInputReader.readTextInput(email, 101);
		textInputFormatter.trimInputSpaces(email);

		if (isTooLong)
		{
			notification.warnTooLong("Email address", 100);
		}
		else if (isEmpty(email))
		{
			if (isCompulsoryField)
			{
				notification.warnEmpty("Email address");
			}
			else
			{
				break;
			}
		}
		else if (!isValidEmailAddress(email))
		{
			notification.warnInvalidEmailAddress();
		}
		else
		{
			break;
		}

	} while (true);
}

void ContactValidator::validateJobTitleEntry(
	char* jobTitle,
	const char* inputFieldName,
	bool isCompulsoryField) const
{
	do
	{
		std::cout << inputFieldName;
		bool isTooLong = textInputReader.readTextInput(jobTitle, 81);
		textInputFormatter.trimInputSpaces(jobTitle);

		if (isTooLong)
		{
			notification.warnTooLong("Job Title", 80);
		}
		else if (isEmpty(jobTitle))
		{
			if (isCompulsoryField)
			{
				notification.warnEmpty("Job title");
			}
			else
			{
				break;
			}
		}
		else if (!isValidJobTitle(jobTitle))
		{
			notification.warnInvalidJobTitle();
		}
		else
		{
			break;
		}
	} while (true);
}

void ContactValidator::validateDepartmentNameEntry(
	char* departmentName,
	const char* inputFieldName,
	bool isCompulsoryField) const
{
	do
	{
		std::cout << inputFieldName;
		bool isTooLong = textInputReader.readTextInput(departmentName, 61);
		textInputFormatter.trimInputSpaces(departmentName);

		if (isTooLong)
		{
			notification.warnTooLong("Department name", 60);
		}
		else if (isEmpty(departmentName))
		{
			if (isCompulsoryField)
			{
				notification.warnEmpty("Department name");
			}
			else
			{
				break;
			}
		}
		else if (!isValidDepartmentName(departmentName))
		{
			notification.warnInvalidDepartmentName();
		}
		else
		{
			break;
		}
	} while (true);
}

bool ContactValidator::isEmpty(const char* text) const
{
	return text == nullptr || text[0] == '\0';
}

bool ContactValidator::isValidJobDescriptionComponent(const char* jobDescriptionComponent) const
{
	if (isEmpty(jobDescriptionComponent))
	{
		return false;
	}

	for (int i = 0; jobDescriptionComponent[i] != '\0'; i++)
	{
		if (jobDescriptionComponent[i] < 32)
		{
			return false;
		}
	}

	return true;
}