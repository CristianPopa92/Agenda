#include <iostream>
#include "IndividualNameFields.h"
#include "Globals.h"

IndividualNameFields::IndividualNameFields() :
	firstName{ new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH] {0} },
	surname{ new char[GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH] {0} }
{
}

IndividualNameFields::IndividualNameFields(
	const IndividualNameFields& individualNameFieldsSource) :
	IndividualNameFields()
{
	setFirstName(individualNameFieldsSource.getFirstName());
	setSurname(individualNameFieldsSource.getSurname());
}

IndividualNameFields::~IndividualNameFields()
{
	delete[] firstName;
	delete[] surname;
	firstName = nullptr;
	surname = nullptr;
}

const char* IndividualNameFields::getFirstName() const
{
	return firstName;
}

void IndividualNameFields::setFirstName(const char* newFirstName)
{
	strcpy_s(firstName, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, newFirstName);
}

const char* IndividualNameFields::getSurname() const
{
	return surname;
}

void IndividualNameFields::setSurname(const char* newSurname)
{
	strcpy_s(surname, GLOBAL_CONSTANT_CONFIG.MAX_NAME_LENGTH, newSurname);
}