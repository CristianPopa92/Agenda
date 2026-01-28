#include "IndexValidator.h"

bool IndexValidator::isExistingIndex(int index, int contactCount) const
{
	if (index > 0 && index <= contactCount)
	{
		return true;
	}
	return false;
}