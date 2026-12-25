#ifndef INVALIDINPUTERROR_H
#define INVALIDINPUTERROR_H
#include "UniversityError.h"
class InvalidInputError : public UniversityError {
public:
    explicit InvalidInputError(const std::string& msg);
};
#endif
