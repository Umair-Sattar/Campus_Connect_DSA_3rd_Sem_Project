#ifndef REQUEST_QUEUE_H
#define REQUEST_QUEUE_H

#include"../Classes/Request.h"

class RequestNode
{
private:
    Request data;
    RequestNode* next;

public:
    RequestNode(const Request& data);

    Request* getData();
    RequestNode* getNext() const;
    void setNext(RequestNode* next);
};

class RequestQueue
{
private:
    RequestNode* front;
    RequestNode* rear;
    int size;

public:
    RequestQueue();
    ~RequestQueue();

    RequestQueue(const RequestQueue&) = delete;
    RequestQueue& operator=(const RequestQueue&) = delete;

    void enqueue(const Request& request);
    bool dequeue(Request& request);
    Request* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

RequestNode::RequestNode(const Request& data)
{
    this->data = data;
    next = nullptr;
}

Request* RequestNode::getData()
{
    return &data;
}

RequestNode* RequestNode::getNext() const
{
    return next;
}

void RequestNode::setNext(RequestNode* next)
{
    this->next = next;
}

RequestQueue::RequestQueue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

RequestQueue::~RequestQueue()
{
    clear();
}

void RequestQueue::enqueue(const Request& request)
{
    RequestNode* newNode = new RequestNode(request);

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
}

bool RequestQueue::dequeue(Request& request)
{
    if (isEmpty())
    {
        return false;
    }

    RequestNode* nodeToDelete = front;
    request = *front->getData();
    front = front->getNext();
    delete nodeToDelete;
    size--;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    return true;
}

Request* RequestQueue::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return front->getData();
}

bool RequestQueue::isEmpty() const
{
    return front == nullptr;
}

int RequestQueue::getSize() const
{
    return size;
}

void RequestQueue::clear()
{
    RequestNode* current = front;

    while (current != nullptr)
    {
        RequestNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    front = nullptr;
    rear = nullptr;
    size = 0;
}

void RequestQueue::display() const
{
    if (isEmpty())
    {
        cout << "Request queue is empty." << endl;
        return;
    }

    cout << setfill('-') << setw(98) << "" << setfill(' ') << endl;
    cout << left
        << setw(12) << "Request ID"
        << setw(14) << "Submitted By"
        << setw(20) << "Request Type"
        << setw(36) << "Description"
        << setw(16) << "Status" << endl;

    RequestNode* current = front;

    while (current != nullptr)
    {
        Request* request = current->getData();
        cout << left
            << setw(12) << request->getRequestId()
            << setw(14) << request->getSubmittedById()
            << setw(20) << request->getRequestType()
            << setw(36) << request->getDescription()
            << setw(16) << request->getStatus()
            << endl;

        current = current->getNext();
    }

    cout << setfill('-') << setw(98) << "" << setfill(' ') << endl;
}

#endif
