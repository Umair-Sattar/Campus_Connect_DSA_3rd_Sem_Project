#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include<string>

using namespace std;

class Department
{
private:
    int departmentId;
    string name;
    string description;

public:
    Department();
    Department(int departmentId, const string& name,
        const string& description);

    int getDepartmentId() const;
    string getName() const;
    string getDescription() const;

    void setDepartmentId(int departmentId);
    void setName(const string& name);
    void setDescription(const string& description);
};

// Function definitions
Department::Department()
{
    departmentId = 0;
    name = "";
    description = "";
}

Department::Department(int departmentId, const string& name,
    const string& description)
{
    this->departmentId = departmentId;
    this->name = name;
    this->description = description;
}

int Department::getDepartmentId() const
{
    return departmentId;
}

string Department::getName() const
{
    return name;
}

string Department::getDescription() const
{
    return description;
}

void Department::setDepartmentId(int departmentId)
{
    this->departmentId = departmentId;
}

void Department::setName(const string& name)
{
    this->name = name;
}

void Department::setDescription(const string& description)
{
    this->description = description;
}

#endif
