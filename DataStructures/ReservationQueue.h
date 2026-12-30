#ifndef RESERVATION_QUEUE_H
#define RESERVATION_QUEUE_H

#include"../Classes/Reservation.h"

class ReservationQueueNode
{
private:
    Reservation* data;
    ReservationQueueNode* next;

public:
    ReservationQueueNode(Reservation* data);

    Reservation* getData() const;
    ReservationQueueNode* getNext() const;
    void setNext(ReservationQueueNode* next);
};

class ReservationQueue
{
private:
    ReservationQueueNode* front;
    ReservationQueueNode* rear;
    int size;

    bool containsId(int reservationId) const;

public:
    ReservationQueue();
    ~ReservationQueue();

    ReservationQueue(const ReservationQueue&) = delete;
    ReservationQueue& operator=(const ReservationQueue&) = delete;

    bool enqueue(Reservation* reservation);
    Reservation* dequeue();
    Reservation* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
};

// Function definitions
ReservationQueueNode::ReservationQueueNode(Reservation* data)
{
    this->data = data;
    next = nullptr;
}

Reservation* ReservationQueueNode::getData() const
{
    return data;
}

ReservationQueueNode* ReservationQueueNode::getNext() const
{
    return next;
}

void ReservationQueueNode::setNext(ReservationQueueNode* next)
{
    this->next = next;
}

ReservationQueue::ReservationQueue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

ReservationQueue::~ReservationQueue()
{
    clear();
}

bool ReservationQueue::containsId(int reservationId) const
{
    ReservationQueueNode* current = front;

    while (current != nullptr)
    {
        if (current->getData()->getReservationId() == reservationId)
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool ReservationQueue::enqueue(Reservation* reservation)
{
    if (reservation == nullptr ||
        containsId(reservation->getReservationId()))
    {
        return false;
    }

    ReservationQueueNode* newNode = new ReservationQueueNode(reservation);

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->setNext(newNode);
        rear = newNode;
    }

    size++;
    return true;
}

Reservation* ReservationQueue::dequeue()
{
    if (isEmpty())
    {
        return nullptr;
    }

    ReservationQueueNode* nodeToDelete = front;
    Reservation* reservation = front->getData();
    front = front->getNext();
    delete nodeToDelete;
    size--;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    return reservation;
}

Reservation* ReservationQueue::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return front->getData();
}

bool ReservationQueue::isEmpty() const
{
    return front == nullptr;
}

int ReservationQueue::getSize() const
{
    return size;
}

void ReservationQueue::clear()
{
    while (!isEmpty())
    {
        dequeue();
    }

    rear = nullptr;
    size = 0;
}

#endif
