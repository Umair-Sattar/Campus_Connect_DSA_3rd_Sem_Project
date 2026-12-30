#ifndef REGISTRATION_QUEUE_H
#define REGISTRATION_QUEUE_H

#include"../Classes/EventRegistration.h"

class RegistrationQueueNode
{
private:
    EventRegistration* data;
    RegistrationQueueNode* next;

public:
    RegistrationQueueNode(EventRegistration* data);

    EventRegistration* getData() const;
    RegistrationQueueNode* getNext() const;
    void setNext(RegistrationQueueNode* next);
};

class RegistrationQueue
{
private:
    RegistrationQueueNode* front;
    RegistrationQueueNode* rear;
    int size;

    bool containsId(int registrationId) const;

public:
    RegistrationQueue();
    ~RegistrationQueue();

    RegistrationQueue(const RegistrationQueue&) = delete;
    RegistrationQueue& operator=(const RegistrationQueue&) = delete;

    bool enqueue(EventRegistration* registration);
    EventRegistration* dequeue();
    EventRegistration* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
};

// Function definitions
RegistrationQueueNode::RegistrationQueueNode(EventRegistration* data)
{
    this->data = data;
    next = nullptr;
}

EventRegistration* RegistrationQueueNode::getData() const
{
    return data;
}

RegistrationQueueNode* RegistrationQueueNode::getNext() const
{
    return next;
}

void RegistrationQueueNode::setNext(RegistrationQueueNode* next)
{
    this->next = next;
}

RegistrationQueue::RegistrationQueue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

RegistrationQueue::~RegistrationQueue()
{
    clear();
}

bool RegistrationQueue::containsId(int registrationId) const
{
    RegistrationQueueNode* current = front;

    while (current != nullptr)
    {
        if (current->getData()->getRegistrationId() == registrationId)
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool RegistrationQueue::enqueue(EventRegistration* registration)
{
    if (registration == nullptr ||
        containsId(registration->getRegistrationId()))
    {
        return false;
    }

    RegistrationQueueNode* newNode =
        new RegistrationQueueNode(registration);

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

EventRegistration* RegistrationQueue::dequeue()
{
    if (isEmpty())
    {
        return nullptr;
    }

    RegistrationQueueNode* nodeToDelete = front;
    EventRegistration* registration = front->getData();
    front = front->getNext();
    delete nodeToDelete;
    size--;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    return registration;
}

EventRegistration* RegistrationQueue::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return front->getData();
}

bool RegistrationQueue::isEmpty() const
{
    return front == nullptr;
}

int RegistrationQueue::getSize() const
{
    return size;
}

void RegistrationQueue::clear()
{
    while (!isEmpty())
    {
        dequeue();
    }

    rear = nullptr;
    size = 0;
}

#endif
