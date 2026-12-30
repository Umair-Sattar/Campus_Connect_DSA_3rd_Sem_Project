#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include"../Classes/Student.h"

class StudentNode
{
private:
    Student data;
    StudentNode* next;

public:
    StudentNode(const Student& data);

    Student* getData();
    StudentNode* getNext() const;
    void setNext(StudentNode* next);
};

class StudentList
{
private:
    StudentNode* first;
    StudentNode* last;
    int size;

public:
    StudentList();
    ~StudentList();

    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;

    bool insert(const Student& student);
    Student* searchById(int studentId) const;
    bool deleteById(int studentId);
    bool isEmpty() const;
    int getSize() const;
    StudentNode* getFirst() const;
    StudentNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

StudentNode::StudentNode(const Student& data)
{
    this->data = data;
    next = nullptr;
}

Student* StudentNode::getData()
{
    return &data;
}

StudentNode* StudentNode::getNext() const
{
    return next;
}

void StudentNode::setNext(StudentNode* next)
{
    this->next = next;
}

StudentList::StudentList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

StudentList::~StudentList()
{
    clear();
}

bool StudentList::insert(const Student& student)
{
    if (searchById(student.getStudentId()) != nullptr)
    {
        return false;
    }

    StudentNode* newNode = new StudentNode(student);

    if (isEmpty())
    {
        first = newNode;
        last = newNode;
    }
    else
    {
        last->setNext(newNode);
        last = newNode;
    }

    size++;
    return true;
}

Student* StudentList::searchById(int studentId) const
{
    StudentNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getStudentId() == studentId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool StudentList::deleteById(int studentId)
{
    StudentNode* current = first;
    StudentNode* previous = nullptr;

    while (current != nullptr &&
        current->getData()->getStudentId() != studentId)
    {
        previous = current;
        current = current->getNext();
    }

    if (current == nullptr)
    {
        return false;
    }

    if (previous == nullptr)
    {
        first = current->getNext();
    }
    else
    {
        previous->setNext(current->getNext());
    }

    if (current == last)
    {
        last = previous;
    }

    delete current;
    size--;

    if (first == nullptr)
    {
        last = nullptr;
    }

    return true;
}

bool StudentList::isEmpty() const
{
    return first == nullptr;
}

int StudentList::getSize() const
{
    return size;
}

StudentNode* StudentList::getFirst() const
{
    return first;
}

StudentNode* StudentList::getLast() const
{
    return last;
}

void StudentList::clear()
{
    StudentNode* current = first;

    while (current != nullptr)
    {
        StudentNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void StudentList::display() const
{
    if (isEmpty())
    {
        cout << "No students found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(8) << " ID"
        << '|' << setw(18) << " Registration"
        << '|' << setw(24) << " Full Name"
        << '|' << setw(12) << " Department"
        << '|' << setw(10) << " Semester"
        << '|' << setw(28) << " Email"
        << '|' << setw(16) << " Phone"
        << '|' << setw(10) << " Active" << '|' << endl;
    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;

    StudentNode* current = first;

    while (current != nullptr)
    {
        Student* student = current->getData();
        cout << left << '|' << setw(8) << student->getStudentId()
            << '|' << setw(18) << student->getRegistrationNo()
            << '|' << setw(24) << student->getFullName()
            << '|' << setw(12) << student->getDepartmentId()
            << '|' << setw(10) << student->getSemester()
            << '|' << setw(28) << student->getEmail()
            << '|' << setw(16) << student->getPhone()
            << '|' << setw(10)
            << (student->getIsActive() ? "Yes" : "No")
            << '|' << endl;

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;
}

#endif
