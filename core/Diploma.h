#ifndef DIPLOMA_H
#define DIPLOMA_H

#include "Document.h"

class Diploma : public Document
{
private:
    double gpa;
    int graduationYear;

public:
    Diploma();
    Diploma(double grade, int year);
    virtual ~Diploma();

    void setGPA(double grade);
    double getGPA() const;

    void setGraduationYear(int year);
    int getGraduationYear() const;

    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
    Document* clone() const override;
};

#endif