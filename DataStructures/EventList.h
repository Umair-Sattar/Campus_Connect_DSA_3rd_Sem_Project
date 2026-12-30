#ifndef EVENT_LIST_H
#define EVENT_LIST_H

#include"../Classes/Event.h"

class EventNode
{
private:
    Event data;
    EventNode* next;

public:
    EventNode(const Event& data);

    Event* getData();
    EventNode* getNext() const;
    void setNext(EventNode* next);
};

class EventList
{
private:
    EventNode* first;
    EventNode* last;
    int size;

public:
    EventList();
    ~EventList();

    EventList(const EventList&) = delete;
    EventList& operator=(const EventList&) = delete;

    Event* insert(const Event& event);
    Event* searchById(int eventId) const;
    bool isEmpty() const;
    int getSize() const;
    EventNode* getFirst() const;
    EventNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

EventNode::EventNode(const Event& data)
{
    this->data = data;
    next = nullptr;
}

Event* EventNode::getData()
{
    return &data;
}

EventNode* EventNode::getNext() const
{
    return next;
}

void EventNode::setNext(EventNode* next)
{
    this->next = next;
}

EventList::EventList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

EventList::~EventList()
{
    clear();
}

Event* EventList::insert(const Event& event)
{
    if (searchById(event.getEventId()) != nullptr)
    {
        return nullptr;
    }

    EventNode* newNode = new EventNode(event);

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

Event* EventList::searchById(int eventId) const
{
    EventNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getEventId() == eventId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool EventList::isEmpty() const
{
    return first == nullptr;
}

int EventList::getSize() const
{
    return size;
}

EventNode* EventList::getFirst() const
{
    return first;
}

EventNode* EventList::getLast() const
{
    return last;
}

void EventList::clear()
{
    EventNode* current = first;

    while (current != nullptr)
    {
        EventNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void EventList::display() const
{
    if (isEmpty())
    {
        cout << "No events found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(94) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(10) << " ID"
        << '|' << setw(34) << " Name"
        << '|' << setw(18) << " Date"
        << '|' << setw(14) << " Capacity"
        << '|' << setw(14) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(94) << "" << '+'
        << setfill(' ') << endl;

    EventNode* current = first;

    while (current != nullptr)
    {
        Event* event = current->getData();
        cout << left << '|' << setw(10) << event->getEventId()
            << '|' << setw(34) << event->getName()
            << '|' << setw(18) << event->getDate()
            << '|' << setw(14) << event->getCapacity()
            << '|' << setw(14) << event->getStatus()
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(94) << "" << '+'
        << setfill(' ') << endl;
}

#endif
