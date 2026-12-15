#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include "Major.h"
#include "Section.h"
#include "Student.h"

class UniversitySystem
{
private:
    Major majors[3];
    Student students[100];
    int studentCount;

    int findStudentIndex(const std::string& nationalID) const;
    int findMajorIndex(int majorCode) const;
    int activeCountForMajor(int majorCode) const;
    void validateStudent(const Student& student) const;

public:
    UniversitySystem();

    int getStudentCount() const;
    int getMajorCount() const;
    const Major& getMajor(int index) const;
    const Student& getStudent(int index) const;

    void registerStudent(const Student& student);
    void confirmStudent(const std::string& nationalID);
    void rejectStudent(const std::string& nationalID);
    const Student* searchStudent(const std::string& nationalID) const;
    void buildSections(int majorCode, Section sections[], int sectionCapacity,
                       int& sectionCount) const;
    void printStudents(std::ostream& out) const;
    void printMajorReport(std::ostream& out) const;
};

#endif
