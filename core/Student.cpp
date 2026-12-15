#include "Student.h"
#include <ostream>
#include "UniversityError.h"

int Student::majorCounters[3] = {0, 0, 0};

std::string Student::generateStudentID(int majorCode)
{
    int index = majorCode - 11;

    if (index < 0 || index >= 3)
        return "";

    majorCounters[index]++;

    std::string id = "405";
    id += std::to_string(majorCode);

    if (majorCounters[index] < 10)
        id += "00";
    else if (majorCounters[index] < 100)
        id += "0";

    id += std::to_string(majorCounters[index]);

    return id;
}


Student::Student()
{
    nationalID = "";
    fullName = "";
    gender = M;
    phoneNumber = "";
    entranceRank = 0;
    majorCode = 0;
    status = Registered;
    studentID = "";
}

void Student::setNationalID(const std::string& id)
{
    nationalID = id;
}

std::string Student::getNationalID() const
{
    return nationalID;
}

void Student::setFullName(const std::string& name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw UniversityError("Full name cannot be empty");
    }

    fullName = name;
}

std::string Student::getFullName() const
{
    return fullName;
}

void Student::setGender(Gender g)
{
    gender = g;
}

Gender Student::getGender() const
{
    return gender;
}

void Student::setPhoneNumber(const std::string& phone)
{
    phoneNumber = phone;
}

std::string Student::getPhoneNumber() const
{
    return phoneNumber;
}

void Student::setEntranceRank(int rank)
{
    entranceRank = rank;
}

int Student::getEntranceRank() const
{
    return entranceRank;
}

void Student::setMajorCode(int code)
{
    majorCode = code;
}

int Student::getMajorCode() const
{
    return majorCode;
}

void Student::setStatus(Status s)
{
    status = s;
}

Status Student::getStatus() const
{
    return status;
}

void Student::setStudentID(const std::string& id)
{
    studentID = id;
}

std::string Student::getStudentID() const
{
    return studentID;
}

bool Student::operator==(const Student& other) const
{
    return nationalID == other.nationalID;
}

bool Student::operator<(const Student& other) const
{
    return entranceRank < other.entranceRank;
}

std::ostream& operator<<(std::ostream& os, const Student& student)
{
    os << "National ID: " << student.nationalID
       << " | Name: " << student.fullName
       << " | Gender: " << (student.gender == M ? "M" : "F")
       << " | Phone: " << student.phoneNumber
       << " | Rank: " << student.entranceRank
       << " | Major: " << student.majorCode
       << " | Status: " << (student.status == Registered ? "Registered" :
                              student.status == Confirmed ? "Confirmed" : "Rejected")
       << " | Student ID: " << student.studentID;

    return os;
}
