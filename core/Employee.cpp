
#include "Employee.h"

Employee::Employee()
{
    employeeCode = "";
}

Employee::~Employee()
{
}

void Employee::setEmployeeCode(const std::string& code)
{
    employeeCode = code;
}

std::string Employee::getEmployeeCode() const
{
    return employeeCode;
}

std::string Employee::getRole() const
{
    return "Employee";
}
