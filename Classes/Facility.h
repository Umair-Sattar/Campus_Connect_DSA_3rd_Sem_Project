#ifndef FACILITY_H
#define FACILITY_H

#include<string>

using namespace std;

class Facility
{
private:
    int facilityId;
    string name;
    string type;
    string location;
    int capacity;
    bool isActive;

public:
    Facility();
    Facility(int facilityId, const string& name, const string& type,
        const string& location, int capacity, bool isActive);

    int getFacilityId() const;
    string getName() const;
    string getType() const;
    string getLocation() const;
    int getCapacity() const;
    bool getIsActive() const;

    void setFacilityId(int facilityId);
    void setName(const string& name);
    void setType(const string& type);
    void setLocation(const string& location);
    void setCapacity(int capacity);
    void setIsActive(bool isActive);
};

// Function definitions
Facility::Facility()
{
    facilityId = 0;
    name = "";
    type = "";
    location = "";
    capacity = 0;
    isActive = false;
}

Facility::Facility(int facilityId, const string& name, const string& type,
    const string& location, int capacity, bool isActive)
{
    this->facilityId = facilityId;
    this->name = name;
    this->type = type;
    this->location = location;
    this->capacity = capacity;
    this->isActive = isActive;
}

int Facility::getFacilityId() const
{
    return facilityId;
}

string Facility::getName() const
{
    return name;
}

string Facility::getType() const
{
    return type;
}

string Facility::getLocation() const
{
    return location;
}

int Facility::getCapacity() const
{
    return capacity;
}

bool Facility::getIsActive() const
{
    return isActive;
}

void Facility::setFacilityId(int facilityId)
{
    this->facilityId = facilityId;
}

void Facility::setName(const string& name)
{
    this->name = name;
}

void Facility::setType(const string& type)
{
    this->type = type;
}

void Facility::setLocation(const string& location)
{
    this->location = location;
}

void Facility::setCapacity(int capacity)
{
    this->capacity = capacity;
}

void Facility::setIsActive(bool isActive)
{
    this->isActive = isActive;
}

#endif
