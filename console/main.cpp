#include "../core/UniversitySystem.h"
#include "../core/UniversityError.h"

#include <iostream>
#include <limits>
#include <string>

namespace {
bool readInt(const std::string& prompt, int& value)
{
    std::cout << prompt;
    if (std::cin >> value) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
    if (std::cin.eof()) return false;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid number. Please try again.\n";
    return false;
}

std::string readLine(const std::string& prompt)
{
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

int askMajor()
{
    int code;
    while (true) {
        std::cout << "Available majors: 11 (Computer Engineering), 12 (Electrical Engineering), 13 (Mechanical Engineering)\n";
        if (readInt("Major code: ", code)) return code;
        if (std::cin.eof()) return -1;
    }
}
}

int main()
{
    UniversitySystem system;
    bool running = true;
    while (running) {
        std::cout << "\n=== SRTTU Lavizan - University Intake System (405) ===\n"
                  << "1. Register Student\n2. Confirm / Reject Student\n"
                  << "3. Search & List Students\n4. Build & Show Sections\n"
                  << "5. Major Report\n0. Exit\n";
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
            else if (option == 0) running = false;
            else std::cout << "Unknown option. Please choose 0-5.\n";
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
