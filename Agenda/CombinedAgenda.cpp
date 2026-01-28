#include <iostream>
#include "CombinedAgenda.h"

bool CombinedAgenda::addContact(Contact& contact)
{
    if (contactCount >= contactCapacity) {
        return false;
    }

    contacts[contactCount] = &contact;
    contactCount++;

    return true;
}

Contact* CombinedAgenda::getContactAtIndex(unsigned int index) const
{
    if (index < contactCount) {
        return contacts[index];
    }
    return nullptr;
}