#pragma once

class IndividualNameFields
{
protected:
	char* firstName;
	char* surname;

	IndividualNameFields();

	IndividualNameFields(
		const IndividualNameFields& individualNameFieldsSource);

	virtual ~IndividualNameFields();

public:
	const char* getFirstName() const;

	void setFirstName(const char* newFirstName);

	const char* getSurname() const;

	void setSurname(const char* newSurname);
};