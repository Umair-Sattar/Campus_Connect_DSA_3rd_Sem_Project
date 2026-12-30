#ifndef EVENT_H
#define EVENT_H

#include<string>

using namespace std;

class Event
{
private:
    int eventId;
    string name;
    string date;
    int capacity;
    string status;

public:
    Event();
    Event(int eventId, const string& name, const string& date,
        int capacity, const string& status);

    int getEventId() const;
    string getName() const;
    string getDate() const;
    int getCapacity() const;
    string getStatus() const;

    void setEventId(int eventId);
    void setName(const string& name);
    void setDate(const string& date);
    void setCapacity(int capacity);
    void setStatus(const string& status);
};

// Function definitions
Event::Event()
{
    eventId = 0;
    name = "";
    date = "";
    capacity = 0;
    status = "";
}

Event::Event(int eventId, const string& name, const string& date,
    int capacity, const string& status)
{
    this->eventId = eventId;
    this->name = name;
    this->date = date;
    this->capacity = capacity;
    this->status = status;
}

int Event::getEventId() const
{
    return eventId;
}

string Event::getName() const
{
    return name;
}

string Event::getDate() const
{
    return date;
}

int Event::getCapacity() const
{
    return capacity;
}

string Event::getStatus() const
{
    return status;
}

void Event::setEventId(int eventId)
{
    this->eventId = eventId;
}

void Event::setName(const string& name)
{
    this->name = name;
}

void Event::setDate(const string& date)
{
    this->date = date;
}

void Event::setCapacity(int capacity)
{
    this->capacity = capacity;
}

void Event::setStatus(const string& status)
{
    this->status = status;
}

#endif
