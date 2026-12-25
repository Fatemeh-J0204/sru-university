
#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"
#include <string>

class Employee : public Person
{
private:
    std::string employeeCode;

public:
    Employee();
    virtual ~Employee();

    void setEmployeeCode(const std::string& code);
    std::string getEmployeeCode() const;

    std::string getRole() const override;
};

#endif
