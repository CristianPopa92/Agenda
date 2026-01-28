#include <iostream>
#include <fstream>
#include "SerializeEngine.h"

void SerializeEngine::saveIndividualContacts(const char* filename, IndividualAgenda& individualAgenda) const
{
	std::ofstream out{ filename };
	for (unsigned int i = 0; i < individualAgenda.getContactCount(); i++)
	{
		out << individualAgenda.getContacts()[i].getMobileNumber() << ','
			<< individualAgenda.getContacts()[i].getLandlineNumber() << ','
			<< individualAgenda.getContacts()[i].getFirstName() << ','
			<< individualAgenda.getContacts()[i].getSurname() << ','
			<< individualAgenda.getContacts()[i].getEmailAddress() << std::endl;
	}
}

void SerializeEngine::saveCompanyContacts(const char* filename, CompanyAgenda& companyAgenda) const
{
	std::ofstream out{ filename };
	for (unsigned int i = 0; i < companyAgenda.getContactCount(); i++)
	{
		out << companyAgenda.getContacts()[i].getMobileNumber() << ','
			<< companyAgenda.getContacts()[i].getLandlineNumber() << ','
			<< companyAgenda.getContacts()[i].getCompanyName() << ','
			<< companyAgenda.getContacts()[i].getEmailAddress() << std::endl;
	}
}

void SerializeEngine::saveCompanyEmployeeContacts(
	const char* filename,
	CompanyEmployeeAgenda& companyEmployeeAgenda) const
{
	std::ofstream out{ filename };
	for (unsigned int i = 0; i < companyEmployeeAgenda.getContactCount(); i++)
	{
		out << companyEmployeeAgenda.getContacts()[i].getMobileNumber() << ','
			<< companyEmployeeAgenda.getContacts()[i].getLandlineNumber() << ','
			<< companyEmployeeAgenda.getContacts()[i].getFirstName() << ','
			<< companyEmployeeAgenda.getContacts()[i].getSurname() << ','
			<< companyEmployeeAgenda.getContacts()[i].getEmailAddress() << ','
			<< companyEmployeeAgenda.getContacts()[i].getCompanyName() << ','
			<< companyEmployeeAgenda.getContacts()[i].getJobTitle() << ','
			<< companyEmployeeAgenda.getContacts()[i].getDepartmentName()
			<< std::endl;
	}
}

//void SerializeEngine::saveContacts(
//	const char* filename,
//	CombinedAgenda& combinedAgenda)
//{
//
//}

