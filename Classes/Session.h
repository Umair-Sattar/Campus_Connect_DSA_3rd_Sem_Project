#ifndef SESSION_H
#define SESSION_H

#include<string>

using namespace std;

class Session
{
private:
    int userId;
    string username;
    string role;
    int relatedRecordId;
    string displayName;
    bool isLoggedIn;

public:
    Session();
    Session(int userId, const string& username, const string& role,
        int relatedRecordId, const string& displayName, bool isLoggedIn);

    int getUserId() const;
    string getUsername() const;
    string getRole() const;
    int getRelatedRecordId() const;
    string getDisplayName() const;
    bool getIsLoggedIn() const;

    void setUserId(int userId);
    void setUsername(const string& username);
    void setRole(const string& role);
    void setRelatedRecordId(int relatedRecordId);
    void setDisplayName(const string& displayName);
    void setIsLoggedIn(bool isLoggedIn);
    void clear();
};

// Function definitions
Session::Session()
{
    clear();
}

Session::Session(int userId, const string& username, const string& role,
    int relatedRecordId, const string& displayName, bool isLoggedIn)
{
    this->userId = userId;
    this->username = username;
    this->role = role;
    this->relatedRecordId = relatedRecordId;
    this->displayName = displayName;
    this->isLoggedIn = isLoggedIn;
}

int Session::getUserId() const
{
    return userId;
}

string Session::getUsername() const
{
    return username;
}

string Session::getRole() const
{
    return role;
}

int Session::getRelatedRecordId() const
{
    return relatedRecordId;
}

string Session::getDisplayName() const
{
    return displayName;
}

bool Session::getIsLoggedIn() const
{
    return isLoggedIn;
}

void Session::setUserId(int userId)
{
    this->userId = userId;
}

void Session::setUsername(const string& username)
{
    this->username = username;
}

void Session::setRole(const string& role)
{
    this->role = role;
}

void Session::setRelatedRecordId(int relatedRecordId)
{
    this->relatedRecordId = relatedRecordId;
}

void Session::setDisplayName(const string& displayName)
{
    this->displayName = displayName;
}

void Session::setIsLoggedIn(bool isLoggedIn)
{
    this->isLoggedIn = isLoggedIn;
}

void Session::clear()
{
    userId = 0;
    username = "";
    role = "";
    relatedRecordId = 0;
    displayName = "";
    isLoggedIn = false;
}

#endif
