#include "AgendaBase.h"
#include "Globals.h"

AgendaBase::AgendaBase() :
	contactCount{ 0 },
	contactCapacity{ GLOBAL_CONSTANT_CONFIG.MAX_AGENDA_CAPACITY }
{
}

unsigned int AgendaBase::getContactCount() const
{
	return contactCount;
}

bool AgendaBase::isValidAlphabeticalIndex(int index) const
{
	return index >= 1 && index <= contactCount;
}

bool AgendaBase::isFull() const
{
	return contactCount >= contactCapacity;
}