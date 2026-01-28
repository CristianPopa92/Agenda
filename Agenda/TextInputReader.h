#pragma once
#include "LineDiscarder.h"

class TextInputReader
{
	LineDiscarder lineDiscarder;
public:
	bool readTextInput(char* textInput, short maxLength) const;
};