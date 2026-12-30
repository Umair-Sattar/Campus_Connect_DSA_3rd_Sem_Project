#ifndef RESERVATION_LIST_H
#define RESERVATION_LIST_H

#include"../Classes/Reservation.h"

class ReservationNode
{
private:
    Reservation data;
    ReservationNode* next;

public:
    ReservationNode(const Reservation& data);

    Reservation* getData();
    ReservationNode* getNext() const;
    void setNext(ReservationNode* next);
};

class ReservationList
{
private:
    ReservationNode* first;
    ReservationNode* last;
    int size;

public:
    ReservationList();
    ~ReservationList();

    ReservationList(const ReservationList&) = delete;
    ReservationList& operator=(const ReservationList&) = delete;

    Reservation* insert(const Reservation& reservation);
    Reservation* searchById(int reservationId) const;
    bool isEmpty() const;
    int getSize() const;
    ReservationNode* getFirst() const;
    ReservationNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

ReservationNode::ReservationNode(const Reservation& data)
{
    this->data = data;
    next = nullptr;
}

Reservation* ReservationNode::getData()
{
    return &data;
}

ReservationNode* ReservationNode::getNext() const
{
    return next;
}

void ReservationNode::setNext(ReservationNode* next)
{
    this->next = next;
}

ReservationList::ReservationList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

ReservationList::~ReservationList()
{
    clear();
}

Reservation* ReservationList::insert(const Reservation& reservation)
{
    if (searchById(reservation.getReservationId()) != nullptr)
    {
        return nullptr;
    }

    ReservationNode* newNode = new ReservationNode(reservation);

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

Reservation* ReservationList::searchById(int reservationId) const
{
    ReservationNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getReservationId() == reservationId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool ReservationList::isEmpty() const
{
    return first == nullptr;
}

int ReservationList::getSize() const
{
    return size;
}

ReservationNode* ReservationList::getFirst() const
{
    return first;
}

ReservationNode* ReservationList::getLast() const
{
    return last;
}

void ReservationList::clear()
{
    ReservationNode* current = first;

    while (current != nullptr)
    {
        ReservationNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void ReservationList::display() const
{
    if (isEmpty())
    {
        cout << "No reservations found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(104) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(10) << " ID"
        << '|' << setw(14) << " Requester"
        << '|' << setw(14) << " Facility"
        << '|' << setw(18) << " Date"
        << '|' << setw(12) << " Start"
        << '|' << setw(12) << " End"
        << '|' << setw(18) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(104) << "" << '+'
        << setfill(' ') << endl;

    ReservationNode* current = first;

    while (current != nullptr)
    {
        Reservation* reservation = current->getData();
        cout << left << '|' << setw(10) << reservation->getReservationId()
            << '|' << setw(14) << reservation->getRequesterUserId()
            << '|' << setw(14) << reservation->getFacilityId()
            << '|' << setw(18) << reservation->getBookingDate()
            << '|' << setw(12) << reservation->getStartHour()
            << '|' << setw(12) << reservation->getEndHour()
            << '|' << setw(18) << reservation->getStatus()
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(104) << "" << '+'
        << setfill(' ') << endl;
}

#endif
