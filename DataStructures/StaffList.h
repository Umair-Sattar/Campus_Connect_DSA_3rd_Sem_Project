#ifndef STAFF_LIST_H
#define STAFF_LIST_H

#include"../Classes/Staff.h"

class StaffNode
{
private:
    Staff data;
    StaffNode* next;

public:
    StaffNode(const Staff& data);

    Staff* getData();
    StaffNode* getNext() const;
    void setNext(StaffNode* next);
};

class StaffList
{
private:
    StaffNode* first;
    StaffNode* last;
    int size;

public:
    StaffList();
    ~StaffList();

    StaffList(const StaffList&) = delete;
    StaffList& operator=(const StaffList&) = delete;

    Staff* insert(const Staff& staff);
    Staff* searchById(int staffId) const;
    bool isEmpty() const;
    int getSize() const;
    StaffNode* getFirst() const;
    StaffNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

StaffNode::StaffNode(const Staff& data)
{
    this->data = data;
    next = nullptr;
}

Staff* StaffNode::getData()
{
    return &data;
}

StaffNode* StaffNode::getNext() const
{
    return next;
}

void StaffNode::setNext(StaffNode* next)
{
    this->next = next;
}

StaffList::StaffList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

StaffList::~StaffList()
{
    clear();
}

Staff* StaffList::insert(const Staff& staff)
{
    if (searchById(staff.getStaffId()) != nullptr)
    {
        return nullptr;
    }

    StaffNode* newNode = new StaffNode(staff);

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

Staff* StaffList::searchById(int staffId) const
{
    StaffNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getStaffId() == staffId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool StaffList::isEmpty() const
{
    return first == nullptr;
}

int StaffList::getSize() const
{
    return size;
}

StaffNode* StaffList::getFirst() const
{
    return first;
}

StaffNode* StaffList::getLast() const
{
    return last;
}

void StaffList::clear()
{
    StaffNode* current = first;

    while (current != nullptr)
    {
        StaffNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void StaffList::display() const
{
    if (isEmpty())
    {
        cout << "No staff found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(128) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(8) << " ID"
        << '|' << setw(24) << " Full Name"
        << '|' << setw(12) << " Department"
        << '|' << setw(22) << " Designation"
        << '|' << setw(28) << " Email"
        << '|' << setw(18) << " Phone"
        << '|' << setw(10) << " Active" << '|' << endl;
    cout << '+' << setfill('-') << setw(128) << "" << '+'
        << setfill(' ') << endl;

    StaffNode* current = first;

    while (current != nullptr)
    {
        Staff* staff = current->getData();
        cout << left << '|' << setw(8) << staff->getStaffId()
            << '|' << setw(24) << staff->getFullName()
            << '|' << setw(12) << staff->getDepartmentId()
            << '|' << setw(22) << staff->getDesignation()
            << '|' << setw(28) << staff->getEmail()
            << '|' << setw(18) << staff->getPhone()
            << '|' << setw(10) << (staff->getIsActive() ? "Yes" : "No")
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(128) << "" << '+'
        << setfill(' ') << endl;
}

#endif
