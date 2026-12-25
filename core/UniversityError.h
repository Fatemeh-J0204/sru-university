#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H
#include <string>
class UniversityError {
    std::string message;
public:
    explicit UniversityError(const std::string& msg);
    virtual ~UniversityError();
    std::string getMessage() const;
};
#endif
