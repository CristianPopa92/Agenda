#pragma once

#include "AgendaBase.h"
#include "Contact.h"
#include "GLOBAL_CONSTANT.h"

class CombinedAgenda : public AgendaBase
{
	Contact** contacts;

public:
	bool addContact(Contact& contact);

	Contact* getContactAtIndex(unsigned int index) const;
};
