#ifndef USER_H
#define USER_H

#include<string>

using namespace std;

class User
{
private:
    int userId;
    string username;
    string password;
    string role;
    int relatedRecordId;
    bool isActive;

public:
    User();
    User(int userId, const string& username, const string& password,
        const string& role, int relatedRecordId, bool isActive);

    int getUserId() const;
    string getUsername() const;
    string getPassword() const;
    string getRole() const;
    int getRelatedRecordId() const;
    bool getIsActive() const;

    void setUserId(int userId);
    void setUsername(const string& username);
    void setPassword(const string& password);
    void setRole(const string& role);
    void setRelatedRecordId(int relatedRecordId);
    void setIsActive(bool isActive);
};

// Function definitions
User::User()
{
    userId = 0;
    username = "";
    password = "";
    role = "";
    relatedRecordId = 0;
    isActive = false;
}

User::User(int userId, const string& username, const string& password,
    const string& role, int relatedRecordId, bool isActive)
{
    this->userId = userId;
    this->username = username;
    this->password = password;
    this->role = role;
    this->relatedRecordId = relatedRecordId;
    this->isActive = isActive;
}

int User::getUserId() const
{
    return userId;
}

string User::getUsername() const
{
    return username;
}

string User::getPassword() const
{
    return password;
}

string User::getRole() const
{
    return role;
}

int User::getRelatedRecordId() const
{
    return relatedRecordId;
}

bool User::getIsActive() const
{
    return isActive;
}

void User::setUserId(int userId)
{
    this->userId = userId;
}

void User::setUsername(const string& username)
{
    this->username = username;
}

void User::setPassword(const string& password)
{
    this->password = password;
}

void User::setRole(const string& role)
{
    this->role = role;
}

void User::setRelatedRecordId(int relatedRecordId)
{
    this->relatedRecordId = relatedRecordId;
}

void User::setIsActive(bool isActive)
{
    this->isActive = isActive;
}

#endif
