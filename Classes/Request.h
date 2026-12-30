#ifndef REQUEST_H
#define REQUEST_H

#include<string>

using namespace std;

class Request
{
private:
    int requestId;
    int submittedById;
    string requestType;
    string description;
    string status;

public:
    Request();
    Request(int requestId, int submittedById, const string& requestType,
        const string& description, const string& status);

    int getRequestId() const;
    int getSubmittedById() const;
    string getRequestType() const;
    string getDescription() const;
    string getStatus() const;

    void setRequestId(int requestId);
    void setSubmittedById(int submittedById);
    void setRequestType(const string& requestType);
    void setDescription(const string& description);
    void setStatus(const string& status);
};

// Function definitions
Request::Request()
{
    requestId = 0;
    submittedById = 0;
    requestType = "";
    description = "";
    status = "";
}

Request::Request(int requestId, int submittedById, const string& requestType,
    const string& description, const string& status)
{
    this->requestId = requestId;
    this->submittedById = submittedById;
    this->requestType = requestType;
    this->description = description;
    this->status = status;
}

int Request::getRequestId() const
{
    return requestId;
}

int Request::getSubmittedById() const
{
    return submittedById;
}

string Request::getRequestType() const
{
    return requestType;
}

string Request::getDescription() const
{
    return description;
}

string Request::getStatus() const
{
    return status;
}

void Request::setRequestId(int requestId)
{
    this->requestId = requestId;
}

void Request::setSubmittedById(int submittedById)
{
    this->submittedById = submittedById;
}

void Request::setRequestType(const string& requestType)
{
    this->requestType = requestType;
}

void Request::setDescription(const string& description)
{
    this->description = description;
}

void Request::setStatus(const string& status)
{
    this->status = status;
}

#endif
