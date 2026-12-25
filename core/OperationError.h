#ifndef OPERATIONERROR_H
#define OPERATIONERROR_H
#include "UniversityError.h"
class OperationError : public UniversityError {
public:
    explicit OperationError(const std::string& msg);
};
#endif
