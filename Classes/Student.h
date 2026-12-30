#ifndef STUDENT_H
#define STUDENT_H

#include<string>

using namespace std;

class Student
{
private:
    int studentId;
    string registrationNo;
    string fullName;
    int departmentId;
    int semester;
    string email;
    string phone;
    bool isActive;

public:
    Student();
    Student(int studentId, const string& registrationNo, const string& fullName,
        int departmentId, int semester, const string& email,
        const string& phone, bool isActive);

    int getStudentId() const;
    string getRegistrationNo() const;
    string getFullName() const;
    int getDepartmentId() const;
    int getSemester() const;
    string getEmail() const;
    string getPhone() const;
    bool getIsActive() const;

    void setStudentId(int studentId);
    void setRegistrationNo(const string& registrationNo);
    void setFullName(const string& fullName);
    void setDepartmentId(int departmentId);
    void setSemester(int semester);
    void setEmail(const string& email);
    void setPhone(const string& phone);
    void setIsActive(bool isActive);
};

// Function definitions
Student::Student()
{
    studentId = 0;
    registrationNo = "";
    fullName = "";
    departmentId = 0;
    semester = 0;
    email = "";
    phone = "";
    isActive = false;
}

Student::Student(int studentId, const string& registrationNo,
    const string& fullName, int departmentId, int semester,
    const string& email, const string& phone, bool isActive)
{
    this->studentId = studentId;
    this->registrationNo = registrationNo;
    this->fullName = fullName;
    this->departmentId = departmentId;
    this->semester = semester;
    this->email = email;
    this->phone = phone;
    this->isActive = isActive;
}

int Student::getStudentId() const
{
    return studentId;
}

string Student::getRegistrationNo() const
{
    return registrationNo;
}

string Student::getFullName() const
{
    return fullName;
}

int Student::getDepartmentId() const
{
    return departmentId;
}

int Student::getSemester() const
{
    return semester;
}

string Student::getEmail() const
{
    return email;
}

string Student::getPhone() const
{
    return phone;
}

bool Student::getIsActive() const
{
    return isActive;
}

void Student::setStudentId(int studentId)
{
    this->studentId = studentId;
}

void Student::setRegistrationNo(const string& registrationNo)
{
    this->registrationNo = registrationNo;
}

void Student::setFullName(const string& fullName)
{
    this->fullName = fullName;
}

void Student::setDepartmentId(int departmentId)
{
    this->departmentId = departmentId;
}

void Student::setSemester(int semester)
{
    this->semester = semester;
}

void Student::setEmail(const string& email)
{
    this->email = email;
}

void Student::setPhone(const string& phone)
{
    this->phone = phone;
}

void Student::setIsActive(bool isActive)
{
    this->isActive = isActive;
}

#endif
