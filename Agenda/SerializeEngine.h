#pragma once
#include "IndividualAgenda.h"
#include "CompanyAgenda.h"
#include "CompanyEmployeeAgenda.h"

class SerializeEngine
{
public:
	void saveIndividualContacts(
		const char* filename,
		IndividualAgenda& individualAgenda) const;

	void saveCompanyContacts(
		const char* filename, 
		CompanyAgenda& companyAgenda) const;

	void saveCompanyEmployeeContacts(
		const char* filename,
		CompanyEmployeeAgenda& companyEmployeeAgenda) const;

	//// TO IMPLEMENT
	//void SaveContacts(
	//	const char* filename,
	//	CombinedAgenda& combinedAgenda);
};