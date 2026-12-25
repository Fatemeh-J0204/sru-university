#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include "Major.h"
#include "Section.h"
#include "Student.h"
#include "Dormitory.h"

class UniversitySystem
{
private:
    Major majors[3];
    Student** students;
    int studentCapacity;
    Dormitory boys;
    Dormitory girls;
    int studentCount;

    int findStudentIndex(const std::string& nationalID) const;
    int findMajorIndex(int majorCode) const;
    int activeCountForMajor(int majorCode) const;
    void validateStudent(const Student& student) const;

public:
    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();
    void addDocument(const std::string& id, Document* document);
    void allocateDorms();
    const Dormitory& getDormitory(Gender gender) const;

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
