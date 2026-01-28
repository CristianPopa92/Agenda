#include <iostream>
#include "AgendaIndexPrinter.h"

short AgendaIndexPrinter::determineSizeOfIndex(int index) const
{
	short indexSize = 0;
	while (index != 0)
	{
		indexSize++;
		index /= 10;
	}

	return indexSize;
}

void AgendaIndexPrinter::displayIndex(int index, int contactsCount) const
{
	short sizeOfCurrentIndex = determineSizeOfIndex(index);
	short sizeOfMaxIndex = determineSizeOfIndex(contactsCount);
	short spacesCount = sizeOfMaxIndex - sizeOfCurrentIndex;

	while (spacesCount != 0)
	{
		std::cout << " ";
		spacesCount--;
	}
	std::cout << index << ". ";
}