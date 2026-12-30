#ifndef COMPLAINT_LIST_H
#define COMPLAINT_LIST_H

#include"../Classes/Complaint.h"

class ComplaintNode
{
private:
    Complaint data;
    ComplaintNode* next;

public:
    ComplaintNode(const Complaint& data);

    Complaint* getData();
    ComplaintNode* getNext() const;
    void setNext(ComplaintNode* next);
};

class ComplaintList
{
private:
    ComplaintNode* first;
    ComplaintNode* last;
    int size;

public:
    ComplaintList();
    ~ComplaintList();

    ComplaintList(const ComplaintList&) = delete;
    ComplaintList& operator=(const ComplaintList&) = delete;

    Complaint* insert(const Complaint& complaint);
    Complaint* searchById(int complaintId) const;
    bool isEmpty() const;
    int getSize() const;
    ComplaintNode* getFirst() const;
    ComplaintNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

ComplaintNode::ComplaintNode(const Complaint& data)
{
    this->data = data;
    next = nullptr;
}

Complaint* ComplaintNode::getData()
{
    return &data;
}

ComplaintNode* ComplaintNode::getNext() const
{
    return next;
}

void ComplaintNode::setNext(ComplaintNode* next)
{
    this->next = next;
}

ComplaintList::ComplaintList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

ComplaintList::~ComplaintList()
{
    clear();
}

Complaint* ComplaintList::insert(const Complaint& complaint)
{
    if (searchById(complaint.getComplaintId()) != nullptr)
    {
        return nullptr;
    }

    ComplaintNode* newNode = new ComplaintNode(complaint);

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

Complaint* ComplaintList::searchById(int complaintId) const
{
    ComplaintNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getComplaintId() == complaintId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool ComplaintList::isEmpty() const
{
    return first == nullptr;
}

int ComplaintList::getSize() const
{
    return size;
}

ComplaintNode* ComplaintList::getFirst() const
{
    return first;
}

ComplaintNode* ComplaintList::getLast() const
{
    return last;
}

void ComplaintList::clear()
{
    ComplaintNode* current = first;

    while (current != nullptr)
    {
        ComplaintNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void ComplaintList::display() const
{
    if (isEmpty())
    {
        cout << "No complaints found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(145) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(10) << " ID"
        << '|' << setw(12) << " Student"
        << '|' << setw(18) << " Category"
        << '|' << setw(32) << " Description"
        << '|' << setw(10) << " Priority"
        << '|' << setw(16) << " Status"
        << '|' << setw(12) << " Staff"
        << '|' << setw(28) << " Resolution" << '|' << endl;
    cout << '+' << setfill('-') << setw(145) << "" << '+'
        << setfill(' ') << endl;

    ComplaintNode* current = first;

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();
        cout << left << '|' << setw(10) << complaint->getComplaintId()
            << '|' << setw(12) << complaint->getStudentId()
            << '|' << setw(18) << complaint->getCategory()
            << '|' << setw(32) << complaint->getDescription()
            << '|' << setw(10) << complaint->getPriority()
            << '|' << setw(16) << complaint->getStatus()
            << '|' << setw(12) << complaint->getAssignedStaffId()
            << '|' << setw(28) << complaint->getResolutionNote()
            << '|' << endl;

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(145) << "" << '+'
        << setfill(' ') << endl;
}

#endif
