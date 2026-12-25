#include "Dormitory.h"
#include "Student.h"
#include "InvalidInputError.h"
#include "OperationError.h"
Dormitory::Dormitory(const std::string& name, int capacity)
    : name(name), capacity(capacity) {
    if (capacity < 0) throw InvalidInputError("Invalid dormitory capacity");
}
void Dormitory::clear() { accepted.clear(); waiting.clear(); }
void Dormitory::allocate(const Student& student) {
    if (student.getStatus() != Confirmed || !student.getWantsDorm())
        throw OperationError("Student is not eligible for a dormitory");
    const std::string id = student.getStudentID();
    for (const auto& entry : accepted) if (entry == id) return;
    for (const auto& entry : waiting) if (entry == id) return;
    if (accepted.size() < static_cast<std::size_t>(capacity)) accepted.push_back(id);
    else waiting.push_back(id);
}
const std::string& Dormitory::getName() const { return name; }
const std::vector<std::string>& Dormitory::getAccepted() const { return accepted; }
const std::vector<std::string>& Dormitory::getWaiting() const { return waiting; }
