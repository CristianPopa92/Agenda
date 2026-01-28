#include <iostream>
#include "Globals.h"
#include "JobDescription.h"

JobDescription::JobDescription() :
	jobTitle{ new char[GLOBAL_CONSTANT_CONFIG.MAX_JOB_TITLE_LENGTH] {0} },
	departmentName{ new char[GLOBAL_CONSTANT_CONFIG.MAX_DEPARTMENT_NAME_LENGTH] {0} }
{
}

JobDescription::JobDescription(const JobDescription& jobDescriptionSource) :
	JobDescription()
{
	setJobTitle(jobDescriptionSource.getJobTitle());
	setDepartmentName(jobDescriptionSource.getDepartmentName());
}

JobDescription::~JobDescription()
{
	delete[] jobTitle;
	delete[] departmentName;
	jobTitle = nullptr;
	departmentName = nullptr;
}


const char* JobDescription::getJobTitle() const
{
	return jobTitle;
}

void JobDescription::setJobTitle(const char* newJobTitle)
{
	strcpy_s(jobTitle, GLOBAL_CONSTANT_CONFIG.MAX_JOB_TITLE_LENGTH, newJobTitle);
}

const char* JobDescription::getDepartmentName() const
{
	return departmentName;
}

void JobDescription::setDepartmentName(const char* newDepartmentName)
{
	strcpy_s(
		departmentName,
		GLOBAL_CONSTANT_CONFIG.MAX_DEPARTMENT_NAME_LENGTH,
		newDepartmentName);
}