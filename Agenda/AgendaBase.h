#pragma once

class AgendaBase
{
protected:

	unsigned int contactCount;
	unsigned int contactCapacity;

	AgendaBase();

public:

	unsigned int getContactCount() const;

	bool isValidAlphabeticalIndex(int index) const;

	bool isFull() const;
};