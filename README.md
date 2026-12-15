# SRTTU Intake System - Phase 1

Console implementation for the first phase of the dormitory intake project.

## Open in VS Code

Open the `dormitory` folder in VS Code (`File > Open Folder...`). The C++ source files are in `core/` and the console entry point is in `console/main.cpp`.

## Build and run

The provided VS Code tasks use `clang++` and C++11. On macOS, install the Xcode Command Line Tools if `clang++` is unavailable:

```sh
xcode-select --install
```

In VS Code, choose **Terminal > Run Build Task** to compile, or choose **Terminal > Run Task > Run Phase 1** to compile and start the program.

To build manually from this folder:

```sh
mkdir -p build
clang++ -std=c++11 -Wall -Wextra -pedantic core/*.cpp console/main.cpp -o build/dormitory
./build/dormitory
```

## Phase 1 features

- Register students with input validation and fixed major capacities.
- Confirm or reject registered students and generate student IDs on confirmation.
- Search by national ID and list students.
- Sort confirmed students by entrance rank and place them in fixed-size sections.
- Show confirmed-student count, average rank, and best rank for each major.

The implementation uses fixed-size arrays and does not include inheritance, dynamic allocation, documents, dorm allocation, CSV storage, or a graphical interface, as required for Phase 1.

## Team members and work split

Fill in the actual names and student numbers before submitting.

| Member | Student number | Work completed |
| --- | --- | --- |
| Fatemeh | 4041231032 | `Student`, `Major`, `Section`, and `UniversityError` base classes |
| Sadra | 4041231093 | `UniversitySystem` and the console menu in `main.cpp` |

## Class diagram

```mermaid
classDiagram
    class Student {
      -string nationalID
      -string fullName
      -Gender gender
      -string phoneNumber
      -int entranceRank
      -int majorCode
      -Status status
      -string studentID
      +operator==(Student) bool
      +operator<(Student) bool
      +generateStudentID(int) string
    }
    class Major {
      -int majorCode
      -string majorName
      -int capacity
    }
    class Section {
      -string groupID
      -Student students[20]
      -int studentCount
      +operator+=(Student) Section&
    }
    class UniversityError {
      -string message
      +getMessage() string
    }
    class UniversitySystem {
      -Major majors[3]
      -Student students[100]
      -int studentCount
      +registerStudent(Student) void
      +confirmStudent(string) void
      +rejectStudent(string) void
      +buildSections(int) void
      +printMajorReport(ostream) void
    }
    UniversitySystem o-- Major : stores 3
    UniversitySystem o-- Student : stores up to 100
    Section o-- Student : stores up to 20
    UniversitySystem ..> UniversityError : throws
    Section ..> UniversityError : throws
```
