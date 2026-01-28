#pragma once

class AgendaIndexPrinter
{
private:
	short determineSizeOfIndex(int index) const;
public:
	void displayIndex(int index, int contactsCount) const;
};