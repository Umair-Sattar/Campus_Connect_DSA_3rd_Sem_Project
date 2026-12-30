#ifndef REQUEST_LIST_H
#define REQUEST_LIST_H

#include"../Classes/Request.h"

class RequestListNode
{
private:
    Request data;
    RequestListNode* next;

public:
    RequestListNode(const Request& data);

    Request* getData();
    RequestListNode* getNext() const;
    void setNext(RequestListNode* next);
};

class RequestList
{
private:
    RequestListNode* first;
    RequestListNode* last;
    int size;

public:
    RequestList();
    ~RequestList();

    RequestList(const RequestList&) = delete;
    RequestList& operator=(const RequestList&) = delete;

    Request* insert(const Request& request);
    Request* searchById(int requestId) const;
    bool isEmpty() const;
    int getSize() const;
    RequestListNode* getFirst() const;
    RequestListNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

RequestListNode::RequestListNode(const Request& data)
{
    this->data = data;
    next = nullptr;
}

Request* RequestListNode::getData()
{
    return &data;
}

RequestListNode* RequestListNode::getNext() const
{
    return next;
}

void RequestListNode::setNext(RequestListNode* next)
{
    this->next = next;
}

RequestList::RequestList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

RequestList::~RequestList()
{
    clear();
}

Request* RequestList::insert(const Request& request)
{
    if (searchById(request.getRequestId()) != nullptr)
    {
        return nullptr;
    }

    RequestListNode* newNode = new RequestListNode(request);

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

Request* RequestList::searchById(int requestId) const
{
    RequestListNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getRequestId() == requestId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool RequestList::isEmpty() const
{
    return first == nullptr;
}

int RequestList::getSize() const
{
    return size;
}

RequestListNode* RequestList::getFirst() const
{
    return first;
}

RequestListNode* RequestList::getLast() const
{
    return last;
}

void RequestList::clear()
{
    RequestListNode* current = first;

    while (current != nullptr)
    {
        RequestListNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void RequestList::display() const
{
    if (isEmpty())
    {
        cout << "No requests found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(12) << " Request ID"
        << '|' << setw(16) << " Submitted By"
        << '|' << setw(22) << " Request Type"
        << '|' << setw(32) << " Description"
        << '|' << setw(14) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;

    RequestListNode* current = first;

    while (current != nullptr)
    {
        Request* request = current->getData();
        cout << left << '|' << setw(12) << request->getRequestId()
            << '|' << setw(16) << request->getSubmittedById()
            << '|' << setw(22) << request->getRequestType()
            << '|' << setw(32) << request->getDescription()
            << '|' << setw(14) << request->getStatus()
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
}

#endif
