#include "UniversityError.h"

UniversityError::UniversityError(const std::string& msg)
{
    message = msg;
}

std::string UniversityError::getMessage() const
{
    return message;
}