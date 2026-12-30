#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include"../Classes/UndoAction.h"

class UndoNode
{
private:
    UndoAction data;
    UndoNode* next;

public:
    UndoNode(const UndoAction& data);

    UndoAction* getData();
    UndoNode* getNext() const;
    void setNext(UndoNode* next);
};

class UndoStack
{
private:
    UndoNode* top;
    int size;

public:
    UndoStack();
    ~UndoStack();

    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    void push(const UndoAction& action);
    bool pop(UndoAction& action);
    UndoAction* peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

UndoNode::UndoNode(const UndoAction& data)
{
    this->data = data;
    next = nullptr;
}

UndoAction* UndoNode::getData()
{
    return &data;
}

UndoNode* UndoNode::getNext() const
{
    return next;
}

void UndoNode::setNext(UndoNode* next)
{
    this->next = next;
}

UndoStack::UndoStack()
{
    top = nullptr;
    size = 0;
}

UndoStack::~UndoStack()
{
    clear();
}

void UndoStack::push(const UndoAction& action)
{
    UndoNode* newNode = new UndoNode(action);
    newNode->setNext(top);
    top = newNode;
    size++;
}

bool UndoStack::pop(UndoAction& action)
{
    if (isEmpty())
    {
        return false;
    }

    UndoNode* nodeToDelete = top;
    action = *top->getData();
    top = top->getNext();
    delete nodeToDelete;
    size--;
    return true;
}

UndoAction* UndoStack::peek() const
{
    if (isEmpty())
    {
        return nullptr;
    }

    return top->getData();
}

bool UndoStack::isEmpty() const
{
    return top == nullptr;
}

int UndoStack::getSize() const
{
    return size;
}

void UndoStack::clear()
{
    UndoNode* current = top;

    while (current != nullptr)
    {
        UndoNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    top = nullptr;
    size = 0;
}

void UndoStack::display() const
{
    if (isEmpty())
    {
        cout << "Undo stack is empty." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(70) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(20) << " Action Type"
        << '|' << setw(12) << " Record ID"
        << '|' << setw(36) << " Previous Value" << '|' << endl;
    cout << '+' << setfill('-') << setw(70) << "" << '+'
        << setfill(' ') << endl;

    UndoNode* current = top;

    while (current != nullptr)
    {
        UndoAction* action = current->getData();
        cout << left << '|' << setw(20) << action->getActionType()
            << '|' << setw(12) << action->getRecordId()
            << '|' << setw(36) << action->getPreviousValue()
            << '|' << endl;

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(70) << "" << '+'
        << setfill(' ') << endl;
}

#endif
