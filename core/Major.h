#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major
{
private:
    int majorCode;
    std::string majorName;
    int capacity;

public:
    Major();

    Major(int code, const std::string& name, int cap);

    void setMajorCode(int code);
    int getMajorCode() const;

    void setMajorName(const std::string& name);
    std::string getMajorName() const;

    void setCapacity(int cap);
    int getCapacity() const;
};

#endif