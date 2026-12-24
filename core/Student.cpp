
#include "Student.h"
#include "UniversityError.h"
#include "InvalidInputError.h"

#include <ostream>
#include <string>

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

Student::Student() : Person()
{
    wantsDorm = false;
    gender = M;
    entranceRank = 0;
    majorCode = 0;
    status = Registered;
    studentID = "";

    docs[0] = nullptr;
    docs[1] = nullptr;
    documentCount = 0;
}

Student::Student(const Student& other)
    : Person(other)
{
    wantsDorm = other.wantsDorm;
    gender = other.gender;
    entranceRank = other.entranceRank;
    majorCode = other.majorCode;
    status = other.status;
    studentID = other.studentID;

    docs[0] = nullptr;
    docs[1] = nullptr;
    documentCount = other.documentCount;

    try
    {
        if (other.docs[0] != nullptr)
            docs[0] = other.docs[0]->clone();

        if (other.docs[1] != nullptr)
            docs[1] = other.docs[1]->clone();
    }
    catch (...)
    {
        delete docs[0];
        delete docs[1];
        throw;
    }
}

Student& Student::operator=(const Student& other)
{
    if (this == &other)
        return *this;

    Document* newDocs[2] = {nullptr, nullptr};

    try
    {
        if (other.docs[0] != nullptr)
            newDocs[0] = other.docs[0]->clone();

        if (other.docs[1] != nullptr)
            newDocs[1] = other.docs[1]->clone();
    }
    catch (...)
    {
        delete newDocs[0];
        delete newDocs[1];
        throw;
    }

    delete docs[0];
    delete docs[1];

    Person::operator=(other);

    wantsDorm = other.wantsDorm;
    gender = other.gender;
    entranceRank = other.entranceRank;
    majorCode = other.majorCode;
    status = other.status;
    studentID = other.studentID;

    docs[0] = newDocs[0];
    docs[1] = newDocs[1];
    documentCount = other.documentCount;

    return *this;
}



Student::~Student()
{
    delete docs[0];
    delete docs[1];
}

void Student::setNationalID(const std::string& id)
{
    Person::setNationalID(id);
}

std::string Student::getNationalID() const
{
    return Person::getNationalID();
}


void Student::setFullName(const std::string& name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw InvalidInputError("Full name cannot be empty");
    }

    Person::setFullName(name);
}

std::string Student::getFullName() const
{
    return Person::getFullName();
}


void Student::setPhoneNumber(const std::string& phone)
{
    Person::setPhoneNumber(phone);
}

std::string Student::getPhoneNumber() const
{
    return Person::getPhoneNumber();
}



void Student::addDocument(Document* document)
{
    if (document == nullptr)
        throw UniversityError("Document cannot be null");

    int index = -1;

    if (document->getType() == "NationalCard")
        index = 0;
    else if (document->getType() == "Diploma")
        index = 1;

    if (index == -1)
        throw UniversityError("Unknown document type");

    if (docs[index] == document)
      return;

    if (docs[index] == nullptr)
        documentCount++;
    else
        delete docs[index];

    docs[index] = document;
}


const Document* Student::getDocument(int index) const
{
    if (index < 0 || index >= 2)
        return nullptr;

    return docs[index];
}


int Student::getDocumentCount() const
{
    return documentCount;
}


bool Student::hasValidDocuments() const
{
    if (docs[0] == nullptr || docs[1] == nullptr)
        return false;

    return docs[0]->isValid(*this) &&
           docs[1]->isValid(*this);
}



std::string Student::getRole() const
{
    return "Student";
}



void Student::setGender(Gender g)
{
    gender = g;
}

Gender Student::getGender() const
{
    return gender;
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
    return getNationalID() == other.getNationalID();
}

bool Student::operator<(const Student& other) const
{
    return entranceRank < other.entranceRank;
}



std::ostream& operator<<(std::ostream& os, const Student& student)
{
    os << "National ID: " << student.getNationalID()
       << " | Name: " << student.getFullName()
       << " | Gender: " << (student.gender == M ? "M" : "F")
       << " | Phone: " << student.getPhoneNumber()
       << " | Rank: " << student.entranceRank
       << " | Major: " << student.majorCode
       << " | Dorm: " << (student.wantsDorm ? "Yes" : "No")
       << " | Status: "
       << (student.status == Registered ? "Registered" :
           student.status == Confirmed ? "Confirmed" : "Rejected")
       << " | Student ID: " << student.studentID;

    return os;
}

void Student::setWantsDorm(bool value) { wantsDorm = value; }
bool Student::getWantsDorm() const { return wantsDorm; }
