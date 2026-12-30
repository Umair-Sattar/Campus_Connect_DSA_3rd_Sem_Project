#ifndef COMPLAINT_PRIORITY_QUEUE_H
#define COMPLAINT_PRIORITY_QUEUE_H

#include"../Classes/Complaint.h"

class ComplaintPriorityNode
{
private:
    Complaint* data;
    ComplaintPriorityNode* next;

public:
    ComplaintPriorityNode(Complaint* data);

    Complaint* getData() const;
    ComplaintPriorityNode* getNext() const;
    void setNext(ComplaintPriorityNode* next);
};

class ComplaintPriorityQueue
{
private:
    ComplaintPriorityNode* front;
    int size;

    bool comesBefore(Complaint* firstComplaint,
        Complaint* secondComplaint) const;
    bool containsId(int complaintId) const;

public:
    ComplaintPriorityQueue();
    ~ComplaintPriorityQueue();

    ComplaintPriorityQueue(const ComplaintPriorityQueue&) = delete;
    ComplaintPriorityQueue& operator=(const ComplaintPriorityQueue&) = delete;

    bool insert(Complaint* complaint);
    Complaint* extractHighest();
    Complaint* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

ComplaintPriorityNode::ComplaintPriorityNode(Complaint* data)
{
    this->data = data;
    next = nullptr;
}

Complaint* ComplaintPriorityNode::getData() const
{
    return data;
}

ComplaintPriorityNode* ComplaintPriorityNode::getNext() const
{
    return next;
}

void ComplaintPriorityNode::setNext(ComplaintPriorityNode* next)
{
    this->next = next;
}

ComplaintPriorityQueue::ComplaintPriorityQueue()
{
    front = nullptr;
    size = 0;
}

ComplaintPriorityQueue::~ComplaintPriorityQueue()
{
    clear();
}

bool ComplaintPriorityQueue::comesBefore(Complaint* firstComplaint,
    Complaint* secondComplaint) const
{
    if (firstComplaint->getPriority() > secondComplaint->getPriority())
    {
        return true;
    }

    if (firstComplaint->getPriority() == secondComplaint->getPriority() &&
        firstComplaint->getComplaintId() < secondComplaint->getComplaintId())
    {
        return true;
    }

    return false;
}

bool ComplaintPriorityQueue::containsId(int complaintId) const
{
    ComplaintPriorityNode* current = front;

    while (current != nullptr)
    {
        if (current->getData()->getComplaintId() == complaintId)
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool ComplaintPriorityQueue::insert(Complaint* complaint)
{
    if (complaint == nullptr || containsId(complaint->getComplaintId()))
    {
        return false;
    }

    ComplaintPriorityNode* newNode = new ComplaintPriorityNode(complaint);

    if (front == nullptr || comesBefore(complaint, front->getData()))
    {
        newNode->setNext(front);
        front = newNode;
    }
    else
    {
        ComplaintPriorityNode* current = front;

        while (current->getNext() != nullptr &&
            !comesBefore(complaint, current->getNext()->getData()))
        {
            current = current->getNext();
        }

        newNode->setNext(current->getNext());
        current->setNext(newNode);
    }

    size++;
    return true;
}

Complaint* ComplaintPriorityQueue::extractHighest()
{
    if (isEmpty())
    {
        return nullptr;
    }

    ComplaintPriorityNode* nodeToDelete = front;
    Complaint* complaint = front->getData();
    front = front->getNext();
    delete nodeToDelete;
    size--;
    return complaint;
}

Complaint* ComplaintPriorityQueue::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return front->getData();
}

bool ComplaintPriorityQueue::isEmpty() const
{
    return front == nullptr;
}

int ComplaintPriorityQueue::getSize() const
{
    return size;
}

void ComplaintPriorityQueue::clear()
{
    ComplaintPriorityNode* current = front;

    while (current != nullptr)
    {
        ComplaintPriorityNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    front = nullptr;
    size = 0;
}

void ComplaintPriorityQueue::display() const
{
    if (isEmpty())
    {
        cout << "Complaint priority queue is empty." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(111) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(12) << " Complaint ID"
        << '|' << setw(12) << " Student ID"
        << '|' << setw(12) << " Priority"
        << '|' << setw(18) << " Category"
        << '|' << setw(36) << " Description"
        << '|' << setw(16) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(111) << "" << '+'
        << setfill(' ') << endl;

    ComplaintPriorityNode* current = front;

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();
        cout << left << '|' << setw(12) << complaint->getComplaintId()
            << '|' << setw(12) << complaint->getStudentId()
            << '|' << setw(12) << complaint->getPriority()
            << '|' << setw(18) << complaint->getCategory()
            << '|' << setw(36) << complaint->getDescription()
            << '|' << setw(16) << complaint->getStatus()
            << '|' << endl;

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(111) << "" << '+'
        << setfill(' ') << endl;
}

#endif
