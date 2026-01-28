#include <iostream>
#include "LineDiscarder.h"

void LineDiscarder::discardLine() const
{
	char character = 0;

	while (std::cin.get(character))
	{
		if (character == '\n')
		{
			break;
		}
	}
}
