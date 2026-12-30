#ifndef COMPLAINT_H
#define COMPLAINT_H

#include<string>

using namespace std;

class Complaint
{
private:
    int complaintId;
    int studentId;
    string category;
    string description;
    int priority;
    string status;
    int assignedStaffId;
    string resolutionNote;

public:
    Complaint();
    Complaint(int complaintId, int studentId, const string& category,
        const string& description, int priority, const string& status,
        int assignedStaffId, const string& resolutionNote);

    int getComplaintId() const;
    int getStudentId() const;
    string getCategory() const;
    string getDescription() const;
    int getPriority() const;
    string getStatus() const;
    int getAssignedStaffId() const;
    string getResolutionNote() const;

    void setComplaintId(int complaintId);
    void setStudentId(int studentId);
    void setCategory(const string& category);
    void setDescription(const string& description);
    void setPriority(int priority);
    void setStatus(const string& status);
    void setAssignedStaffId(int assignedStaffId);
    void setResolutionNote(const string& resolutionNote);
};

// Function definitions
Complaint::Complaint()
{
    complaintId = 0;
    studentId = 0;
    category = "";
    description = "";
    priority = 1;
    status = "";
    assignedStaffId = 0;
    resolutionNote = "";
}

Complaint::Complaint(int complaintId, int studentId, const string& category,
    const string& description, int priority, const string& status,
    int assignedStaffId, const string& resolutionNote)
{
    this->complaintId = complaintId;
    this->studentId = studentId;
    this->category = category;
    this->description = description;
    this->priority = 1;
    setPriority(priority);
    this->status = status;
    this->assignedStaffId = assignedStaffId;
    this->resolutionNote = resolutionNote;
}

int Complaint::getComplaintId() const
{
    return complaintId;
}

int Complaint::getStudentId() const
{
    return studentId;
}

string Complaint::getCategory() const
{
    return category;
}

string Complaint::getDescription() const
{
    return description;
}

int Complaint::getPriority() const
{
    return priority;
}

string Complaint::getStatus() const
{
    return status;
}

int Complaint::getAssignedStaffId() const
{
    return assignedStaffId;
}

string Complaint::getResolutionNote() const
{
    return resolutionNote;
}

void Complaint::setComplaintId(int complaintId)
{
    this->complaintId = complaintId;
}

void Complaint::setStudentId(int studentId)
{
    this->studentId = studentId;
}

void Complaint::setCategory(const string& category)
{
    this->category = category;
}

void Complaint::setDescription(const string& description)
{
    this->description = description;
}

void Complaint::setPriority(int priority)
{
    if (priority >= 1 && priority <= 4)
    {
        this->priority = priority;
    }
}

void Complaint::setStatus(const string& status)
{
    this->status = status;
}

void Complaint::setAssignedStaffId(int assignedStaffId)
{
    this->assignedStaffId = assignedStaffId;
}

void Complaint::setResolutionNote(const string& resolutionNote)
{
    this->resolutionNote = resolutionNote;
}

#endif
