#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include <iosfwd>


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

class Student
{
private:

 std::string nationalID;
 std::string fullName;
 Gender gender;
 std::string phoneNumber;
 int entranceRank;
 int majorCode;
 Status status;
 std::string studentID;
 static int majorCounters[3];

public:
    Student();

    void setNationalID(const std::string& id);
    std::string getNationalID() const;

    void setFullName(const std::string& name);
    std::string getFullName() const;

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