
#include "Person.h"

Person::Person()
{
    nationalID = "";
    fullName = "";
    phoneNumber = "";
}

Person::~Person()
{
}

void Person::setNationalID(const std::string& id)
{
    nationalID = id;
}

std::string Person::getNationalID() const
{
    return nationalID;
}

void Person::setFullName(const std::string& name)
{
    fullName = name;
}

std::string Person::getFullName() const
{
    return fullName;
}

void Person::setPhoneNumber(const std::string& phone)
{
    phoneNumber = phone;
}

std::string Person::getPhoneNumber() const
{
    return phoneNumber;
}
