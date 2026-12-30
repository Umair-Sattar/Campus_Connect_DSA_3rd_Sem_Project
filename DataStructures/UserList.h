#ifndef USER_LIST_H
#define USER_LIST_H

#include"../Classes/User.h"

class UserNode
{
private:
    User data;
    UserNode* next;

public:
    UserNode(const User& data);

    User* getData();
    UserNode* getNext() const;
    void setNext(UserNode* next);
};

class UserList
{
private:
    UserNode* first;
    UserNode* last;
    int size;

    bool sameText(const string& firstText, const string& secondText) const;

public:
    UserList();
    ~UserList();

    UserList(const UserList&) = delete;
    UserList& operator=(const UserList&) = delete;

    User* insert(const User& user);
    User* searchById(int userId) const;
    User* searchByUsername(const string& username) const;
    bool isEmpty() const;
    int getSize() const;
    UserNode* getFirst() const;
    UserNode* getLast() const;
    void clear();
    void display() const;
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

UserNode::UserNode(const User& data)
{
    this->data = data;
    next = nullptr;
}

User* UserNode::getData()
{
    return &data;
}

UserNode* UserNode::getNext() const
{
    return next;
}

void UserNode::setNext(UserNode* next)
{
    this->next = next;
}

UserList::UserList()
{
    first = nullptr;
    last = nullptr;
    size = 0;
}

UserList::~UserList()
{
    clear();
}

bool UserList::sameText(const string& firstText,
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

User* UserList::insert(const User& user)
{
    if (searchById(user.getUserId()) != nullptr)
    {
        return nullptr;
    }

    UserNode* newNode = new UserNode(user);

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

User* UserList::searchById(int userId) const
{
    UserNode* current = first;

    while (current != nullptr)
    {
        if (current->getData()->getUserId() == userId)
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

User* UserList::searchByUsername(const string& username) const
{
    UserNode* current = first;

    while (current != nullptr)
    {
        if (sameText(current->getData()->getUsername(), username))
        {
            return current->getData();
        }

        current = current->getNext();
    }

    return nullptr;
}

bool UserList::isEmpty() const
{
    return first == nullptr;
}

int UserList::getSize() const
{
    return size;
}

UserNode* UserList::getFirst() const
{
    return first;
}

UserNode* UserList::getLast() const
{
    return last;
}

void UserList::clear()
{
    UserNode* current = first;

    while (current != nullptr)
    {
        UserNode* nodeToDelete = current;
        current = current->getNext();
        delete nodeToDelete;
    }

    first = nullptr;
    last = nullptr;
    size = 0;
}

void UserList::display() const
{
    if (isEmpty())
    {
        cout << "No users found." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(72) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(8) << " ID"
        << '|' << setw(22) << " Username"
        << '|' << setw(14) << " Role"
        << '|' << setw(14) << " Related ID"
        << '|' << setw(10) << " Active" << '|' << endl;
    cout << '+' << setfill('-') << setw(72) << "" << '+'
        << setfill(' ') << endl;

    UserNode* current = first;

    while (current != nullptr)
    {
        User* user = current->getData();
        cout << left << '|' << setw(8) << user->getUserId()
            << '|' << setw(22) << user->getUsername()
            << '|' << setw(14) << user->getRole()
            << '|' << setw(14) << user->getRelatedRecordId()
            << '|' << setw(10) << (user->getIsActive() ? "Yes" : "No")
            << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(72) << "" << '+'
        << setfill(' ') << endl;
}

#endif
