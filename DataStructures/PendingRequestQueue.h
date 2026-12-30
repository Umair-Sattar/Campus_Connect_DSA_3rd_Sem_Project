#ifndef PENDING_REQUEST_QUEUE_H
#define PENDING_REQUEST_QUEUE_H

#include"../Classes/Request.h"

class PendingRequestNode
{
private:
    Request* data;
    PendingRequestNode* next;

public:
    PendingRequestNode(Request* data);

    Request* getData() const;
    PendingRequestNode* getNext() const;
    void setNext(PendingRequestNode* next);
};

class PendingRequestQueue
{
private:
    PendingRequestNode* front;
    PendingRequestNode* rear;
    int size;

    bool containsId(int requestId) const;

public:
    PendingRequestQueue();
    ~PendingRequestQueue();

    PendingRequestQueue(const PendingRequestQueue&) = delete;
    PendingRequestQueue& operator=(const PendingRequestQueue&) = delete;

    bool enqueue(Request* request);
    Request* dequeue();
    Request* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
};

// Function definitions
PendingRequestNode::PendingRequestNode(Request* data)
{
    this->data = data;
    next = nullptr;
}

Request* PendingRequestNode::getData() const
{
    return data;
}

PendingRequestNode* PendingRequestNode::getNext() const
{
    return next;
}

void PendingRequestNode::setNext(PendingRequestNode* next)
{
    this->next = next;
}

PendingRequestQueue::PendingRequestQueue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

PendingRequestQueue::~PendingRequestQueue()
{
    clear();
}

bool PendingRequestQueue::containsId(int requestId) const
{
    PendingRequestNode* current = front;

    while (current != nullptr)
    {
        if (current->getData()->getRequestId() == requestId)
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool PendingRequestQueue::enqueue(Request* request)
{
    if (request == nullptr || containsId(request->getRequestId()))
    {
        return false;
    }

    PendingRequestNode* newNode = new PendingRequestNode(request);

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

Request* PendingRequestQueue::dequeue()
{
    if (isEmpty())
    {
        return nullptr;
    }

    PendingRequestNode* nodeToDelete = front;
    Request* request = front->getData();
    front = front->getNext();
    delete nodeToDelete;
    size--;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    return request;
}

Request* PendingRequestQueue::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return front->getData();
}

bool PendingRequestQueue::isEmpty() const
{
    return front == nullptr;
}

int PendingRequestQueue::getSize() const
{
    return size;
}

void PendingRequestQueue::clear()
{
    while (!isEmpty())
    {
        dequeue();
    }

    rear = nullptr;
    size = 0;
}

#endif
