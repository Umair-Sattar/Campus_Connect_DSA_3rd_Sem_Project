#ifndef UNDO_ACTION_H
#define UNDO_ACTION_H

#include<string>

using namespace std;

class UndoAction
{
private:
    string actionType;
    int recordId;
    string previousValue;

public:
    UndoAction();
    UndoAction(const string& actionType, int recordId,
        const string& previousValue);

    string getActionType() const;
    int getRecordId() const;
    string getPreviousValue() const;

    void setActionType(const string& actionType);
    void setRecordId(int recordId);
    void setPreviousValue(const string& previousValue);
};

// Function definitions
UndoAction::UndoAction()
{
    actionType = "";
    recordId = 0;
    previousValue = "";
}

UndoAction::UndoAction(const string& actionType, int recordId,
    const string& previousValue)
{
    this->actionType = actionType;
    this->recordId = recordId;
    this->previousValue = previousValue;
}

string UndoAction::getActionType() const
{
    return actionType;
}

int UndoAction::getRecordId() const
{
    return recordId;
}

string UndoAction::getPreviousValue() const
{
    return previousValue;
}

void UndoAction::setActionType(const string& actionType)
{
    this->actionType = actionType;
}

void UndoAction::setRecordId(int recordId)
{
    this->recordId = recordId;
}

void UndoAction::setPreviousValue(const string& previousValue)
{
    this->previousValue = previousValue;
}

#endif
