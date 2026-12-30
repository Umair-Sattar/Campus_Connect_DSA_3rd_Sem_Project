#ifndef STAFF_H
#define STAFF_H

#include<string>

using namespace std;

class Staff
{
private:
    int staffId;
    string fullName;
    int departmentId;
    string designation;
    string email;
    string phone;
    bool isActive;

public:
    Staff();
    Staff(int staffId, const string& fullName, int departmentId,
        const string& designation, const string& email,
        const string& phone, bool isActive);

    int getStaffId() const;
    string getFullName() const;
    int getDepartmentId() const;
    string getDesignation() const;
    string getEmail() const;
    string getPhone() const;
    bool getIsActive() const;

    void setStaffId(int staffId);
    void setFullName(const string& fullName);
    void setDepartmentId(int departmentId);
    void setDesignation(const string& designation);
    void setEmail(const string& email);
    void setPhone(const string& phone);
    void setIsActive(bool isActive);
};

// Function definitions
Staff::Staff()
{
    staffId = 0;
    fullName = "";
    departmentId = 0;
    designation = "";
    email = "";
    phone = "";
    isActive = false;
}

Staff::Staff(int staffId, const string& fullName, int departmentId,
    const string& designation, const string& email,
    const string& phone, bool isActive)
{
    this->staffId = staffId;
    this->fullName = fullName;
    this->departmentId = departmentId;
    this->designation = designation;
    this->email = email;
    this->phone = phone;
    this->isActive = isActive;
}

int Staff::getStaffId() const
{
    return staffId;
}

string Staff::getFullName() const
{
    return fullName;
}

int Staff::getDepartmentId() const
{
    return departmentId;
}

string Staff::getDesignation() const
{
    return designation;
}

string Staff::getEmail() const
{
    return email;
}

string Staff::getPhone() const
{
    return phone;
}

bool Staff::getIsActive() const
{
    return isActive;
}

void Staff::setStaffId(int staffId)
{
    this->staffId = staffId;
}

void Staff::setFullName(const string& fullName)
{
    this->fullName = fullName;
}

void Staff::setDepartmentId(int departmentId)
{
    this->departmentId = departmentId;
}

void Staff::setDesignation(const string& designation)
{
    this->designation = designation;
}

void Staff::setEmail(const string& email)
{
    this->email = email;
}

void Staff::setPhone(const string& phone)
{
    this->phone = phone;
}

void Staff::setIsActive(bool isActive)
{
    this->isActive = isActive;
}

#endif
