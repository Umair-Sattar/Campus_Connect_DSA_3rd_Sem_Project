#ifndef FACILITY_LIST_H
#define FACILITY_LIST_H

#include"../Classes/Facility.h"

class FacilityNode
{
private:
    Facility data;
    FacilityNode* next;

public:
    FacilityNode(const Facility& data);

    Facility* getData();
    FacilityNode* getNext() const;
    void setNext(FacilityNode* next);
};

class FacilityList
{
private:
    FacilityNode* first;
    FacilityNode* last;
    int size;

    bool sameText(const string& firstText, const string& secondText) const;

public:
    FacilityList();
    ~FacilityList();

    FacilityList(const FacilityList&) = delete;
    FacilityList& operator=(const FacilityList&) = delete;

    Facility* insert(const Facility& facility);
    Facility* searchById(int facilityId) const;
    Facility* searchByName(const string& name) const;
    bool isEmpty() const;
    int getSize() const;
    FacilityNode* getFirst() const;
    FacilityNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

FacilityNode::FacilityNode(const Facility& data)
{
    this->data = data;
    next = nullptr;
}

Facility* FacilityNode::getData()
{
    return &data;
}

FacilityNode* FacilityNode::getNext() const
{
    return next;
}

void FacilityNode::setNext(FacilityNode* next)
{
    this->next = next;
}

FacilityList::FacilityList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

FacilityList::~FacilityList()
{
    clear();
}

bool FacilityList::sameText(const string& firstText,
    const string& secondText) const
{
    if (firstText.length() != secondText.length())
    {
        return false;
    }

    for (int index = 0; index < static_cast<int>(firstText.length()); index++)
    {
        char firstCharacter = firstText.at(index);
        char secondCharacter = secondText.at(index);

        if (firstCharacter >= 'A' && firstCharacter <= 'Z')
        {
            firstCharacter = firstCharacter + ('a' - 'A');
        }

        if (secondCharacter >= 'A' && secondCharacter <= 'Z')
        {
            secondCharacter = secondCharacter + ('a' - 'A');
        }

        if (firstCharacter != secondCharacter)
        {
            return false;
        }
    }

    return true;
}

Facility* FacilityList::insert(const Facility& facility)
{
    if (searchById(facility.getFacilityId()) != nullptr)
    {
        return nullptr;
    }

    FacilityNode* newNode = new FacilityNode(facility);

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

Facility* FacilityList::searchById(int facilityId) const
{
    FacilityNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getFacilityId() == facilityId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

Facility* FacilityList::searchByName(const string& name) const
{
    FacilityNode* current = first;

    while (current != nullptr)
    {
        if (sameText(current->getData()->getName(), name))
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool FacilityList::isEmpty() const
{
    return first == nullptr;
}

int FacilityList::getSize() const
{
    return size;
}

FacilityNode* FacilityList::getFirst() const
{
    return first;
}

FacilityNode* FacilityList::getLast() const
{
    return last;
}

void FacilityList::clear()
{
    FacilityNode* current = first;

    while (current != nullptr)
    {
        FacilityNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void FacilityList::display() const
{
    if (isEmpty())
    {
        cout << "No facilities found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(115) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(8) << " ID"
        << '|' << setw(26) << " Name"
        << '|' << setw(20) << " Type"
        << '|' << setw(32) << " Location"
        << '|' << setw(14) << " Capacity"
        << '|' << setw(10) << " Active" << '|' << endl;
    cout << '+' << setfill('-') << setw(115) << "" << '+'
        << setfill(' ') << endl;

    FacilityNode* current = first;

    while (current != nullptr)
    {
        Facility* facility = current->getData();
        cout << left << '|' << setw(8) << facility->getFacilityId()
            << '|' << setw(26) << facility->getName()
            << '|' << setw(20) << facility->getType()
            << '|' << setw(32) << facility->getLocation()
            << '|' << setw(14) << facility->getCapacity()
            << '|' << setw(10) << (facility->getIsActive() ? "Yes" : "No")
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(115) << "" << '+'
        << setfill(' ') << endl;
}

#endif
