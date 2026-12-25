
#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person
{
private:
    std::string nationalID;
    std::string fullName;
    std::string phoneNumber;

public:
    Person();
    virtual ~Person();

    void setNationalID(const std::string& id);
    std::string getNationalID() const;

    virtual void setFullName(const std::string& name);
    std::string getFullName() const;

    void setPhoneNumber(const std::string& phone);
    std::string getPhoneNumber() const;

    virtual std::string getRole() const = 0;
};

#endif
