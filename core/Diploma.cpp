#include "Diploma.h"
#include "Student.h"

Diploma::Diploma()
{
    gpa = 0.0;
    graduationYear = 0;
}

Diploma::Diploma(double grade, int year)
{
    gpa = grade;
    graduationYear = year;
}

Diploma::~Diploma()
{
}

void Diploma::setGPA(double grade)
{
    gpa = grade;
}

double Diploma::getGPA() const
{
    return gpa;
}

void Diploma::setGraduationYear(int year)
{
    graduationYear = year;
}

int Diploma::getGraduationYear() const
{
    return graduationYear;
}

std::string Diploma::getType() const
{
    return "Diploma";
}

std::string Diploma::describe() const
{
    return "Diploma - GPA: " + std::to_string(gpa) +
           ", Graduation Year: " + std::to_string(graduationYear);
}

bool Diploma::isValid(const Student& student) const
{
    (void)student;

    return gpa >= 12.0 &&
           gpa <= 20.0 &&
           (graduationYear == 1404 || graduationYear == 1405);
}
Document* Diploma::clone() const
{
    return new Diploma(*this);
}