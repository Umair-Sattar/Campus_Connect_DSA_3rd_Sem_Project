#ifndef EVENT_REGISTRATION_LIST_H
#define EVENT_REGISTRATION_LIST_H

#include"../Classes/EventRegistration.h"

class EventRegistrationNode
{
private:
    EventRegistration data;
    EventRegistrationNode* next;

public:
    EventRegistrationNode(const EventRegistration& data);

    EventRegistration* getData();
    EventRegistrationNode* getNext() const;
    void setNext(EventRegistrationNode* next);
};

class EventRegistrationList
{
private:
    EventRegistrationNode* first;
    EventRegistrationNode* last;
    int size;

public:
    EventRegistrationList();
    ~EventRegistrationList();

    EventRegistrationList(const EventRegistrationList&) = delete;
    EventRegistrationList& operator=(const EventRegistrationList&) = delete;

    EventRegistration* insert(const EventRegistration& registration);
    EventRegistration* searchById(int registrationId) const;
    bool isEmpty() const;
    int getSize() const;
    EventRegistrationNode* getFirst() const;
    EventRegistrationNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

EventRegistrationNode::EventRegistrationNode(const EventRegistration& data)
{
    this->data = data;
    next = nullptr;
}

EventRegistration* EventRegistrationNode::getData()
{
    return &data;
}

EventRegistrationNode* EventRegistrationNode::getNext() const
{
    return next;
}

void EventRegistrationNode::setNext(EventRegistrationNode* next)
{
    this->next = next;
}

EventRegistrationList::EventRegistrationList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

EventRegistrationList::~EventRegistrationList()
{
    clear();
}

EventRegistration* EventRegistrationList::insert(
    const EventRegistration& registration)
{
    if (searchById(registration.getRegistrationId()) != nullptr)
    {
        return nullptr;
    }

    EventRegistrationNode* newNode =
        new EventRegistrationNode(registration);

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

EventRegistration* EventRegistrationList::searchById(
    int registrationId) const
{
    EventRegistrationNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getRegistrationId() == registrationId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool EventRegistrationList::isEmpty() const
{
    return first == nullptr;
}

int EventRegistrationList::getSize() const
{
    return size;
}

EventRegistrationNode* EventRegistrationList::getFirst() const
{
    return first;
}

EventRegistrationNode* EventRegistrationList::getLast() const
{
    return last;
}

void EventRegistrationList::clear()
{
    EventRegistrationNode* current = first;

    while (current != nullptr)
    {
        EventRegistrationNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void EventRegistrationList::display() const
{
    if (isEmpty())
    {
        cout << "No event registrations found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(18) << " Registration ID"
        << '|' << setw(14) << " Event ID"
        << '|' << setw(14) << " Student ID"
        << '|' << setw(18) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;

    EventRegistrationNode* current = first;

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();
        cout << left << '|' << setw(18)
            << registration->getRegistrationId()
            << '|' << setw(14) << registration->getEventId()
            << '|' << setw(14) << registration->getStudentId()
            << '|' << setw(18) << registration->getStatus()
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;
}

#endif
