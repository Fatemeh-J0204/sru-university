#ifndef SECTION_H
#define SECTION_H

#include "Student.h"
#include <string>

class Section
{
private:
    std::string groupID;
    Student students[20];
    int studentCount;

public:
    Section();
    Section(const std::string& id);

    void setGroupID(const std::string& id);
    std::string getGroupID() const;

    int getStudentCount() const;
    const Student& getStudent(int index) const;

    Section& operator+=(const Student& student);
};

#endif
