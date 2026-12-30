#ifndef DEPARTMENT_LIST_H
#define DEPARTMENT_LIST_H

#include"../Classes/Department.h"

class DepartmentNode
{
private:
    Department data;
    DepartmentNode* next;

public:
    DepartmentNode(const Department& data);

    Department* getData();
    DepartmentNode* getNext() const;
    void setNext(DepartmentNode* next);
};

class DepartmentList
{
private:
    DepartmentNode* first;
    DepartmentNode* last;
    int size;

    bool sameText(const string& firstText, const string& secondText) const;

public:
    DepartmentList();
    ~DepartmentList();

    DepartmentList(const DepartmentList&) = delete;
    DepartmentList& operator=(const DepartmentList&) = delete;

    Department* insert(const Department& department);
    Department* searchById(int departmentId) const;
    Department* searchByName(const string& name) const;
    bool isEmpty() const;
    int getSize() const;
    DepartmentNode* getFirst() const;
    DepartmentNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

DepartmentNode::DepartmentNode(const Department& data)
{
    this->data = data;
    next = nullptr;
}

Department* DepartmentNode::getData()
{
    return &data;
}

DepartmentNode* DepartmentNode::getNext() const
{
    return next;
}

void DepartmentNode::setNext(DepartmentNode* next)
{
    this->next = next;
}

DepartmentList::DepartmentList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

DepartmentList::~DepartmentList()
{
    clear();
}

bool DepartmentList::sameText(const string& firstText,
    const string& secondText) const
{
    if (firstText.length() != secondText.length())
    {
        return false;
    }

    for (int index = 0; index < static_cast<int>(firstText.length()); index++)
    {
        char firstCharacter = firstText.at(index);
        char secondCharacter = secondText.at(index);

        if (firstCharacter >= 'A' && firstCharacter <= 'Z')
        {
            firstCharacter = firstCharacter + ('a' - 'A');
        }

        if (secondCharacter >= 'A' && secondCharacter <= 'Z')
        {
            secondCharacter = secondCharacter + ('a' - 'A');
        }

        if (firstCharacter != secondCharacter)
        {
            return false;
        }
    }

    return true;
}

Department* DepartmentList::insert(const Department& department)
{
    if (searchById(department.getDepartmentId()) != nullptr)
    {
        return nullptr;
    }

    DepartmentNode* newNode = new DepartmentNode(department);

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
    return newNode->getData();
}

Department* DepartmentList::searchById(int departmentId) const
{
    DepartmentNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getDepartmentId() == departmentId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

Department* DepartmentList::searchByName(const string& name) const
{
    DepartmentNode* current = first;

    while (current != nullptr)
    {
        if (sameText(current->getData()->getName(), name))
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool DepartmentList::isEmpty() const
{
    return first == nullptr;
}

int DepartmentList::getSize() const
{
    return size;
}

DepartmentNode* DepartmentList::getFirst() const
{
    return first;
}

DepartmentNode* DepartmentList::getLast() const
{
    return last;
}

void DepartmentList::clear()
{
    DepartmentNode* current = first;

    while (current != nullptr)
    {
        DepartmentNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void DepartmentList::display() const
{
    if (isEmpty())
    {
        cout << "No departments found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(84) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(12) << " ID"
        << '|' << setw(28) << " Name"
        << '|' << setw(42) << " Description" << '|' << endl;
    cout << '+' << setfill('-') << setw(84) << "" << '+'
        << setfill(' ') << endl;

    DepartmentNode* current = first;

    while (current != nullptr)
    {
        Department* department = current->getData();
        cout << left << '|' << setw(12) << department->getDepartmentId()
            << '|' << setw(28) << department->getName()
            << '|' << setw(42) << department->getDescription()
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(84) << "" << '+'
        << setfill(' ') << endl;
}

#endif
