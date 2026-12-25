# SRTTU Lavizan — Phase 2

C++11 console system for student intake, class grouping and Lavizan dormitory allocation.

## Build and Run

From this directory on macOS or Linux:

```sh
mkdir -p build
clang++ -std=c++11 -Wall -Wextra -pedantic core/*.cpp console/main.cpp -o build/dormitory
./build/dormitory
```

Use a nonempty employee code and the demo password `admin`. This is a classroom demonstration login.

## Features

- Phase 1 registration, confirmation/rejection, search, class groups and major reports.
- Abstract Person and Document classes with derived Student, Employee, NationalCard and Diploma.
- Add a national card and diploma using menu option 6. Confirmation requires both documents to be valid.
- National card ID must match the student ID number. Diploma GPA must be 12–20 and graduation year 1404 or 1405.
- Student storage grows dynamically. Student documents are deep copied, and Student and UniversitySystem implement the Rule of Three.
- Option 7 allocates confirmed applicants by ascending entrance rank to Lavizan-Boys and Lavizan-Girls, each with 20 places. Remaining applicants enter the waiting list. Ties use registration order. Run allocation again after changing student status.
- InvalidInputError, NotFoundError and OperationError derive from UniversityError.

## Tests

```sh
clang++ -std=c++11 -Wall -Wextra -pedantic core/*.cpp tests/phase2_test.cpp -o build/phase2_test
./build/phase2_test
```

The test covers document requirements, dynamic growth, deep copying, allocation order, capacity and waiting lists.

## Team

| Member | Student number | Work split |
| --- | --- | --- |
| Fatemeh | 4041231032 | Person, Employee, Document, NationalCard, Diploma, Student, README |
| Sadra | 4041231093 | Error hierarchy, UniversitySystem, Dormitory, console integration |

## Class relationships

```mermaid
classDiagram
    Person <|-- Student
    Person <|-- Employee
    Document <|-- NationalCard
    Document <|-- Diploma
    Student *-- Document : owns up to 2
    UniversityError <|-- InvalidInputError
    UniversityError <|-- NotFoundError
    UniversityError <|-- OperationError
    UniversitySystem *-- Student
    UniversitySystem *-- Dormitory
```

## Development Status

Phase 2 is being developed and integrated by the team. The final build and complete feature tests will be performed after both members' changes are integrated.