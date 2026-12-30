#ifndef EVENT_REGISTRATION_H
#define EVENT_REGISTRATION_H

#include<string>

using namespace std;

class EventRegistration
{
private:
    int registrationId;
    int eventId;
    int studentId;
    string status;

public:
    EventRegistration();
    EventRegistration(int registrationId, int eventId, int studentId,
        const string& status);

    int getRegistrationId() const;
    int getEventId() const;
    int getStudentId() const;
    string getStatus() const;

    void setRegistrationId(int registrationId);
    void setEventId(int eventId);
    void setStudentId(int studentId);
    void setStatus(const string& status);
};

// Function definitions
EventRegistration::EventRegistration()
{
    registrationId = 0;
    eventId = 0;
    studentId = 0;
    status = "";
}

EventRegistration::EventRegistration(int registrationId, int eventId,
    int studentId, const string& status)
{
    this->registrationId = registrationId;
    this->eventId = eventId;
    this->studentId = studentId;
    this->status = status;
}

int EventRegistration::getRegistrationId() const
{
    return registrationId;
}

int EventRegistration::getEventId() const
{
    return eventId;
}

int EventRegistration::getStudentId() const
{
    return studentId;
}

string EventRegistration::getStatus() const
{
    return status;
}

void EventRegistration::setRegistrationId(int registrationId)
{
    this->registrationId = registrationId;
}

void EventRegistration::setEventId(int eventId)
{
    this->eventId = eventId;
}

void EventRegistration::setStudentId(int studentId)
{
    this->studentId = studentId;
}

void EventRegistration::setStatus(const string& status)
{
    this->status = status;
}

#endif
