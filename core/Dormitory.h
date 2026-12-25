#ifndef DORMITORY_H
#define DORMITORY_H
#include <string>
#include <vector>
class Student;
class Dormitory {
    std::string name;
    int capacity;
    std::vector<std::string> accepted;
    std::vector<std::string> waiting;
public:
    Dormitory(const std::string& name, int capacity);
    void clear();
    void allocate(const Student& student);
    const std::string& getName() const;
    const std::vector<std::string>& getAccepted() const;
    const std::vector<std::string>& getWaiting() const;
};
#endif
