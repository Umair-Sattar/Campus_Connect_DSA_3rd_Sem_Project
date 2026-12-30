#ifndef RESERVATION_H
#define RESERVATION_H

#include<string>

using namespace std;

class Reservation
{
private:
    int reservationId;
    int requesterUserId;
    int facilityId;
    string bookingDate;
    int startHour;
    int endHour;
    string status;

public:
    Reservation();
    Reservation(int reservationId, int requesterUserId, int facilityId,
        const string& bookingDate, int startHour, int endHour,
        const string& status);

    int getReservationId() const;
    int getRequesterUserId() const;
    int getFacilityId() const;
    string getBookingDate() const;
    int getStartHour() const;
    int getEndHour() const;
    string getStatus() const;

    void setReservationId(int reservationId);
    void setRequesterUserId(int requesterUserId);
    void setFacilityId(int facilityId);
    void setBookingDate(const string& bookingDate);
    void setStartHour(int startHour);
    void setEndHour(int endHour);
    void setStatus(const string& status);
};

// Function definitions
Reservation::Reservation()
{
    reservationId = 0;
    requesterUserId = 0;
    facilityId = 0;
    bookingDate = "";
    startHour = 0;
    endHour = 0;
    status = "";
}

Reservation::Reservation(int reservationId, int requesterUserId,
    int facilityId, const string& bookingDate, int startHour,
    int endHour, const string& status)
{
    this->reservationId = reservationId;
    this->requesterUserId = requesterUserId;
    this->facilityId = facilityId;
    this->bookingDate = bookingDate;
    this->startHour = startHour;
    this->endHour = endHour;
    this->status = status;
}

int Reservation::getReservationId() const
{
    return reservationId;
}

int Reservation::getRequesterUserId() const
{
    return requesterUserId;
}

int Reservation::getFacilityId() const
{
    return facilityId;
}

string Reservation::getBookingDate() const
{
    return bookingDate;
}

int Reservation::getStartHour() const
{
    return startHour;
}

int Reservation::getEndHour() const
{
    return endHour;
}

string Reservation::getStatus() const
{
    return status;
}

void Reservation::setReservationId(int reservationId)
{
    this->reservationId = reservationId;
}

void Reservation::setRequesterUserId(int requesterUserId)
{
    this->requesterUserId = requesterUserId;
}

void Reservation::setFacilityId(int facilityId)
{
    this->facilityId = facilityId;
}

void Reservation::setBookingDate(const string& bookingDate)
{
    this->bookingDate = bookingDate;
}

void Reservation::setStartHour(int startHour)
{
    this->startHour = startHour;
}

void Reservation::setEndHour(int endHour)
{
    this->endHour = endHour;
}

void Reservation::setStatus(const string& status)
{
    this->status = status;
}

#endif
