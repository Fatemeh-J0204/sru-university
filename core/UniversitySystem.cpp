#include "UniversitySystem.h"
#include "UniversityError.h"
#include "InvalidInputError.h"
#include "NotFoundError.h"
#include "OperationError.h"
#include <utility>
#include <memory>

#include <ostream>

UniversitySystem::UniversitySystem()
    : students(new Student*[10]()), studentCapacity(10),
      boys("Lavizan-Boys", 20), girls("Lavizan-Girls", 20), studentCount(0)
{
    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

int UniversitySystem::getStudentCount() const { return studentCount; }
int UniversitySystem::getMajorCount() const { return 3; }

const Major& UniversitySystem::getMajor(int index) const
{
    if (index < 0 || index >= 3) throw InvalidInputError("Invalid major index");
    return majors[index];
}

const Student& UniversitySystem::getStudent(int index) const
{
    if (index < 0 || index >= studentCount) throw InvalidInputError("Invalid student index");
    return *students[index];
}

int UniversitySystem::findStudentIndex(const std::string& id) const
{
    for (int i = 0; i < studentCount; ++i)
        if (students[i]->getNationalID() == id) return i;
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
        if (students[i]->getMajorCode() == code && students[i]->getStatus() != Rejected) ++count;
    return count;
}

void UniversitySystem::validateStudent(const Student& s) const
{
    const std::string& id = s.getNationalID();
    if (id.size() != 10) throw InvalidInputError("National ID must contain exactly 10 digits");
    for (std::size_t i = 0; i < id.size(); ++i)
        if (id[i] < '0' || id[i] > '9') throw InvalidInputError("National ID must contain digits only");
    if (s.getFullName().empty()) throw InvalidInputError("Name cannot be empty");
    if (s.getFullName().find(',') != std::string::npos) throw InvalidInputError("Name cannot contain a comma");
    const std::string& phone = s.getPhoneNumber();
    if (phone.size() != 11 || phone[0] != '0' || phone[1] != '9')
        throw InvalidInputError("Phone must be 11 digits and start with 09");
    for (std::size_t i = 0; i < phone.size(); ++i)
        if (phone[i] < '0' || phone[i] > '9') throw InvalidInputError("Phone must contain digits only");
    if (s.getGender() != M && s.getGender() != F) throw InvalidInputError("Gender must be M or F");
    if (s.getEntranceRank() <= 0) throw InvalidInputError("Entrance rank must be a positive integer");
    if (findMajorIndex(s.getMajorCode()) < 0) throw InvalidInputError("Invalid major code (use 11, 12, or 13)");
}

void UniversitySystem::registerStudent(const Student& input)
{
    validateStudent(input);
    if (findStudentIndex(input.getNationalID()) >= 0) throw OperationError("A student with this national ID already exists");
    if (activeCountForMajor(input.getMajorCode()) >= majors[findMajorIndex(input.getMajorCode())].getCapacity())
        throw OperationError("Major capacity is full");
    std::unique_ptr<Student> student(new Student(input));
    student->setStatus(Registered);
    student->setStudentID("");
    if (studentCount == studentCapacity) {
        std::unique_ptr<Student*[]> expanded(new Student*[studentCapacity * 2]());
        for (int i = 0; i < studentCount; ++i) expanded[i] = students[i];
        delete[] students;
        students = expanded.release();
        studentCapacity *= 2;
    }
    students[studentCount] = student.release();
    ++studentCount;
}

void UniversitySystem::confirmStudent(const std::string& id)
{
    int index = findStudentIndex(id);
    if (index < 0) throw NotFoundError("Student not found");
    if (students[index]->getStatus() != Registered) throw OperationError("Only registered students can be confirmed");
    if (!students[index]->hasValidDocuments()) throw OperationError("Valid national card and diploma are required");
    students[index]->setStudentID(Student::generateStudentID(students[index]->getMajorCode()));
    students[index]->setStatus(Confirmed);
}

void UniversitySystem::rejectStudent(const std::string& id)
{
    int index = findStudentIndex(id);
    if (index < 0) throw NotFoundError("Student not found");
    if (students[index]->getStatus() == Rejected) throw OperationError("Student has already been rejected");
    students[index]->setStatus(Rejected);
    students[index]->setStudentID("");
}

const Student* UniversitySystem::searchStudent(const std::string& id) const
{
    int index = findStudentIndex(id);
    return index < 0 ? 0 : students[index];
}

void UniversitySystem::buildSections(int code, Section sections[], int capacity, int& count) const
{
    int majorIndex = findMajorIndex(code);
    if (majorIndex < 0) throw InvalidInputError("Invalid major code");
    if (sections == 0 || capacity < 0) throw InvalidInputError("Invalid section storage");
    Student selected[100];
    int selectedCount = 0;
    for (int i = 0; i < studentCount; ++i)
        if (students[i]->getMajorCode() == code && students[i]->getStatus() == Confirmed)
            selected[selectedCount++] = *students[i];
    for (int i = 0; i < selectedCount; ++i)
        for (int j = i + 1; j < selectedCount; ++j)
            if (selected[j] < selected[i]) { Student t = selected[i]; selected[i] = selected[j]; selected[j] = t; }
    count = (selectedCount + 19) / 20;
    if (count > capacity) throw OperationError("Not enough section storage");
    const char* suffixes[] = {"A", "B", "C", "D", "E"};
    for (int i = 0; i < count; ++i) sections[i] = Section(std::to_string(code) + "-" + suffixes[i]);
    for (int i = 0; i < selectedCount; ++i) sections[i % count] += selected[i];
}

void UniversitySystem::printStudents(std::ostream& out) const
{
    if (studentCount == 0) { out << "No students registered.\n"; return; }
    for (int i = 0; i < studentCount; ++i) out << *students[i] << '\n';
}

void UniversitySystem::printMajorReport(std::ostream& out) const
{
    for (int m = 0; m < 3; ++m) {
        int count = 0, best = 0;
        long long sum = 0;
        for (int i = 0; i < studentCount; ++i) {
            const Student& s = *students[i];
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

UniversitySystem::UniversitySystem(const UniversitySystem& other)
    : students(nullptr), studentCapacity(other.studentCapacity),
      boys(other.boys), girls(other.girls), studentCount(other.studentCount) {
    for (int i = 0; i < 3; ++i) majors[i] = other.majors[i];
    std::unique_ptr<Student*[]> copy(new Student*[studentCapacity]());
    try {
        for (int i = 0; i < studentCount; ++i)
            copy[i] = new Student(*other.students[i]);
    } catch (...) {
        for (int i = 0; i < studentCount; ++i) delete copy[i];
        throw;
    }
    students = copy.release();
}
UniversitySystem& UniversitySystem::operator=(const UniversitySystem& other) {
    if (this != &other) {
        UniversitySystem copy(other);
        for (int i = 0; i < 3; ++i) std::swap(majors[i], copy.majors[i]);
        std::swap(students, copy.students);
        std::swap(studentCapacity, copy.studentCapacity);
        std::swap(studentCount, copy.studentCount);
        std::swap(boys, copy.boys);
        std::swap(girls, copy.girls);
    }
    return *this;
}
UniversitySystem::~UniversitySystem() {
    for (int i = 0; i < studentCount; ++i) delete students[i];
    delete[] students;
}
void UniversitySystem::allocateDorms() {
    // Sort eligible students by rank; preserve registration order for ties.
    std::unique_ptr<const Student*[]> eligible(new const Student*[studentCount]);
    int count = 0;
    for (int i = 0; i < studentCount; ++i)
        if (students[i]->getStatus() == Confirmed && students[i]->getWantsDorm()) {
            int j = count;
            while (j > 0 && *students[i] < *eligible[j-1]) {
                eligible[j] = eligible[j-1];
                --j;
            }
            eligible[j] = students[i];
            ++count;
        }
    boys.clear();
    girls.clear();
    for (int i = 0; i < count; ++i)
        (eligible[i]->getGender() == M ? boys : girls).allocate(*eligible[i]);
}
const Dormitory& UniversitySystem::getDormitory(Gender gender) const {
    if (gender != M && gender != F) throw InvalidInputError("Invalid gender");
    return gender == M ? boys : girls;
}

// Takes ownership of the supplied document, including on failure.
void UniversitySystem::addDocument(const std::string& id, Document* document) {
    std::unique_ptr<Document> owned(document);
    if (!owned) throw InvalidInputError("Document cannot be null");
    int index = findStudentIndex(id);
    if (index < 0) throw NotFoundError("Student not found");
    if (students[index]->getStatus() != Registered)
        throw OperationError("Documents can only be added to registered students");
    students[index]->addDocument(owned.get());
    owned.release();
}
