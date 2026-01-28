#pragma once

class TextInputFormatter
{
public:
	void trimInputStartingSpaces(char* textInput) const;

	void trimInputEndingSpaces(char* textInput) const;

	void trimInputSpaces(char* textInput) const;
};