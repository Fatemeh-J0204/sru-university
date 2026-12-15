#include "UniversitySystem.h"
#include "UniversityError.h"

#include <ostream>

UniversitySystem::UniversitySystem() : studentCount(0)
{
    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

int UniversitySystem::getStudentCount() const { return studentCount; }
int UniversitySystem::getMajorCount() const { return 3; }

const Major& UniversitySystem::getMajor(int index) const
{
    if (index < 0 || index >= 3) throw UniversityError("Invalid major index");
    return majors[index];
}

const Student& UniversitySystem::getStudent(int index) const
{
    if (index < 0 || index >= studentCount) throw UniversityError("Invalid student index");
    return students[index];
}

int UniversitySystem::findStudentIndex(const std::string& id) const
{
    for (int i = 0; i < studentCount; ++i)
        if (students[i].getNationalID() == id) return i;
    return -1;
}

int UniversitySystem::findMajorIndex(int code) const
{
    for (int i = 0; i < 3; ++i)
        if (majors[i].getMajorCode() == code) return i;
    return -1;
}

int UniversitySystem::activeCountForMajor(int code) const
{
    int count = 0;
    for (int i = 0; i < studentCount; ++i)
        if (students[i].getMajorCode() == code && students[i].getStatus() != Rejected) ++count;
    return count;
}

void UniversitySystem::validateStudent(const Student& s) const
{
    const std::string& id = s.getNationalID();
    if (id.size() != 10) throw UniversityError("National ID must contain exactly 10 digits");
    for (std::size_t i = 0; i < id.size(); ++i)
        if (id[i] < '0' || id[i] > '9') throw UniversityError("National ID must contain digits only");
    if (s.getFullName().empty()) throw UniversityError("Name cannot be empty");
    if (s.getFullName().find(',') != std::string::npos) throw UniversityError("Name cannot contain a comma");
    const std::string& phone = s.getPhoneNumber();
    if (phone.size() != 11 || phone[0] != '0' || phone[1] != '9')
        throw UniversityError("Phone must be 11 digits and start with 09");
    for (std::size_t i = 0; i < phone.size(); ++i)
        if (phone[i] < '0' || phone[i] > '9') throw UniversityError("Phone must contain digits only");
    if (s.getGender() != M && s.getGender() != F) throw UniversityError("Gender must be M or F");
    if (s.getEntranceRank() <= 0) throw UniversityError("Entrance rank must be a positive integer");
    if (findMajorIndex(s.getMajorCode()) < 0) throw UniversityError("Invalid major code (use 11, 12, or 13)");
}

void UniversitySystem::registerStudent(const Student& input)
{
    validateStudent(input);
    if (findStudentIndex(input.getNationalID()) >= 0) throw UniversityError("A student with this national ID already exists");
    if (studentCount >= 100) throw UniversityError("Student storage is full");
    if (activeCountForMajor(input.getMajorCode()) >= majors[findMajorIndex(input.getMajorCode())].getCapacity())
        throw UniversityError("Major capacity is full");
    Student student = input;
    student.setStatus(Registered);
    student.setStudentID("");
    students[studentCount++] = student;
}

void UniversitySystem::confirmStudent(const std::string& id)
{
    int index = findStudentIndex(id);
    if (index < 0) throw UniversityError("Student not found");
    if (students[index].getStatus() != Registered) throw UniversityError("Only registered students can be confirmed");
    students[index].setStudentID(Student::generateStudentID(students[index].getMajorCode()));
    students[index].setStatus(Confirmed);
}

void UniversitySystem::rejectStudent(const std::string& id)
{
    int index = findStudentIndex(id);
    if (index < 0) throw UniversityError("Student not found");
    if (students[index].getStatus() == Rejected) throw UniversityError("Student has already been rejected");
    students[index].setStatus(Rejected);
    students[index].setStudentID("");
}

const Student* UniversitySystem::searchStudent(const std::string& id) const
{
    int index = findStudentIndex(id);
    return index < 0 ? 0 : &students[index];
}

void UniversitySystem::buildSections(int code, Section sections[], int capacity, int& count) const
{
    int majorIndex = findMajorIndex(code);
    if (majorIndex < 0) throw UniversityError("Invalid major code");
    if (sections == 0 || capacity < 0) throw UniversityError("Invalid section storage");
    Student selected[100];
    int selectedCount = 0;
    for (int i = 0; i < studentCount; ++i)
        if (students[i].getMajorCode() == code && students[i].getStatus() == Confirmed)
            selected[selectedCount++] = students[i];
    for (int i = 0; i < selectedCount; ++i)
        for (int j = i + 1; j < selectedCount; ++j)
            if (selected[j] < selected[i]) { Student t = selected[i]; selected[i] = selected[j]; selected[j] = t; }
    count = (selectedCount + 19) / 20;
    if (count > capacity) throw UniversityError("Not enough section storage");
    const char* suffixes[] = {"A", "B", "C", "D", "E"};
    for (int i = 0; i < count; ++i) sections[i] = Section(std::to_string(code) + "-" + suffixes[i]);
    for (int i = 0; i < selectedCount; ++i) sections[i % count] += selected[i];
}

void UniversitySystem::printStudents(std::ostream& out) const
{
    if (studentCount == 0) { out << "No students registered.\n"; return; }
    for (int i = 0; i < studentCount; ++i) out << students[i] << '\n';
}

void UniversitySystem::printMajorReport(std::ostream& out) const
{
    for (int m = 0; m < 3; ++m) {
        int count = 0, sum = 0, best = 0;
        for (int i = 0; i < studentCount; ++i) {
            const Student& s = students[i];
            if (s.getMajorCode() == majors[m].getMajorCode() && s.getStatus() == Confirmed) {
                ++count; sum += s.getEntranceRank();
                if (best == 0 || s.getEntranceRank() < best) best = s.getEntranceRank();
            }
        }
        out << majors[m].getMajorCode() << " - " << majors[m].getMajorName()
            << " | Confirmed: " << count << " | Average rank: ";
        if (count == 0) out << "N/A";
        else out << (static_cast<double>(sum) / count);
        out << " | Best rank: " << (count == 0 ? 0 : best) << '\n';
    }
}
