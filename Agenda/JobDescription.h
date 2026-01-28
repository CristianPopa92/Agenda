#pragma once

class JobDescription
{
protected:
	char* jobTitle;
	char* departmentName;

	JobDescription();

	JobDescription(const JobDescription& jobDescriptionSource);

	virtual ~JobDescription();

public:
	const char* getJobTitle() const;

	void setJobTitle(const char* newJobTitle);

	const char* getDepartmentName() const;

	void setDepartmentName(const char* newDepartmentName);
};