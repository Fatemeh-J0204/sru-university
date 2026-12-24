#include "../core/UniversitySystem.h"
#include "../core/NationalCard.h"
#include "../core/Diploma.h"
#include "../core/OperationError.h"
#include "../core/NotFoundError.h"
#include <cassert>
#include <string>

int main() {
    UniversitySystem system;
    for (int i = 0; i < 25; ++i) {
        Student s;
        const std::string id = std::to_string(1000000000 + i);
        s.setNationalID(id);
        s.setFullName("Test Student");
        s.setPhoneNumber("09123456789");
        s.setGender(M);
        s.setEntranceRank(25 - i);
        s.setMajorCode(11);
        s.setWantsDorm(true);
        system.registerStudent(s);
        bool blocked = false;
        try { system.confirmStudent(id); }
        catch (const OperationError&) { blocked = true; }
        assert(blocked);
        system.addDocument(id, new NationalCard(id));
        system.addDocument(id, new Diploma(18, 1405));
        system.confirmStudent(id);
    }
    system.allocateDorms();
    assert(system.getDormitory(M).getAccepted().size() == 20);
    assert(system.getDormitory(M).getWaiting().size() == 5);
    assert(system.getDormitory(F).getAccepted().empty());
    assert(system.getDormitory(M).getAccepted().front() == system.getStudent(24).getStudentID());
    UniversitySystem copy(system);
    copy.rejectStudent("1000000024");
    copy.allocateDorms();
    assert(copy.getDormitory(M).getWaiting().size() == 4);
    assert(system.getStudent(24).getStatus() == Confirmed);
    UniversitySystem assigned;
    assigned = system;
    assert(assigned.getStudentCount() == 25);
    Student student = system.getStudent(0);
    assert(student.getDocument(0) != system.getStudent(0).getDocument(0));
    bool missing = false;
    try { system.addDocument("0000000000", new Diploma(18, 1405)); }
    catch (const NotFoundError&) { missing = true; }
    assert(missing);
}
