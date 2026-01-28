#include <iostream>
#include "LetterHeadingPrinter.h"

void LetterHeadingPrinter::displayLetterHeading(
	bool& headingWasDisplayed, char headingLetter)
{
	if (!headingWasDisplayed)
	{
		std::cout << headingLetter << "\n";
		headingWasDisplayed = true;
	}
}