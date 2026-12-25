#ifndef NOTFOUNDERROR_H
#define NOTFOUNDERROR_H
#include "UniversityError.h"
class NotFoundError : public UniversityError {
public:
    explicit NotFoundError(const std::string& msg);
};
#endif
