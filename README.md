# SRTTU Lavizan - University Intake System (Phase 2)

A C++ console-based university intake and dormitory management system developed for Shahid Rajaee Teacher Training University.

## Project Structure

- `core/` — Core classes and business logic.
- `console/main.cpp` — Console application entry point.
- `.vscode/` — VS Code build and run task configurations.

## Build and Run

The project uses C++11.

### Windows (GCC)

From the project root, run:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic core/*.cpp console/main.cpp -o dormitory.exe
.\dormitory.exe
```

### macOS / Linux (Clang)

```sh
mkdir -p build
clang++ -std=c++11 -Wall -Wextra -pedantic core/*.cpp console/main.cpp -o build/dormitory
./build/dormitory
```

## Phase 1 Features

- Student registration and input validation.
- Student confirmation and rejection.
- Student ID generation.
- Student search and listing.
- Major-based student grouping.
- Admission reports.

## Phase 2 Features

- Abstract `Person` base class.
- `Student` and `Employee` classes derived from `Person`.
- Abstract `Document` class and specialized document types:
  - `NationalCard`
  - `Diploma`
- Document validation for student admission.
- Deep copying of student documents using the Rule of Three.
- Dynamic student management.
- Dormitory allocation and waiting-list management.
- Extended exception handling.

## Team Members and Work Split

| Member | Student number | Work completed / responsibility |
| --- | --- | --- |
| Fatemeh | 4041231032 | `Person`, `Employee`, `Document`, `NationalCard`, `Diploma`, `Student`, and README |
| Sadra | 4041231093 | Derived error classes, `UniversitySystem`, `Dormitory`, and `main.cpp` |

## Class Diagram

The following diagram shows the main class relationships planned for Phase 2. The final integrated diagram may be adjusted to match the completed implementation.

```mermaid
classDiagram
    class Person {
      <<abstract>>
      -string nationalID
      -string fullName
      -string phoneNumber
      +getRole() string*
    }

    class Student {
      -Gender gender
      -int entranceRank
      -int majorCode
      -Status status
      -string studentID
      -Document* docs[2]
      -int documentCount
      +addDocument(Document*) void
      +hasValidDocuments() bool
      +getRole() string
    }

    class Employee {
      -string employeeCode
      +getRole() string
    }

    class Document {
      <<abstract>>
      +getType() string*
      +describe() string*
      +isValid(Student) bool*
      +clone() Document*
    }

    class NationalCard {
      -string nationalID
      +isValid(Student) bool
      +clone() Document*
    }

    class Diploma {
      -double gpa
      -int graduationYear
      +isValid(Student) bool
      +clone() Document*
    }

    class UniversitySystem
    class Dormitory
    class UniversityError
    class InvalidInputError
    class NotFoundError
    class OperationError

    Person <|-- Student
    Person <|-- Employee
    Document <|-- NationalCard
    Document <|-- Diploma
    Student *-- Document : owns up to 2
    UniversityError <|-- InvalidInputError
    UniversityError <|-- NotFoundError
    UniversityError <|-- OperationError
    UniversitySystem --> Student
    UniversitySystem --> Dormitory
```

## Development Status

Phase 2 is being developed and integrated by the team. The final build and complete feature tests will be performed after both members' changes are integrated.