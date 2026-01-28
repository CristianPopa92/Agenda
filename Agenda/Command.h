#pragma once

class Command
{
	char* commandInput;
public:
	Command();

	Command(char*& commandInputParam);

	~Command();

	const char* getCommandInput() const;

	bool isEmptyCommandInput() const;
};