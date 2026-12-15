#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H

#include <string>

class UniversityError
{
private:
    std::string message;

public:
    UniversityError(const std::string& msg);
    std::string getMessage() const;
};

#endif