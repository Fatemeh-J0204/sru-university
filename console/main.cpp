#include "../core/UniversitySystem.h"
#include "../core/UniversityError.h"

#include "../core/NationalCard.h"
#include "../core/Diploma.h"
#include "../core/Employee.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <cmath>
#include <string>

namespace {
struct InputEnded {};

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value)) throw InputEnded();
    return value;
}

template <typename T>
bool readNumber(const std::string& prompt, T& value)
{
    std::istringstream input(readLine(prompt));
    T parsed;
    if (!(input >> parsed)) return false;
    input >> std::ws;
    if (!input.eof()) return false;
    value = parsed;
    return true;
}

bool readInt(const std::string& prompt, int& value)
{
    if (readNumber(prompt, value)) return true;
    std::cout << "Invalid number. Please try again.\n";
    return false;
}

int askMajor()
{
    int code;
    while (true) {
        std::cout << "Available majors: 11 (Computer Engineering), 12 (Electrical Engineering), 13 (Mechanical Engineering)\n";
        if (readInt("Major code: ", code)) {
            if (code >= 11 && code <= 13) return code;
            std::cout << "Invalid major code.\n";
        }
        if (std::cin.eof()) return -1;
    }
}
}

int main() try
{
    Employee employee;
    employee.setEmployeeCode(readLine("Employee code: "));
    if (std::cin.eof()) return 0;
    if (employee.getEmployeeCode().empty() || readLine("Password: ") != "admin") {
        std::cout << "Login failed.\n";
        return 0;
    }
    UniversitySystem system;
    bool running = true;
    while (running) {
        std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
                  << "1. Register Student\n2. Confirm / Reject Student\n"
                  << "3. Search & List Students\n4. Build & Show Sections\n"
                  << "5. Major Report\n6. Add Document\n7. Allocate Lavizan Dorms\n0. Exit\n";
        int option;
        if (!readInt("Select: ", option)) {
            if (std::cin.eof()) break;
            continue;
        }
        try {
            if (option == 1) {
                Student s;
                s.setNationalID(readLine("National ID (10 digits): "));
                s.setFullName(readLine("Full name: "));
                std::string gender = readLine("Gender (M/F): ");
                if (gender == "M" || gender == "m") s.setGender(M);
                else if (gender == "F" || gender == "f") s.setGender(F);
                else throw UniversityError("Gender must be M or F");
                s.setPhoneNumber(readLine("Phone (11 digits, starts with 09): "));
                int rank;
                while (!readInt("Entrance rank: ", rank)) {
                    if (std::cin.eof()) return 0;
                }
                s.setEntranceRank(rank);
                int majorCode = askMajor();
                if (majorCode < 0) return 0;
                s.setMajorCode(majorCode);
                std::string dorm = readLine("Request dormitory (Y/N): ");
                if (dorm == "Y" || dorm == "y") s.setWantsDorm(true);
                else if (dorm == "N" || dorm == "n") s.setWantsDorm(false);
                else throw UniversityError("Enter Y or N");
                system.registerStudent(s);
                std::cout << "Student registered successfully. Status: Registered\n";
            } else if (option == 2) {
                std::string id = readLine("National ID: ");
                std::string action = readLine("Action (C=confirm, R=reject): ");
                if (action == "C" || action == "c") {
                    system.confirmStudent(id);
                    const Student* s = system.searchStudent(id);
                    std::cout << "Student confirmed. Student ID: " << s->getStudentID() << '\n';
                } else if (action == "R" || action == "r") {
                    system.rejectStudent(id);
                    std::cout << "Student rejected.\n";
                } else if (std::cin.eof()) return 0;
                else throw UniversityError("Action must be C or R");
            } else if (option == 3) {
                std::string action = readLine("Search by national ID (S) or list all (L): ");
                if (action == "S" || action == "s") {
                    std::string id = readLine("National ID: ");
                    const Student* s = system.searchStudent(id);
                    if (s) std::cout << *s << '\n';
                    else std::cout << "Student not found.\n";
                } else if (action == "L" || action == "l") system.printStudents(std::cout);
                else throw UniversityError("Choose S or L");
            } else if (option == 4) {
                int code = askMajor();
                if (code < 0) break;
                Section sections[5];
                int count = 0;
                system.buildSections(code, sections, 5, count);
                if (count == 0) std::cout << "No confirmed students for this major.\n";
                for (int i = 0; i < count; ++i) {
                    std::cout << "Section " << sections[i].getGroupID() << " (" << sections[i].getStudentCount() << " students)\n";
                    for (int j = 0; j < sections[i].getStudentCount(); ++j)
                        std::cout << "  " << sections[i].getStudent(j) << '\n';
                }
            } else if (option == 5) system.printMajorReport(std::cout);
            else if (option == 6) {
                std::string id = readLine("Student national ID: ");
                std::string type = readLine("National card (N) or diploma (D): ");
                if (type == "N" || type == "n") {
                    std::string card = readLine("Card national ID: ");
                    system.addDocument(id, new NationalCard(card));
                } else if (type == "D" || type == "d") {
                    int year;
                    double gpa;
                    if (!readNumber("GPA: ", gpa) || !std::isfinite(gpa) || gpa < 0 || gpa > 20)
                        throw UniversityError("GPA must be a number between 0 and 20");
                    if (!readInt("Graduation year: ", year) || (year != 1404 && year != 1405))
                        throw UniversityError("Graduation year must be 1404 or 1405");
                    system.addDocument(id, new Diploma(gpa, year));
                } else throw UniversityError("Choose N or D");
                std::cout << "Document saved.\n";
            } else if (option == 7) {
                system.allocateDorms();
                for (int i = 0; i < 2; ++i) {
                    const Dormitory& dorm = system.getDormitory(i == 0 ? M : F);
                    std::cout << dorm.getName() << "\nAccepted:\n";
                    for (const auto& id : dorm.getAccepted()) std::cout << "  " << id << '\n';
                    std::cout << "Waiting list:\n";
                    for (const auto& id : dorm.getWaiting()) std::cout << "  " << id << '\n';
                }
            } else if (option == 0) running = false;
            else std::cout << "Unknown option. Please choose 0-7.\n";
        } catch (const UniversityError& error) {
            std::cout << "Error: " << error.getMessage() << '\n';
        }
          if (std::cin.eof()) {
            running = false;
        }
    }
    std::cout << "Goodbye.\n";
    return 0;
}

catch (const InputEnded&)
{
    std::cout << "\nInput ended. Goodbye.\n";
    return 0;
}
