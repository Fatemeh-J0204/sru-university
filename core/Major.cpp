#include "Major.h"

Major::Major()
{
    majorCode = 0;
    majorName = "";
    capacity = 0;
}

Major::Major(int code, const std::string& name, int cap)
{
    majorCode = code;
    majorName = name;
    capacity = cap;
}

void Major::setMajorCode(int code)
{
    majorCode = code;
}

int Major::getMajorCode() const
{
    return majorCode;
}

void Major::setMajorName(const std::string& name)
{
    majorName = name;
}

std::string Major::getMajorName() const
{
    return majorName;
}

void Major::setCapacity(int cap)
{
    capacity = cap;
}

int Major::getCapacity() const
{
    return capacity;
}