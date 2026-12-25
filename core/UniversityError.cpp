#include "UniversityError.h"
UniversityError::UniversityError(const std::string& msg) : message(msg) {}
UniversityError::~UniversityError() {}
std::string UniversityError::getMessage() const { return message; }
