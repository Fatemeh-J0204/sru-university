
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iosfwd>
#include "Person.h"
#include "Document.h"

enum Gender
{
    M,
    F
};

enum Status
{
    Registered,
    Confirmed,
    Rejected
};

class Student : public Person
{
private:
    bool wantsDorm;
    Gender gender;
    int entranceRank;
    int majorCode;
    Status status;
    std::string studentID;

    static int majorCounters[3];

    Document* docs[2];
    int documentCount;

public:
    Student();
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();


    void addDocument(Document* document);
    const Document* getDocument(int index) const;
    int getDocumentCount() const;
    bool hasValidDocuments() const;


    std::string getRole() const override;


    void setNationalID(const std::string& id);
    std::string getNationalID() const;

    void setFullName(const std::string& name) override;
    std::string getFullName() const;

    void setWantsDorm(bool value);
    bool getWantsDorm() const;
    void setGender(Gender g);
    Gender getGender() const;

    void setPhoneNumber(const std::string& phone);
    std::string getPhoneNumber() const;

    void setEntranceRank(int rank);
    int getEntranceRank() const;

    void setMajorCode(int code);
    int getMajorCode() const;

    void setStatus(Status s);
    Status getStatus() const;

    void setStudentID(const std::string& id);
    std::string getStudentID() const;

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Student& student);

    static std::string generateStudentID(int majorCode);
};

#endif
