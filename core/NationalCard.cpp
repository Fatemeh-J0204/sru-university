
#include "NationalCard.h"
#include "Student.h"

NationalCard::NationalCard()
{
    nationalID = "";
}

NationalCard::NationalCard(const std::string& id)
{
    nationalID = id;
}

NationalCard::~NationalCard()
{
}

void NationalCard::setNationalID(const std::string& id)
{
    nationalID = id;
}

std::string NationalCard::getNationalID() const
{
    return nationalID;
}

std::string NationalCard::getType() const
{
    return "NationalCard";
}

std::string NationalCard::describe() const
{
    return "National Card - National ID: " + nationalID;
}

bool NationalCard::isValid(const Student& student) const
{
    return nationalID == student.getNationalID();
}
Document* NationalCard::clone() const
{
    return new NationalCard(*this);
}
