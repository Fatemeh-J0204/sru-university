#include "Section.h"
#include "UniversityError.h"

Section::Section()
{
    groupID = "";
    studentCount = 0;
}

Section::Section(const std::string& id)
{
    groupID = id;
    studentCount = 0;
}

void Section::setGroupID(const std::string& id)
{
    groupID = id;
}

std::string Section::getGroupID() const
{
    return groupID;
}

int Section::getStudentCount() const
{
    return studentCount;
}

const Student& Section::getStudent(int index) const
{
    if (index < 0 || index >= studentCount)
        throw UniversityError("Invalid student index in section");
    return students[index];
}

Section& Section::operator+=(const Student& student)
{
    if (studentCount >= 20)
        throw UniversityError("Section is full");

    students[studentCount] = student;
    studentCount++;

    return *this;
}
