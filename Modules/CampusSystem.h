#ifndef CAMPUS_SYSTEM_H
#define CAMPUS_SYSTEM_H

#include<string>
#include"../Classes/Session.h"
#include"../DataStructures/UserList.h"
#include"../DataStructures/DepartmentList.h"
#include"../DataStructures/StudentList.h"
#include"../DataStructures/StaffList.h"
#include"../DataStructures/FacilityList.h"
#include"../DataStructures/ReservationList.h"
#include"../DataStructures/ComplaintList.h"
#include"../DataStructures/EventList.h"
#include"../DataStructures/EventRegistrationList.h"
#include"../DataStructures/RequestList.h"
#include"../DataStructures/StudentBST.h"
#include"../DataStructures/ComplaintPriorityQueue.h"
#include"../DataStructures/PendingRequestQueue.h"
#include"../DataStructures/UndoStack.h"
#include"../DataStructures/CampusGraph.h"

using namespace std;

class CampusSystem
{
private:
    UserList users;
    DepartmentList departments;
    StudentList students;
    StaffList staffMembers;
    FacilityList facilities;
    ReservationList reservations;
    ComplaintList complaints;
    EventList events;
    EventRegistrationList registrations;
    RequestList requests;

    StudentBST studentIndex;
    ComplaintPriorityQueue complaintPriorityQueue;
    PendingRequestQueue pendingRequestQueue;
    UndoStack undoStack;
    CampusGraph campusGraph;

    string lastMessage;

    bool sameText(const string& firstText, const string& secondText) const;
    bool hasText(const string& value) const;
    string trimText(const string& value) const;
    bool isValidDate(const string& date) const;
    User* getSessionUser(const Session& session) const;
    bool hasRole(const Session& session, const string& role) const;
    User* findRelatedUser(const string& role, int relatedRecordId) const;
    int getNextUserId() const;
    int getNextReservationId() const;
    int getNextComplaintId() const;
    int getNextEventId() const;
    int getNextRegistrationId() const;
    int getNextRequestId() const;
    bool registrationNumberInUse(const string& registrationNo,
        int ignoredStudentId) const;
    bool emailInUse(const string& email, const string& ignoredRole,
        int ignoredRecordId) const;
    bool usernameInUse(const string& username, int ignoredUserId) const;
    bool hasReservationConflict(int facilityId, const string& bookingDate,
        int startHour, int endHour, int ignoredReservationId) const;
    bool isReservationCandidateEligible(Reservation* reservation) const;
    bool promoteReservationWaitlist(int facilityId);
    bool hasActiveRegistration(int eventId, int studentId,
        int ignoredRegistrationId) const;
    int countOccupiedEventSeats(int eventId) const;
    bool isRegistrationCandidateEligible(
        EventRegistration* registration) const;
    bool promoteRegistrationWaitlist(int eventId);
    void rebuildComplaintPriorityQueue();
    void displaySummaryRow(const string& label, int value) const;

public:
    CampusSystem();
    ~CampusSystem();

    CampusSystem(const CampusSystem&) = delete;
    CampusSystem& operator=(const CampusSystem&) = delete;

    string getLastMessage() const;

    void clearAllData();
    bool importDepartment(int departmentId, const string& name,
        const string& description);
    bool importStudent(int studentId, const string& registrationNo,
        const string& fullName, int departmentId, int semester,
        const string& email, const string& phone, bool isActive);
    bool importStaff(int staffId, const string& fullName, int departmentId,
        const string& designation, const string& email,
        const string& phone, bool isActive);
    bool importUser(int userId, const string& username,
        const string& password, const string& role, int relatedRecordId,
        bool isActive);
    bool importFacility(int facilityId, const string& name,
        const string& type, const string& location, int capacity,
        bool isActive);
    bool importReservation(int reservationId, int requesterUserId,
        int facilityId, const string& bookingDate, int startHour,
        int endHour, const string& status);
    bool importComplaint(int complaintId, int studentId,
        const string& category, const string& description, int priority,
        const string& status, int assignedStaffId,
        const string& resolutionNote);
    bool importEvent(int eventId, const string& name, const string& date,
        int capacity, const string& status);
    bool importEventRegistration(int registrationId, int eventId,
        int studentId, const string& status);
    bool importRequest(int requestId, int submittedById,
        const string& requestType, const string& description,
        const string& status);
    bool importCampusLocation(const string& locationId,
        const string& locationName);
    bool importCampusConnection(const string& firstLocationId,
        const string& secondLocationId);
    bool rebuildDerivedStructures();

    bool seedDemoData();
    bool login(const string& username, const string& password,
        Session& session);
    void logout(Session& session);

    bool createDepartment(const Session& session, int departmentId,
        const string& name, const string& description);
    bool updateDepartment(const Session& session, int departmentId,
        const string& name, const string& description);
    bool displayDepartments(const Session& session);

    bool createStudent(const Session& session, int studentId,
        const string& registrationNo, const string& fullName,
        int departmentId, int semester, const string& email,
        const string& phone, const string& username,
        const string& password);
    bool updateStudent(const Session& session, int studentId,
        const string& registrationNo, const string& fullName,
        int departmentId, int semester, const string& email,
        const string& phone, const string& username,
        const string& password);
    bool activateStudent(const Session& session, int studentId);
    bool deactivateStudent(const Session& session, int studentId);
    Student* findStudentById(const Session& session, int studentId);
    bool displayStudentDirectory(const Session& session);

    bool createStaff(const Session& session, int staffId,
        const string& fullName, int departmentId,
        const string& designation, const string& email,
        const string& phone, const string& username,
        const string& password);
    bool updateStaff(const Session& session, int staffId,
        const string& fullName, int departmentId,
        const string& designation, const string& email,
        const string& phone, const string& username,
        const string& password);
    bool activateStaff(const Session& session, int staffId);
    bool deactivateStaff(const Session& session, int staffId);
    Staff* findStaffById(const Session& session, int staffId);
    bool displayStaffDirectory(const Session& session);

    bool createFacility(const Session& session, int facilityId,
        const string& name, const string& type,
        const string& location, int capacity, bool isActive = true);
    bool updateFacility(const Session& session, int facilityId,
        const string& name, const string& type,
        const string& location, int capacity, bool isActive);
    bool displayFacilities(const Session& session);

    Reservation* requestReservation(const Session& session, int facilityId,
        const string& bookingDate, int startHour, int endHour,
        bool joinWaitlist);
    Reservation* findReservation(const Session& session,
        int reservationId);
    bool displayReservations(const Session& session);
    bool cancelReservation(const Session& session, int reservationId);
    bool undoLastReservationAction(const Session& session);

    Complaint* submitComplaint(const Session& session,
        const string& category, const string& description);
    Complaint* findComplaint(const Session& session, int complaintId);
    bool displayComplaints(const Session& session);
    bool changeComplaintPriority(const Session& session, int complaintId,
        int priority);
    bool assignComplaint(const Session& session, int complaintId,
        int staffId);
    bool startComplaint(const Session& session, int complaintId);
    bool resolveComplaint(const Session& session, int complaintId,
        const string& resolutionNote);
    bool closeComplaint(const Session& session, int complaintId);

    Event* createEvent(const Session& session, const string& name,
        const string& date, int capacity);
    bool updateEvent(const Session& session, int eventId,
        const string& name, const string& date, int capacity);
    bool publishEvent(const Session& session, int eventId);
    bool completeEvent(const Session& session, int eventId);
    bool cancelEvent(const Session& session, int eventId);
    bool displayEvents(const Session& session);
    EventRegistration* registerForEvent(const Session& session,
        int eventId);
    EventRegistration* findEventRegistration(const Session& session,
        int registrationId);
    bool cancelEventRegistration(const Session& session,
        int registrationId);
    bool displayEventRegistrations(const Session& session);

    Request* submitRequest(const Session& session,
        const string& requestType, const string& description);
    Request* findRequest(const Session& session, int requestId);
    bool processNextRequest(const Session& session,
        const string& decision);
    bool displayRequests(const Session& session);

    bool addCampusLocation(const Session& session,
        const string& locationId, const string& locationName);
    bool addCampusConnection(const Session& session,
        const string& firstLocationId, const string& secondLocationId);
    string findCampusRoute(const Session& session,
        const string& startLocationId,
        const string& destinationLocationId);

    bool displaySummaryReport(const Session& session);

    const UserList& getUsers() const;
    const DepartmentList& getDepartments() const;
    const StudentList& getStudents() const;
    const StaffList& getStaffMembers() const;
    const FacilityList& getFacilities() const;
    const ReservationList& getReservations() const;
    const ComplaintList& getComplaints() const;
    const EventList& getEvents() const;
    const EventRegistrationList& getEventRegistrations() const;
    const RequestList& getRequests() const;
    const StudentBST& getStudentIndex() const;
    const ComplaintPriorityQueue& getComplaintPriorityQueue() const;
    const PendingRequestQueue& getPendingRequestQueue() const;
    const UndoStack& getUndoStack() const;
    const CampusGraph& getCampusGraph() const;
};

// Function definitions
#include<iostream>
#include<iomanip>
#include"../DataStructures/ReservationQueue.h"
#include"../DataStructures/RegistrationQueue.h"

using namespace std;

CampusSystem::CampusSystem()
{
    lastMessage = "";
}

CampusSystem::~CampusSystem()
{
}

bool CampusSystem::sameText(const string& firstText,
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

bool CampusSystem::hasText(const string& value) const
{
    for (int index = 0; index < static_cast<int>(value.length()); index++)
    {
        char character = value.at(index);

        if (character != ' ' && character != '\t' &&
            character != '\n' && character != '\r')
        {
            return true;
        }
    }

    return false;
}

string CampusSystem::trimText(const string& value) const
{
    int start = 0;
    int end = static_cast<int>(value.length()) - 1;

    while (start <= end)
    {
        char character = value.at(start);

        if (character != ' ' && character != '\t' &&
            character != '\n' && character != '\r')
        {
            break;
        }

        start++;
    }

    while (end >= start)
    {
        char character = value.at(end);

        if (character != ' ' && character != '\t' &&
            character != '\n' && character != '\r')
        {
            break;
        }

        end--;
    }

    if (start > end)
    {
        return "";
    }

    return value.substr(start, end - start + 1);
}

bool CampusSystem::isValidDate(const string& date) const
{
    if (date.length() != 10 || date.at(4) != '-' || date.at(7) != '-')
    {
        return false;
    }

    for (int index = 0; index < 10; index++)
    {
        if (index != 4 && index != 7)
        {
            char character = date.at(index);

            if (character < '0' || character > '9')
            {
                return false;
            }
        }
    }

    int year = (date.at(0) - '0') * 1000 +
        (date.at(1) - '0') * 100 +
        (date.at(2) - '0') * 10 + (date.at(3) - '0');
    int month = (date.at(5) - '0') * 10 + (date.at(6) - '0');
    int day = (date.at(8) - '0') * 10 + (date.at(9) - '0');

    if (year <= 0 || month < 1 || month > 12 || day < 1)
    {
        return false;
    }

    int maximumDay = 31;

    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        maximumDay = 30;
    }
    else if (month == 2)
    {
        bool leapYear = year % 400 == 0 ||
            (year % 4 == 0 && year % 100 != 0);
        maximumDay = leapYear ? 29 : 28;
    }

    return day <= maximumDay;
}

User* CampusSystem::getSessionUser(const Session& session) const
{
    if (!session.getIsLoggedIn())
    {
        return nullptr;
    }

    User* user = users.searchById(session.getUserId());

    if (user == nullptr || !user->getIsActive() ||
        !sameText(user->getUsername(), session.getUsername()) ||
        user->getRole() != session.getRole() ||
        user->getRelatedRecordId() != session.getRelatedRecordId())
    {
        return nullptr;
    }

    if (user->getRole() == "Student")
    {
        Student* student = students.searchById(user->getRelatedRecordId());

        if (student == nullptr || !student->getIsActive())
        {
            return nullptr;
        }
    }
    else if (user->getRole() == "Staff")
    {
        Staff* staffMember = staffMembers.searchById(
            user->getRelatedRecordId());

        if (staffMember == nullptr || !staffMember->getIsActive())
        {
            return nullptr;
        }
    }

    return user;
}

bool CampusSystem::hasRole(const Session& session, const string& role) const
{
    User* user = getSessionUser(session);
    return user != nullptr && user->getRole() == role;
}

User* CampusSystem::findRelatedUser(const string& role,
    int relatedRecordId) const
{
    UserNode* current = users.getFirst();

    while (current != nullptr)
    {
        User* user = current->getData();

        if (user->getRole() == role &&
            user->getRelatedRecordId() == relatedRecordId)
        {
            return user;
        }

        current = current->getNext();
    }

    return nullptr;
}

int CampusSystem::getNextUserId() const
{
    int maximumId = 0;
    UserNode* current = users.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getUserId() > maximumId)
        {
            maximumId = current->getData()->getUserId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

int CampusSystem::getNextReservationId() const
{
    int maximumId = 0;
    ReservationNode* current = reservations.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getReservationId() > maximumId)
        {
            maximumId = current->getData()->getReservationId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

int CampusSystem::getNextComplaintId() const
{
    int maximumId = 0;
    ComplaintNode* current = complaints.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getComplaintId() > maximumId)
        {
            maximumId = current->getData()->getComplaintId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

int CampusSystem::getNextEventId() const
{
    int maximumId = 0;
    EventNode* current = events.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getEventId() > maximumId)
        {
            maximumId = current->getData()->getEventId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

int CampusSystem::getNextRegistrationId() const
{
    int maximumId = 0;
    EventRegistrationNode* current = registrations.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getRegistrationId() > maximumId)
        {
            maximumId = current->getData()->getRegistrationId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

int CampusSystem::getNextRequestId() const
{
    int maximumId = 0;
    RequestListNode* current = requests.getFirst();

    while (current != nullptr)
    {
        if (current->getData()->getRequestId() > maximumId)
        {
            maximumId = current->getData()->getRequestId();
        }

        current = current->getNext();
    }

    if (maximumId == 2147483647)
    {
        return 0;
    }

    return maximumId + 1;
}

bool CampusSystem::registrationNumberInUse(const string& registrationNo,
    int ignoredStudentId) const
{
    StudentNode* current = students.getFirst();

    while (current != nullptr)
    {
        Student* student = current->getData();

        if (student->getStudentId() != ignoredStudentId &&
            sameText(student->getRegistrationNo(), registrationNo))
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool CampusSystem::emailInUse(const string& email,
    const string& ignoredRole, int ignoredRecordId) const
{
    StudentNode* studentNode = students.getFirst();

    while (studentNode != nullptr)
    {
        Student* student = studentNode->getData();

        if (!(ignoredRole == "Student" &&
            student->getStudentId() == ignoredRecordId) &&
            sameText(student->getEmail(), email))
        {
            return true;
        }

        studentNode = studentNode->getNext();
    }

    StaffNode* staffNode = staffMembers.getFirst();

    while (staffNode != nullptr)
    {
        Staff* staffMember = staffNode->getData();

        if (!(ignoredRole == "Staff" &&
            staffMember->getStaffId() == ignoredRecordId) &&
            sameText(staffMember->getEmail(), email))
        {
            return true;
        }

        staffNode = staffNode->getNext();
    }

    return false;
}

bool CampusSystem::usernameInUse(const string& username,
    int ignoredUserId) const
{
    User* user = users.searchByUsername(username);
    return user != nullptr && user->getUserId() != ignoredUserId;
}

bool CampusSystem::hasReservationConflict(int facilityId,
    const string& bookingDate, int startHour, int endHour,
    int ignoredReservationId) const
{
    ReservationNode* current = reservations.getFirst();

    while (current != nullptr)
    {
        Reservation* reservation = current->getData();

        if (reservation->getReservationId() != ignoredReservationId &&
            reservation->getStatus() == "Confirmed" &&
            reservation->getFacilityId() == facilityId &&
            reservation->getBookingDate() == bookingDate &&
            startHour < reservation->getEndHour() &&
            endHour > reservation->getStartHour())
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

bool CampusSystem::isReservationCandidateEligible(
    Reservation* reservation) const
{
    if (reservation == nullptr ||
        reservation->getStatus() != "Waitlisted")
    {
        return false;
    }

    Facility* facility = facilities.searchById(reservation->getFacilityId());
    User* requester = users.searchById(reservation->getRequesterUserId());

    if (facility == nullptr || !facility->getIsActive() ||
        requester == nullptr || !requester->getIsActive() ||
        !isValidDate(reservation->getBookingDate()) ||
        reservation->getStartHour() < 0 ||
        reservation->getStartHour() >= reservation->getEndHour() ||
        reservation->getEndHour() > 24)
    {
        return false;
    }

    return !hasReservationConflict(reservation->getFacilityId(),
        reservation->getBookingDate(), reservation->getStartHour(),
        reservation->getEndHour(), reservation->getReservationId());
}

bool CampusSystem::promoteReservationWaitlist(int facilityId)
{
    ReservationQueue queue;
    ReservationNode* current = reservations.getFirst();

    while (current != nullptr)
    {
        Reservation* reservation = current->getData();

        if (reservation->getFacilityId() == facilityId &&
            reservation->getStatus() == "Waitlisted")
        {
            queue.enqueue(reservation);
        }

        current = current->getNext();
    }

    while (!queue.isEmpty())
    {
        Reservation* candidate = queue.dequeue();

        if (isReservationCandidateEligible(candidate))
        {
            candidate->setStatus("Confirmed");
            return true;
        }
    }

    return false;
}

bool CampusSystem::hasActiveRegistration(int eventId, int studentId,
    int ignoredRegistrationId) const
{
    EventRegistrationNode* current = registrations.getFirst();

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();

        if (registration->getRegistrationId() != ignoredRegistrationId &&
            registration->getEventId() == eventId &&
            registration->getStudentId() == studentId &&
            registration->getStatus() != "Cancelled")
        {
            return true;
        }

        current = current->getNext();
    }

    return false;
}

int CampusSystem::countOccupiedEventSeats(int eventId) const
{
    int count = 0;
    EventRegistrationNode* current = registrations.getFirst();

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();

        if (registration->getEventId() == eventId &&
            (registration->getStatus() == "Registered" ||
            registration->getStatus() == "Attended"))
        {
            count++;
        }

        current = current->getNext();
    }

    return count;
}

bool CampusSystem::isRegistrationCandidateEligible(
    EventRegistration* registration) const
{
    if (registration == nullptr ||
        registration->getStatus() != "Waitlisted")
    {
        return false;
    }

    Event* event = events.searchById(registration->getEventId());
    Student* student = students.searchById(registration->getStudentId());
    User* studentUser = findRelatedUser("Student",
        registration->getStudentId());

    if (event == nullptr || event->getStatus() != "Published" ||
        student == nullptr || !student->getIsActive() ||
        studentUser == nullptr || !studentUser->getIsActive() ||
        countOccupiedEventSeats(event->getEventId()) >= event->getCapacity())
    {
        return false;
    }

    return !hasActiveRegistration(event->getEventId(),
        student->getStudentId(), registration->getRegistrationId());
}

bool CampusSystem::promoteRegistrationWaitlist(int eventId)
{
    RegistrationQueue queue;
    EventRegistrationNode* current = registrations.getFirst();

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();

        if (registration->getEventId() == eventId &&
            registration->getStatus() == "Waitlisted")
        {
            queue.enqueue(registration);
        }

        current = current->getNext();
    }

    while (!queue.isEmpty())
    {
        EventRegistration* candidate = queue.dequeue();

        if (isRegistrationCandidateEligible(candidate))
        {
            candidate->setStatus("Registered");
            return true;
        }
    }

    return false;
}

void CampusSystem::rebuildComplaintPriorityQueue()
{
    complaintPriorityQueue.clear();
    ComplaintNode* current = complaints.getFirst();

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();

        if (complaint->getStatus() == "Open" &&
            complaint->getAssignedStaffId() == 0)
        {
            complaintPriorityQueue.insert(complaint);
        }

        current = current->getNext();
    }
}

void CampusSystem::displaySummaryRow(const string& label, int value) const
{
    cout << left << '|' << setw(42) << label
        << '|' << setw(12) << value << '|' << endl;
}

string CampusSystem::getLastMessage() const
{
    return lastMessage;
}

void CampusSystem::clearAllData()
{
    studentIndex.clear();
    complaintPriorityQueue.clear();
    pendingRequestQueue.clear();
    undoStack.clear();
    campusGraph.clear();

    requests.clear();
    registrations.clear();
    events.clear();
    complaints.clear();
    reservations.clear();
    facilities.clear();
    users.clear();
    staffMembers.clear();
    students.clear();
    departments.clear();

    lastMessage = "All campus data cleared.";
}

bool CampusSystem::importDepartment(int departmentId, const string& name,
    const string& description)
{
    if (departmentId <= 0 || !hasText(name) || !hasText(description))
    {
        lastMessage = "Department ID, name, and description are required.";
        return false;
    }

    if (departments.searchById(departmentId) != nullptr)
    {
        lastMessage = "Duplicate department ID.";
        return false;
    }

    if (departments.searchByName(name) != nullptr)
    {
        lastMessage = "Duplicate department name.";
        return false;
    }

    if (departments.insert(Department(departmentId, name, description)) ==
        nullptr)
    {
        lastMessage = "Department could not be imported.";
        return false;
    }

    lastMessage = "Department imported.";
    return true;
}

bool CampusSystem::importStudent(int studentId,
    const string& registrationNo, const string& fullName,
    int departmentId, int semester, const string& email,
    const string& phone, bool isActive)
{
    if (studentId <= 0 || !hasText(registrationNo) ||
        !hasText(fullName) || !hasText(email) || !hasText(phone))
    {
        lastMessage = "Student ID and required text are invalid.";
        return false;
    }

    if (semester < 1 || semester > 12)
    {
        lastMessage = "Student semester must be between 1 and 12.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Student references a missing department.";
        return false;
    }

    if (students.searchById(studentId) != nullptr)
    {
        lastMessage = "Duplicate student ID.";
        return false;
    }

    if (registrationNumberInUse(registrationNo, 0))
    {
        lastMessage = "Duplicate student registration number.";
        return false;
    }

    if (emailInUse(email, "", 0))
    {
        lastMessage = "Duplicate student or staff email.";
        return false;
    }

    if (!students.insert(Student(studentId, registrationNo, fullName,
        departmentId, semester, email, phone, isActive)))
    {
        lastMessage = "Student could not be imported.";
        return false;
    }

    lastMessage = "Student imported.";
    return true;
}

bool CampusSystem::importStaff(int staffId, const string& fullName,
    int departmentId, const string& designation, const string& email,
    const string& phone, bool isActive)
{
    if (staffId <= 0 || !hasText(fullName) || !hasText(designation) ||
        !hasText(email) || !hasText(phone))
    {
        lastMessage = "Staff ID and required text are invalid.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Staff member references a missing department.";
        return false;
    }

    if (staffMembers.searchById(staffId) != nullptr)
    {
        lastMessage = "Duplicate staff ID.";
        return false;
    }

    if (emailInUse(email, "", 0))
    {
        lastMessage = "Duplicate student or staff email.";
        return false;
    }

    if (staffMembers.insert(Staff(staffId, fullName, departmentId,
        designation, email, phone, isActive)) == nullptr)
    {
        lastMessage = "Staff member could not be imported.";
        return false;
    }

    lastMessage = "Staff member imported.";
    return true;
}

bool CampusSystem::importUser(int userId, const string& username,
    const string& password, const string& role, int relatedRecordId,
    bool isActive)
{
    if (userId <= 0 || !hasText(username) || !hasText(password))
    {
        lastMessage = "User ID, username, and password are required.";
        return false;
    }

    if (username != trimText(username))
    {
        lastMessage = "Username cannot have surrounding whitespace.";
        return false;
    }

    if (role != "Admin" && role != "Staff" && role != "Student")
    {
        lastMessage = "User role must be Admin, Staff, or Student.";
        return false;
    }

    if (users.searchById(userId) != nullptr)
    {
        lastMessage = "Duplicate user ID.";
        return false;
    }

    if (users.searchByUsername(username) != nullptr)
    {
        lastMessage = "Duplicate username.";
        return false;
    }

    if (role == "Admin")
    {
        if (relatedRecordId != 0)
        {
            lastMessage = "Admin users must use related record ID 0.";
            return false;
        }
    }
    else if (role == "Student")
    {
        Student* student = students.searchById(relatedRecordId);

        if (student == nullptr)
        {
            lastMessage = "Student user references a missing student.";
            return false;
        }

        if (isActive && !student->getIsActive())
        {
            lastMessage = "Active student user references an inactive student.";
            return false;
        }

        if (findRelatedUser("Student", relatedRecordId) != nullptr)
        {
            lastMessage = "Student already has a user account.";
            return false;
        }
    }
    else
    {
        Staff* staffMember = staffMembers.searchById(relatedRecordId);

        if (staffMember == nullptr)
        {
            lastMessage = "Staff user references a missing staff member.";
            return false;
        }

        if (isActive && !staffMember->getIsActive())
        {
            lastMessage = "Active staff user references an inactive staff member.";
            return false;
        }

        if (findRelatedUser("Staff", relatedRecordId) != nullptr)
        {
            lastMessage = "Staff member already has a user account.";
            return false;
        }
    }

    if (users.insert(User(userId, username, password, role,
        relatedRecordId, isActive)) == nullptr)
    {
        lastMessage = "User could not be imported.";
        return false;
    }

    lastMessage = "User imported.";
    return true;
}

bool CampusSystem::importFacility(int facilityId, const string& name,
    const string& type, const string& location, int capacity,
    bool isActive)
{
    if (facilityId <= 0 || !hasText(name) || !hasText(type) ||
        !hasText(location) || capacity <= 0)
    {
        lastMessage = "Facility ID, text, and capacity are invalid.";
        return false;
    }

    if (facilities.searchById(facilityId) != nullptr)
    {
        lastMessage = "Duplicate facility ID.";
        return false;
    }

    if (facilities.searchByName(name) != nullptr)
    {
        lastMessage = "Duplicate facility name.";
        return false;
    }

    if (facilities.insert(Facility(facilityId, name, type, location,
        capacity, isActive)) == nullptr)
    {
        lastMessage = "Facility could not be imported.";
        return false;
    }

    lastMessage = "Facility imported.";
    return true;
}

bool CampusSystem::importReservation(int reservationId,
    int requesterUserId, int facilityId, const string& bookingDate,
    int startHour, int endHour, const string& status)
{
    if (reservationId <= 0)
    {
        lastMessage = "Reservation ID must be positive.";
        return false;
    }

    if (users.searchById(requesterUserId) == nullptr)
    {
        lastMessage = "Reservation references a missing user.";
        return false;
    }

    if (facilities.searchById(facilityId) == nullptr)
    {
        lastMessage = "Reservation references a missing facility.";
        return false;
    }

    if (!isValidDate(bookingDate))
    {
        lastMessage = "Reservation date must use YYYY-MM-DD format.";
        return false;
    }

    if (startHour < 0 || startHour >= endHour || endHour > 24)
    {
        lastMessage = "Reservation hours must satisfy 0 <= start < end <= 24.";
        return false;
    }

    if (status != "Confirmed" && status != "Waitlisted" &&
        status != "Cancelled")
    {
        lastMessage = "Invalid reservation status.";
        return false;
    }

    if (reservations.searchById(reservationId) != nullptr)
    {
        lastMessage = "Duplicate reservation ID.";
        return false;
    }

    if (status == "Confirmed" && hasReservationConflict(facilityId,
        bookingDate, startHour, endHour, 0))
    {
        lastMessage = "Confirmed reservation conflicts with existing data.";
        return false;
    }

    if (reservations.insert(Reservation(reservationId, requesterUserId,
        facilityId, bookingDate, startHour, endHour, status)) == nullptr)
    {
        lastMessage = "Reservation could not be imported.";
        return false;
    }

    lastMessage = "Reservation imported.";
    return true;
}

bool CampusSystem::importComplaint(int complaintId, int studentId,
    const string& category, const string& description, int priority,
    const string& status, int assignedStaffId,
    const string& resolutionNote)
{
    if (complaintId <= 0 || !hasText(category) || !hasText(description))
    {
        lastMessage = "Complaint ID, category, and description are required.";
        return false;
    }

    if (students.searchById(studentId) == nullptr)
    {
        lastMessage = "Complaint references a missing student.";
        return false;
    }

    if (priority < 1 || priority > 4)
    {
        lastMessage = "Complaint priority must be between 1 and 4.";
        return false;
    }

    if (status != "Open" && status != "Assigned" &&
        status != "InProgress" && status != "Resolved" &&
        status != "Closed")
    {
        lastMessage = "Invalid complaint status.";
        return false;
    }

    if (complaints.searchById(complaintId) != nullptr)
    {
        lastMessage = "Duplicate complaint ID.";
        return false;
    }

    if (assignedStaffId < 0 || (assignedStaffId > 0 &&
        staffMembers.searchById(assignedStaffId) == nullptr))
    {
        lastMessage = "Complaint references an invalid staff member.";
        return false;
    }

    if (status == "Open" && assignedStaffId != 0)
    {
        lastMessage = "Open complaints must be unassigned.";
        return false;
    }

    if (status != "Open" && assignedStaffId == 0)
    {
        lastMessage = "Non-open complaints require an assigned staff member.";
        return false;
    }

    if ((status == "Resolved" || status == "Closed") &&
        !hasText(resolutionNote))
    {
        lastMessage = "Resolved or closed complaints require a resolution note.";
        return false;
    }

    if (complaints.insert(Complaint(complaintId, studentId, category,
        description, priority, status, assignedStaffId,
        resolutionNote)) == nullptr)
    {
        lastMessage = "Complaint could not be imported.";
        return false;
    }

    lastMessage = "Complaint imported.";
    return true;
}

bool CampusSystem::importEvent(int eventId, const string& name,
    const string& date, int capacity, const string& status)
{
    if (eventId <= 0 || !hasText(name) || !isValidDate(date) ||
        capacity <= 0)
    {
        lastMessage = "Event ID, name, date, and capacity are invalid.";
        return false;
    }

    if (status != "Draft" && status != "Published" &&
        status != "Completed" && status != "Cancelled")
    {
        lastMessage = "Invalid event status.";
        return false;
    }

    if (events.searchById(eventId) != nullptr)
    {
        lastMessage = "Duplicate event ID.";
        return false;
    }

    if (events.insert(Event(eventId, name, date, capacity, status)) ==
        nullptr)
    {
        lastMessage = "Event could not be imported.";
        return false;
    }

    lastMessage = "Event imported.";
    return true;
}

bool CampusSystem::importEventRegistration(int registrationId,
    int eventId, int studentId, const string& status)
{
    Event* event = events.searchById(eventId);

    if (registrationId <= 0)
    {
        lastMessage = "Event registration ID must be positive.";
        return false;
    }

    if (event == nullptr)
    {
        lastMessage = "Event registration references a missing event.";
        return false;
    }

    if (students.searchById(studentId) == nullptr)
    {
        lastMessage = "Event registration references a missing student.";
        return false;
    }

    if (status != "Registered" && status != "Waitlisted" &&
        status != "Cancelled" && status != "Attended")
    {
        lastMessage = "Invalid event registration status.";
        return false;
    }

    if (registrations.searchById(registrationId) != nullptr)
    {
        lastMessage = "Duplicate event registration ID.";
        return false;
    }

    if (status != "Cancelled" &&
        hasActiveRegistration(eventId, studentId, 0))
    {
        lastMessage = "Duplicate active event registration.";
        return false;
    }

    if ((status == "Registered" || status == "Attended") &&
        countOccupiedEventSeats(eventId) >= event->getCapacity())
    {
        lastMessage = "Event registrations exceed event capacity.";
        return false;
    }

    if (registrations.insert(EventRegistration(registrationId, eventId,
        studentId, status)) == nullptr)
    {
        lastMessage = "Event registration could not be imported.";
        return false;
    }

    lastMessage = "Event registration imported.";
    return true;
}

bool CampusSystem::importRequest(int requestId, int submittedById,
    const string& requestType, const string& description,
    const string& status)
{
    if (requestId <= 0 || !hasText(requestType) || !hasText(description))
    {
        lastMessage = "Request ID, type, and description are required.";
        return false;
    }

    if (users.searchById(submittedById) == nullptr)
    {
        lastMessage = "Request references a missing user.";
        return false;
    }

    if (status != "Pending" && status != "Approved" &&
        status != "Rejected")
    {
        lastMessage = "Invalid request status.";
        return false;
    }

    if (requests.searchById(requestId) != nullptr)
    {
        lastMessage = "Duplicate request ID.";
        return false;
    }

    if (requests.insert(Request(requestId, submittedById, requestType,
        description, status)) == nullptr)
    {
        lastMessage = "Request could not be imported.";
        return false;
    }

    lastMessage = "Request imported.";
    return true;
}

bool CampusSystem::importCampusLocation(const string& locationId,
    const string& locationName)
{
    if (!hasText(locationId) || !hasText(locationName))
    {
        lastMessage = "Location ID and name are required.";
        return false;
    }

    if (!campusGraph.addLocation(locationId, locationName))
    {
        lastMessage = "Duplicate or invalid location ID.";
        return false;
    }

    lastMessage = "Campus location imported.";
    return true;
}

bool CampusSystem::importCampusConnection(const string& firstLocationId,
    const string& secondLocationId)
{
    if (!campusGraph.addConnection(firstLocationId, secondLocationId))
    {
        lastMessage = "Duplicate, orphan, or invalid campus connection.";
        return false;
    }

    lastMessage = "Campus connection imported.";
    return true;
}

bool CampusSystem::rebuildDerivedStructures()
{
    studentIndex.clear();
    complaintPriorityQueue.clear();
    pendingRequestQueue.clear();
    undoStack.clear();

    StudentNode* studentNode = students.getFirst();

    while (studentNode != nullptr)
    {
        if (!studentIndex.insert(studentNode->getData()))
        {
            studentIndex.clear();
            complaintPriorityQueue.clear();
            pendingRequestQueue.clear();
            lastMessage = "Student index could not be rebuilt.";
            return false;
        }

        studentNode = studentNode->getNext();
    }

    ComplaintNode* complaintNode = complaints.getFirst();

    while (complaintNode != nullptr)
    {
        Complaint* complaint = complaintNode->getData();

        if (complaint->getStatus() == "Open" &&
            complaint->getAssignedStaffId() == 0 &&
            !complaintPriorityQueue.insert(complaint))
        {
            studentIndex.clear();
            complaintPriorityQueue.clear();
            pendingRequestQueue.clear();
            lastMessage = "Complaint priority queue could not be rebuilt.";
            return false;
        }

        complaintNode = complaintNode->getNext();
    }

    RequestListNode* requestNode = requests.getFirst();

    while (requestNode != nullptr)
    {
        Request* request = requestNode->getData();

        if (request->getStatus() == "Pending" &&
            !pendingRequestQueue.enqueue(request))
        {
            studentIndex.clear();
            complaintPriorityQueue.clear();
            pendingRequestQueue.clear();
            lastMessage = "Pending request queue could not be rebuilt.";
            return false;
        }

        requestNode = requestNode->getNext();
    }

    lastMessage = "Derived structures rebuilt successfully.";
    return true;
}

bool CampusSystem::seedDemoData()
{
    if (!users.isEmpty() || !departments.isEmpty() || !students.isEmpty() ||
        !staffMembers.isEmpty() || !facilities.isEmpty() ||
        !reservations.isEmpty() || !complaints.isEmpty() ||
        !events.isEmpty() || !registrations.isEmpty() ||
        !requests.isEmpty() || !studentIndex.isEmpty() ||
        !complaintPriorityQueue.isEmpty() || !pendingRequestQueue.isEmpty() ||
        !undoStack.isEmpty() || !campusGraph.isEmpty())
    {
        lastMessage = "Demo data can only be seeded into an empty system.";
        return false;
    }

    departments.insert(Department(1, "Computing",
        "Computing and software programs"));
    departments.insert(Department(2, "Administration",
        "Campus administration"));

    students.insert(Student(1, "STU-001", "Demo Student", 1, 3,
        "student1@campus.edu", "0300-0000001", true));
    studentIndex.insert(students.searchById(1));

    staffMembers.insert(Staff(1, "Demo Staff", 2,
        "Student Services Officer", "staff1@campus.edu",
        "0300-0000002", true));

    users.insert(User(1, "admin", "Admin@123", "Admin", 0, true));
    users.insert(User(2, "staff1", "Staff@123", "Staff", 1, true));
    users.insert(User(3, "student1", "Student@123", "Student", 1, true));

    facilities.insert(Facility(1, "Main Library", "Library",
        "Academic Block", 120, true));
    facilities.insert(Facility(2, "Computer Lab", "Laboratory",
        "Technology Block", 40, true));

    campusGraph.addLocation("GATE", "Main Gate");
    campusGraph.addLocation("LIB", "Main Library");
    campusGraph.addLocation("LAB", "Computer Lab");
    campusGraph.addLocation("SPORTS", "Sports Ground");
    campusGraph.addConnection("GATE", "LIB");
    campusGraph.addConnection("LIB", "LAB");

    lastMessage = "Demo data seeded successfully.";
    return true;
}

bool CampusSystem::login(const string& username, const string& password,
    Session& session)
{
    string cleanedUsername = trimText(username);
    User* user = users.searchByUsername(cleanedUsername);

    if (user == nullptr || !user->getIsActive() ||
        user->getPassword() != password)
    {
        session.clear();
        lastMessage = "Invalid username or password.";
        return false;
    }

    string displayName = user->getUsername();

    if (user->getRole() == "Student")
    {
        Student* student = students.searchById(user->getRelatedRecordId());

        if (student == nullptr || !student->getIsActive())
        {
            session.clear();
            lastMessage = "Invalid username or password.";
            return false;
        }

        displayName = student->getFullName();
    }
    else if (user->getRole() == "Staff")
    {
        Staff* staffMember = staffMembers.searchById(
            user->getRelatedRecordId());

        if (staffMember == nullptr || !staffMember->getIsActive())
        {
            session.clear();
            lastMessage = "Invalid username or password.";
            return false;
        }

        displayName = staffMember->getFullName();
    }

    session.setUserId(user->getUserId());
    session.setUsername(user->getUsername());
    session.setRole(user->getRole());
    session.setRelatedRecordId(user->getRelatedRecordId());
    session.setDisplayName(displayName);
    session.setIsLoggedIn(true);
    lastMessage = "Login successful.";
    return true;
}

void CampusSystem::logout(Session& session)
{
    session.clear();
    lastMessage = "Logout successful.";
}

bool CampusSystem::createDepartment(const Session& session,
    int departmentId, const string& name, const string& description)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    string cleanedName = trimText(name);

    if (departmentId <= 0 || !hasText(cleanedName) ||
        !hasText(description))
    {
        lastMessage = "Department ID and required text are invalid.";
        return false;
    }

    if (departments.searchById(departmentId) != nullptr)
    {
        lastMessage = "Department ID already exists.";
        return false;
    }

    if (departments.searchByName(cleanedName) != nullptr)
    {
        lastMessage = "Department name already exists.";
        return false;
    }

    departments.insert(Department(departmentId, cleanedName, description));
    lastMessage = "Department created successfully.";
    return true;
}

bool CampusSystem::updateDepartment(const Session& session,
    int departmentId, const string& name, const string& description)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Department* department = departments.searchById(departmentId);

    if (department == nullptr)
    {
        lastMessage = "Department not found.";
        return false;
    }

    string cleanedName = trimText(name);

    if (!hasText(cleanedName) || !hasText(description))
    {
        lastMessage = "Department name and description are required.";
        return false;
    }

    Department* nameMatch = departments.searchByName(cleanedName);

    if (nameMatch != nullptr &&
        nameMatch->getDepartmentId() != departmentId)
    {
        lastMessage = "Department name already exists.";
        return false;
    }

    department->setName(cleanedName);
    department->setDescription(description);
    lastMessage = "Department updated successfully.";
    return true;
}

bool CampusSystem::displayDepartments(const Session& session)
{
    if (getSessionUser(session) == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    departments.display();
    lastMessage = departments.isEmpty() ?
        "No departments found." : "Departments displayed.";
    return true;
}

bool CampusSystem::createStudent(const Session& session, int studentId,
    const string& registrationNo, const string& fullName,
    int departmentId, int semester, const string& email,
    const string& phone, const string& username, const string& password)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    string cleanedRegistrationNo = trimText(registrationNo);
    string cleanedFullName = trimText(fullName);
    string cleanedEmail = trimText(email);
    string cleanedPhone = trimText(phone);
    string cleanedUsername = trimText(username);

    if (studentId <= 0 || !hasText(cleanedRegistrationNo) ||
        !hasText(cleanedFullName) || !hasText(cleanedEmail) ||
        !hasText(cleanedPhone) || !hasText(cleanedUsername) ||
        !hasText(password))
    {
        lastMessage = "Student ID and all required text are required.";
        return false;
    }

    if (semester < 1 || semester > 12)
    {
        lastMessage = "Semester must be between 1 and 12.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Department not found.";
        return false;
    }

    if (students.searchById(studentId) != nullptr)
    {
        lastMessage = "Student ID already exists.";
        return false;
    }

    if (registrationNumberInUse(cleanedRegistrationNo, 0))
    {
        lastMessage = "Registration number already exists.";
        return false;
    }

    if (emailInUse(cleanedEmail, "", 0))
    {
        lastMessage = "Email already exists.";
        return false;
    }

    if (usernameInUse(cleanedUsername, 0))
    {
        lastMessage = "Username already exists.";
        return false;
    }

    int userId = getNextUserId();

    if (userId == 0)
    {
        lastMessage = "User ID limit reached.";
        return false;
    }

    students.insert(Student(studentId, cleanedRegistrationNo,
        cleanedFullName, departmentId, semester, cleanedEmail,
        cleanedPhone, true));
    Student* student = students.searchById(studentId);
    studentIndex.insert(student);
    users.insert(User(userId, cleanedUsername, password, "Student",
        studentId, true));

    lastMessage = "Student created successfully.";
    return true;
}

bool CampusSystem::updateStudent(const Session& session, int studentId,
    const string& registrationNo, const string& fullName,
    int departmentId, int semester, const string& email,
    const string& phone, const string& username, const string& password)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Student* student = students.searchById(studentId);
    User* user = findRelatedUser("Student", studentId);

    if (student == nullptr || user == nullptr)
    {
        lastMessage = "Student not found.";
        return false;
    }

    string cleanedRegistrationNo = trimText(registrationNo);
    string cleanedFullName = trimText(fullName);
    string cleanedEmail = trimText(email);
    string cleanedPhone = trimText(phone);
    string cleanedUsername = trimText(username);

    if (!hasText(cleanedRegistrationNo) || !hasText(cleanedFullName) ||
        !hasText(cleanedEmail) || !hasText(cleanedPhone) ||
        !hasText(cleanedUsername) || !hasText(password))
    {
        lastMessage = "All student text fields are required.";
        return false;
    }

    if (semester < 1 || semester > 12)
    {
        lastMessage = "Semester must be between 1 and 12.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Department not found.";
        return false;
    }

    if (registrationNumberInUse(cleanedRegistrationNo, studentId))
    {
        lastMessage = "Registration number already exists.";
        return false;
    }

    if (emailInUse(cleanedEmail, "Student", studentId))
    {
        lastMessage = "Email already exists.";
        return false;
    }

    if (usernameInUse(cleanedUsername, user->getUserId()))
    {
        lastMessage = "Username already exists.";
        return false;
    }

    student->setRegistrationNo(cleanedRegistrationNo);
    student->setFullName(cleanedFullName);
    student->setDepartmentId(departmentId);
    student->setSemester(semester);
    student->setEmail(cleanedEmail);
    student->setPhone(cleanedPhone);
    user->setUsername(cleanedUsername);
    user->setPassword(password);

    lastMessage = "Student updated successfully.";
    return true;
}

bool CampusSystem::activateStudent(const Session& session, int studentId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Student* student = students.searchById(studentId);
    User* user = findRelatedUser("Student", studentId);

    if (student == nullptr || user == nullptr)
    {
        lastMessage = "Student not found.";
        return false;
    }

    if (student->getIsActive() && user->getIsActive())
    {
        lastMessage = "Student is already active.";
        return false;
    }

    student->setIsActive(true);
    user->setIsActive(true);

    bool promoted = false;
    FacilityNode* facilityNode = facilities.getFirst();

    while (facilityNode != nullptr)
    {
        int facilityId = facilityNode->getData()->getFacilityId();

        while (promoteReservationWaitlist(facilityId))
        {
            promoted = true;
        }

        facilityNode = facilityNode->getNext();
    }

    EventNode* eventNode = events.getFirst();

    while (eventNode != nullptr)
    {
        int eventId = eventNode->getData()->getEventId();

        while (promoteRegistrationWaitlist(eventId))
        {
            promoted = true;
        }

        eventNode = eventNode->getNext();
    }

    lastMessage = promoted ?
        "Student activated and eligible waitlists were promoted." :
        "Student activated successfully.";
    return true;
}

bool CampusSystem::deactivateStudent(const Session& session, int studentId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Student* student = students.searchById(studentId);
    User* user = findRelatedUser("Student", studentId);

    if (student == nullptr || user == nullptr)
    {
        lastMessage = "Student not found.";
        return false;
    }

    if (!student->getIsActive())
    {
        lastMessage = "Student is already inactive.";
        return false;
    }

    student->setIsActive(false);
    user->setIsActive(false);
    lastMessage = "Student deactivated successfully.";
    return true;
}

Student* CampusSystem::findStudentById(const Session& session,
    int studentId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    if (user->getRole() != "Admin" && user->getRole() != "Staff" &&
        !(user->getRole() == "Student" &&
        user->getRelatedRecordId() == studentId))
    {
        lastMessage = "Access denied for this student profile.";
        return nullptr;
    }

    Student* student = studentIndex.searchById(studentId);

    if (student == nullptr)
    {
        lastMessage = "Student not found.";
        return nullptr;
    }

    lastMessage = "Student found.";
    return student;
}

bool CampusSystem::displayStudentDirectory(const Session& session)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    students.display();
    lastMessage = "Student directory displayed.";
    return true;
}

bool CampusSystem::createStaff(const Session& session, int staffId,
    const string& fullName, int departmentId,
    const string& designation, const string& email,
    const string& phone, const string& username, const string& password)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    string cleanedFullName = trimText(fullName);
    string cleanedDesignation = trimText(designation);
    string cleanedEmail = trimText(email);
    string cleanedPhone = trimText(phone);
    string cleanedUsername = trimText(username);

    if (staffId <= 0 || !hasText(cleanedFullName) ||
        !hasText(cleanedDesignation) || !hasText(cleanedEmail) ||
        !hasText(cleanedPhone) || !hasText(cleanedUsername) ||
        !hasText(password))
    {
        lastMessage = "Staff ID and all required text are required.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Department not found.";
        return false;
    }

    if (staffMembers.searchById(staffId) != nullptr)
    {
        lastMessage = "Staff ID already exists.";
        return false;
    }

    if (emailInUse(cleanedEmail, "", 0))
    {
        lastMessage = "Email already exists.";
        return false;
    }

    if (usernameInUse(cleanedUsername, 0))
    {
        lastMessage = "Username already exists.";
        return false;
    }

    int userId = getNextUserId();

    if (userId == 0)
    {
        lastMessage = "User ID limit reached.";
        return false;
    }

    staffMembers.insert(Staff(staffId, cleanedFullName, departmentId,
        cleanedDesignation, cleanedEmail, cleanedPhone, true));
    users.insert(User(userId, cleanedUsername, password, "Staff",
        staffId, true));

    lastMessage = "Staff member created successfully.";
    return true;
}

bool CampusSystem::updateStaff(const Session& session, int staffId,
    const string& fullName, int departmentId,
    const string& designation, const string& email,
    const string& phone, const string& username, const string& password)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Staff* staffMember = staffMembers.searchById(staffId);
    User* user = findRelatedUser("Staff", staffId);

    if (staffMember == nullptr || user == nullptr)
    {
        lastMessage = "Staff member not found.";
        return false;
    }

    string cleanedFullName = trimText(fullName);
    string cleanedDesignation = trimText(designation);
    string cleanedEmail = trimText(email);
    string cleanedPhone = trimText(phone);
    string cleanedUsername = trimText(username);

    if (!hasText(cleanedFullName) || !hasText(cleanedDesignation) ||
        !hasText(cleanedEmail) || !hasText(cleanedPhone) ||
        !hasText(cleanedUsername) || !hasText(password))
    {
        lastMessage = "All staff text fields are required.";
        return false;
    }

    if (departments.searchById(departmentId) == nullptr)
    {
        lastMessage = "Department not found.";
        return false;
    }

    if (emailInUse(cleanedEmail, "Staff", staffId))
    {
        lastMessage = "Email already exists.";
        return false;
    }

    if (usernameInUse(cleanedUsername, user->getUserId()))
    {
        lastMessage = "Username already exists.";
        return false;
    }

    staffMember->setFullName(cleanedFullName);
    staffMember->setDepartmentId(departmentId);
    staffMember->setDesignation(cleanedDesignation);
    staffMember->setEmail(cleanedEmail);
    staffMember->setPhone(cleanedPhone);
    user->setUsername(cleanedUsername);
    user->setPassword(password);

    lastMessage = "Staff member updated successfully.";
    return true;
}

bool CampusSystem::activateStaff(const Session& session, int staffId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Staff* staffMember = staffMembers.searchById(staffId);
    User* user = findRelatedUser("Staff", staffId);

    if (staffMember == nullptr || user == nullptr)
    {
        lastMessage = "Staff member not found.";
        return false;
    }

    if (staffMember->getIsActive() && user->getIsActive())
    {
        lastMessage = "Staff member is already active.";
        return false;
    }

    staffMember->setIsActive(true);
    user->setIsActive(true);

    bool promoted = false;
    FacilityNode* facilityNode = facilities.getFirst();

    while (facilityNode != nullptr)
    {
        int facilityId = facilityNode->getData()->getFacilityId();

        while (promoteReservationWaitlist(facilityId))
        {
            promoted = true;
        }

        facilityNode = facilityNode->getNext();
    }

    lastMessage = promoted ?
        "Staff member activated and eligible reservations were promoted." :
        "Staff member activated successfully.";
    return true;
}

bool CampusSystem::deactivateStaff(const Session& session, int staffId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Staff* staffMember = staffMembers.searchById(staffId);
    User* user = findRelatedUser("Staff", staffId);

    if (staffMember == nullptr || user == nullptr)
    {
        lastMessage = "Staff member not found.";
        return false;
    }

    if (!staffMember->getIsActive())
    {
        lastMessage = "Staff member is already inactive.";
        return false;
    }

    staffMember->setIsActive(false);
    user->setIsActive(false);
    lastMessage = "Staff member deactivated successfully.";
    return true;
}

Staff* CampusSystem::findStaffById(const Session& session, int staffId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    if (user->getRole() != "Admin" &&
        !(user->getRole() == "Staff" &&
        user->getRelatedRecordId() == staffId))
    {
        lastMessage = "Access denied for this staff profile.";
        return nullptr;
    }

    Staff* staffMember = staffMembers.searchById(staffId);

    if (staffMember == nullptr)
    {
        lastMessage = "Staff member not found.";
        return nullptr;
    }

    lastMessage = "Staff member found.";
    return staffMember;
}

bool CampusSystem::displayStaffDirectory(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (user->getRole() == "Admin")
    {
        staffMembers.display();
        lastMessage = "Staff directory displayed.";
        return true;
    }

    if (user->getRole() != "Staff")
    {
        lastMessage = "Access denied for the staff directory.";
        return false;
    }

    Staff* staffMember = staffMembers.searchById(user->getRelatedRecordId());
    cout << '+' << setfill('-') << setw(71) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(20) << "Staff ID"
        << '|' << setw(50) << staffMember->getStaffId() << '|' << endl;
    cout << left << '|' << setw(20) << "Full Name"
        << '|' << setw(50) << staffMember->getFullName() << '|' << endl;
    cout << left << '|' << setw(20) << "Designation"
        << '|' << setw(50) << staffMember->getDesignation() << '|' << endl;
    cout << left << '|' << setw(20) << "Email"
        << '|' << setw(50) << staffMember->getEmail() << '|' << endl;
    cout << '+' << setfill('-') << setw(71) << "" << '+'
        << setfill(' ') << endl;
    lastMessage = "Staff profile displayed.";
    return true;
}

bool CampusSystem::createFacility(const Session& session, int facilityId,
    const string& name, const string& type, const string& location,
    int capacity, bool isActive)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    string cleanedName = trimText(name);
    string cleanedType = trimText(type);
    string cleanedLocation = trimText(location);

    if (facilityId <= 0 || !hasText(cleanedName) ||
        !hasText(cleanedType) || !hasText(cleanedLocation) || capacity <= 0)
    {
        lastMessage = "Facility ID, text, and capacity are invalid.";
        return false;
    }

    if (facilities.searchById(facilityId) != nullptr)
    {
        lastMessage = "Facility ID already exists.";
        return false;
    }

    if (facilities.searchByName(cleanedName) != nullptr)
    {
        lastMessage = "Facility name already exists.";
        return false;
    }

    facilities.insert(Facility(facilityId, cleanedName, cleanedType,
        cleanedLocation, capacity, isActive));
    lastMessage = "Facility created successfully.";
    return true;
}

bool CampusSystem::updateFacility(const Session& session, int facilityId,
    const string& name, const string& type, const string& location,
    int capacity, bool isActive)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Facility* facility = facilities.searchById(facilityId);

    if (facility == nullptr)
    {
        lastMessage = "Facility not found.";
        return false;
    }

    string cleanedName = trimText(name);
    string cleanedType = trimText(type);
    string cleanedLocation = trimText(location);

    if (!hasText(cleanedName) || !hasText(cleanedType) ||
        !hasText(cleanedLocation) || capacity <= 0)
    {
        lastMessage = "Facility text and capacity are invalid.";
        return false;
    }

    Facility* nameMatch = facilities.searchByName(cleanedName);

    if (nameMatch != nullptr && nameMatch->getFacilityId() != facilityId)
    {
        lastMessage = "Facility name already exists.";
        return false;
    }

    bool wasInactive = !facility->getIsActive();
    facility->setName(cleanedName);
    facility->setType(cleanedType);
    facility->setLocation(cleanedLocation);
    facility->setCapacity(capacity);
    facility->setIsActive(isActive);
    bool promoted = false;

    if (wasInactive && isActive)
    {
        while (promoteReservationWaitlist(facilityId))
        {
            promoted = true;
        }
    }

    lastMessage = promoted ?
        "Facility updated and waitlisted reservations were promoted." :
        "Facility updated successfully.";
    return true;
}

bool CampusSystem::displayFacilities(const Session& session)
{
    if (getSessionUser(session) == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    facilities.display();
    lastMessage = facilities.isEmpty() ?
        "No facilities found." : "Facilities displayed.";
    return true;
}

Reservation* CampusSystem::requestReservation(const Session& session,
    int facilityId, const string& bookingDate, int startHour,
    int endHour, bool joinWaitlist)
{
    User* requester = getSessionUser(session);

    if (requester == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    Facility* facility = facilities.searchById(facilityId);

    if (facility == nullptr || !facility->getIsActive())
    {
        lastMessage = "An active facility is required.";
        return nullptr;
    }

    if (!isValidDate(bookingDate))
    {
        lastMessage = "Booking date must use YYYY-MM-DD format.";
        return nullptr;
    }

    if (startHour < 0 || startHour >= endHour || endHour > 24)
    {
        lastMessage = "Reservation hours must satisfy 0 <= start < end <= 24.";
        return nullptr;
    }

    bool conflict = hasReservationConflict(facilityId, bookingDate,
        startHour, endHour, 0);

    if (conflict && !joinWaitlist)
    {
        lastMessage = "The requested time conflicts with a reservation.";
        return nullptr;
    }

    string status = conflict ? "Waitlisted" : "Confirmed";
    int reservationId = getNextReservationId();

    if (reservationId == 0)
    {
        lastMessage = "Reservation ID limit reached.";
        return nullptr;
    }

    Reservation* reservation = reservations.insert(Reservation(
        reservationId, requester->getUserId(), facilityId, bookingDate,
        startHour, endHour, status));
    lastMessage = status == "Confirmed" ?
        "Reservation confirmed." : "Reservation added to the waitlist.";
    return reservation;
}

Reservation* CampusSystem::findReservation(const Session& session,
    int reservationId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    Reservation* reservation = reservations.searchById(reservationId);

    if (reservation == nullptr)
    {
        lastMessage = "Reservation not found.";
        return nullptr;
    }

    if (user->getRole() != "Admin" &&
        reservation->getRequesterUserId() != user->getUserId())
    {
        lastMessage = "Access denied for this reservation.";
        return nullptr;
    }

    lastMessage = "Reservation found.";
    return reservation;
}

bool CampusSystem::displayReservations(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (user->getRole() == "Admin")
    {
        reservations.display();
        lastMessage = "Reservations displayed.";
        return true;
    }

    ReservationNode* current = reservations.getFirst();
    bool found = false;

    while (current != nullptr)
    {
        if (current->getData()->getRequesterUserId() == user->getUserId())
        {
            found = true;
            break;
        }

        current = current->getNext();
    }

    if (!found)
    {
        cout << "You have no reservations." << endl;
        lastMessage = "No reservations found for this user.";
        return true;
    }

    cout << '+' << setfill('-') << setw(85) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(10) << "ID"
        << '|' << setw(14) << "Facility"
        << '|' << setw(18) << "Date"
        << '|' << setw(12) << "Start"
        << '|' << setw(12) << "End"
        << '|' << setw(14) << "Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(85) << "" << '+'
        << setfill(' ') << endl;

    current = reservations.getFirst();

    while (current != nullptr)
    {
        Reservation* reservation = current->getData();

        if (reservation->getRequesterUserId() == user->getUserId())
        {
            cout << left << '|' << setw(10)
                << reservation->getReservationId()
                << '|' << setw(14) << reservation->getFacilityId()
                << '|' << setw(18) << reservation->getBookingDate()
                << '|' << setw(12) << reservation->getStartHour()
                << '|' << setw(12) << reservation->getEndHour()
                << '|' << setw(14) << reservation->getStatus()
                << '|' << endl;
        }

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(85) << "" << '+'
        << setfill(' ') << endl;
    lastMessage = "Your reservations were displayed.";
    return true;
}

bool CampusSystem::cancelReservation(const Session& session,
    int reservationId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    Reservation* reservation = reservations.searchById(reservationId);

    if (reservation == nullptr)
    {
        lastMessage = "Reservation not found.";
        return false;
    }

    if (user->getRole() != "Admin" &&
        reservation->getRequesterUserId() != user->getUserId())
    {
        lastMessage = "Access denied for this reservation.";
        return false;
    }

    if (reservation->getStatus() != "Confirmed" &&
        reservation->getStatus() != "Waitlisted")
    {
        lastMessage = "Only confirmed or waitlisted reservations can be cancelled.";
        return false;
    }

    string previousStatus = reservation->getStatus();
    reservation->setStatus("Cancelled");
    bool promoted = false;

    if (previousStatus == "Confirmed")
    {
        while (promoteReservationWaitlist(reservation->getFacilityId()))
        {
            promoted = true;
        }
    }

    if (!promoted)
    {
        undoStack.push(UndoAction("CancelReservation", reservationId,
            previousStatus));
    }

    lastMessage = promoted ?
        "Reservation cancelled and eligible waitlisted reservations were promoted." :
        "Reservation cancelled. The action can be undone.";
    return true;
}

bool CampusSystem::undoLastReservationAction(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    UndoAction* action = undoStack.peek();

    if (action == nullptr || action->getActionType() != "CancelReservation")
    {
        lastMessage = "No reservation cancellation is available to undo.";
        return false;
    }

    Reservation* reservation = reservations.searchById(action->getRecordId());

    if (reservation == nullptr)
    {
        lastMessage = "The reservation for this undo action was not found.";
        return false;
    }

    if (user->getRole() != "Admin" &&
        reservation->getRequesterUserId() != user->getUserId())
    {
        lastMessage = "Access denied for this undo action.";
        return false;
    }

    if (reservation->getStatus() != "Cancelled")
    {
        lastMessage = "The reservation is no longer cancelled.";
        return false;
    }

    string previousStatus = action->getPreviousValue();

    if (previousStatus != "Confirmed" && previousStatus != "Waitlisted")
    {
        lastMessage = "The undo action has an invalid previous status.";
        return false;
    }

    Facility* facility = facilities.searchById(reservation->getFacilityId());
    User* requester = users.searchById(reservation->getRequesterUserId());

    if (facility == nullptr || !facility->getIsActive() ||
        requester == nullptr || !requester->getIsActive() ||
        !isValidDate(reservation->getBookingDate()) ||
        reservation->getStartHour() < 0 ||
        reservation->getStartHour() >= reservation->getEndHour() ||
        reservation->getEndHour() > 24)
    {
        lastMessage = "The reservation is no longer eligible for restoration.";
        return false;
    }

    if (previousStatus == "Confirmed" &&
        hasReservationConflict(reservation->getFacilityId(),
        reservation->getBookingDate(), reservation->getStartHour(),
        reservation->getEndHour(), reservation->getReservationId()))
    {
        lastMessage = "The reservation cannot be restored because of a conflict.";
        return false;
    }

    reservation->setStatus(previousStatus);
    UndoAction removedAction;
    undoStack.pop(removedAction);
    lastMessage = "Reservation cancellation undone successfully.";
    return true;
}

Complaint* CampusSystem::submitComplaint(const Session& session,
    const string& category, const string& description)
{
    if (!hasRole(session, "Student"))
    {
        lastMessage = "Access denied. Student role required.";
        return nullptr;
    }

    string cleanedCategory = trimText(category);
    string cleanedDescription = trimText(description);

    if (!hasText(cleanedCategory) || !hasText(cleanedDescription))
    {
        lastMessage = "Complaint category and description are required.";
        return nullptr;
    }

    int complaintId = getNextComplaintId();

    if (complaintId == 0)
    {
        lastMessage = "Complaint ID limit reached.";
        return nullptr;
    }

    Complaint* complaint = complaints.insert(Complaint(complaintId,
        session.getRelatedRecordId(), cleanedCategory, cleanedDescription, 2,
        "Open", 0, ""));
    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint submitted successfully.";
    return complaint;
}

Complaint* CampusSystem::findComplaint(const Session& session,
    int complaintId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    Complaint* complaint = complaints.searchById(complaintId);

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return nullptr;
    }

    bool allowed = user->getRole() == "Admin" ||
        (user->getRole() == "Staff" &&
        complaint->getAssignedStaffId() == user->getRelatedRecordId()) ||
        (user->getRole() == "Student" &&
        complaint->getStudentId() == user->getRelatedRecordId());

    if (!allowed)
    {
        lastMessage = "Access denied for this complaint.";
        return nullptr;
    }

    lastMessage = "Complaint found.";
    return complaint;
}

bool CampusSystem::displayComplaints(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (user->getRole() == "Admin")
    {
        complaints.display();
        lastMessage = "Complaints displayed.";
        return true;
    }

    ComplaintNode* current = complaints.getFirst();
    bool found = false;

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();
        bool visible = (user->getRole() == "Staff" &&
            complaint->getAssignedStaffId() == user->getRelatedRecordId()) ||
            (user->getRole() == "Student" &&
            complaint->getStudentId() == user->getRelatedRecordId());

        if (visible)
        {
            found = true;
            break;
        }

        current = current->getNext();
    }

    if (!found)
    {
        cout << "No complaints are visible for this account." << endl;
        lastMessage = "No visible complaints found.";
        return true;
    }

    cout << '+' << setfill('-') << setw(107) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(10) << "ID"
        << '|' << setw(18) << "Category"
        << '|' << setw(36) << "Description"
        << '|' << setw(12) << "Priority"
        << '|' << setw(16) << "Status"
        << '|' << setw(10) << "Staff" << '|' << endl;
    cout << '+' << setfill('-') << setw(107) << "" << '+'
        << setfill(' ') << endl;

    current = complaints.getFirst();

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();
        bool visible = (user->getRole() == "Staff" &&
            complaint->getAssignedStaffId() == user->getRelatedRecordId()) ||
            (user->getRole() == "Student" &&
            complaint->getStudentId() == user->getRelatedRecordId());

        if (visible)
        {
            cout << left << '|' << setw(10) << complaint->getComplaintId()
                << '|' << setw(18) << complaint->getCategory()
                << '|' << setw(36) << complaint->getDescription()
                << '|' << setw(12) << complaint->getPriority()
                << '|' << setw(16) << complaint->getStatus()
                << '|' << setw(10) << complaint->getAssignedStaffId()
                << '|' << endl;
        }

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(107) << "" << '+'
        << setfill(' ') << endl;
    lastMessage = "Visible complaints displayed.";
    return true;
}

bool CampusSystem::changeComplaintPriority(const Session& session,
    int complaintId, int priority)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Complaint* complaint = complaints.searchById(complaintId);

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return false;
    }

    if (priority < 1 || priority > 4)
    {
        lastMessage = "Complaint priority must be between 1 and 4.";
        return false;
    }

    if (complaint->getStatus() == "Resolved" ||
        complaint->getStatus() == "Closed")
    {
        lastMessage = "Resolved or closed complaints are not active.";
        return false;
    }

    complaint->setPriority(priority);
    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint priority updated.";
    return true;
}

bool CampusSystem::assignComplaint(const Session& session,
    int complaintId, int staffId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Complaint* complaint = complaints.searchById(complaintId);
    Staff* staffMember = staffMembers.searchById(staffId);

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return false;
    }

    if (staffMember == nullptr || !staffMember->getIsActive())
    {
        lastMessage = "An active staff member is required.";
        return false;
    }

    if (complaint->getStatus() == "Resolved" ||
        complaint->getStatus() == "Closed")
    {
        lastMessage = "Resolved or closed complaints cannot be assigned.";
        return false;
    }

    complaint->setAssignedStaffId(staffId);

    if (complaint->getStatus() == "Open")
    {
        complaint->setStatus("Assigned");
    }

    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint assigned successfully.";
    return true;
}

bool CampusSystem::startComplaint(const Session& session, int complaintId)
{
    User* user = getSessionUser(session);
    Complaint* complaint = complaints.searchById(complaintId);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return false;
    }

    if (user->getRole() != "Admin" &&
        !(user->getRole() == "Staff" &&
        complaint->getAssignedStaffId() == user->getRelatedRecordId()))
    {
        lastMessage = "Access denied for this complaint.";
        return false;
    }

    if (complaint->getStatus() != "Assigned")
    {
        lastMessage = "Only assigned complaints can be started.";
        return false;
    }

    complaint->setStatus("InProgress");
    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint moved to InProgress.";
    return true;
}

bool CampusSystem::resolveComplaint(const Session& session,
    int complaintId, const string& resolutionNote)
{
    User* user = getSessionUser(session);
    Complaint* complaint = complaints.searchById(complaintId);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return false;
    }

    if (user->getRole() != "Admin" &&
        !(user->getRole() == "Staff" &&
        complaint->getAssignedStaffId() == user->getRelatedRecordId()))
    {
        lastMessage = "Access denied for this complaint.";
        return false;
    }

    if (complaint->getStatus() != "InProgress")
    {
        lastMessage = "Only in-progress complaints can be resolved.";
        return false;
    }

    string cleanedResolutionNote = trimText(resolutionNote);

    if (!hasText(cleanedResolutionNote))
    {
        lastMessage = "A resolution note is required.";
        return false;
    }

    complaint->setResolutionNote(cleanedResolutionNote);
    complaint->setStatus("Resolved");
    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint resolved successfully.";
    return true;
}

bool CampusSystem::closeComplaint(const Session& session, int complaintId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    Complaint* complaint = complaints.searchById(complaintId);

    if (complaint == nullptr)
    {
        lastMessage = "Complaint not found.";
        return false;
    }

    if (complaint->getStatus() != "Resolved")
    {
        lastMessage = "Only resolved complaints can be closed.";
        return false;
    }

    complaint->setStatus("Closed");
    rebuildComplaintPriorityQueue();
    lastMessage = "Complaint closed successfully.";
    return true;
}

Event* CampusSystem::createEvent(const Session& session,
    const string& name, const string& date, int capacity)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return nullptr;
    }

    string cleanedName = trimText(name);
    string cleanedDate = trimText(date);

    if (!hasText(cleanedName) || !isValidDate(cleanedDate) || capacity <= 0)
    {
        lastMessage = "Event name, YYYY-MM-DD date, and capacity are required.";
        return nullptr;
    }

    int eventId = getNextEventId();

    if (eventId == 0)
    {
        lastMessage = "Event ID limit reached.";
        return nullptr;
    }

    Event* event = events.insert(Event(eventId, cleanedName, cleanedDate,
        capacity, "Draft"));
    lastMessage = "Event created as Draft.";
    return event;
}

bool CampusSystem::updateEvent(const Session& session, int eventId,
    const string& name, const string& date, int capacity)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    Event* event = events.searchById(eventId);

    if (event == nullptr)
    {
        lastMessage = "Event not found.";
        return false;
    }

    string cleanedName = trimText(name);
    string cleanedDate = trimText(date);

    if (!hasText(cleanedName) || !isValidDate(cleanedDate) || capacity <= 0)
    {
        lastMessage = "Event name, YYYY-MM-DD date, and capacity are required.";
        return false;
    }

    if (capacity < countOccupiedEventSeats(eventId))
    {
        lastMessage = "Capacity cannot be below occupied seats.";
        return false;
    }

    int previousCapacity = event->getCapacity();
    event->setName(cleanedName);
    event->setDate(cleanedDate);
    event->setCapacity(capacity);
    bool promoted = false;

    if (event->getStatus() == "Published" && capacity > previousCapacity)
    {
        while (promoteRegistrationWaitlist(eventId))
        {
            promoted = true;
        }
    }

    lastMessage = promoted ?
        "Event updated and waitlisted registrations were promoted." :
        "Event updated successfully.";
    return true;
}

bool CampusSystem::publishEvent(const Session& session, int eventId)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    Event* event = events.searchById(eventId);

    if (event == nullptr)
    {
        lastMessage = "Event not found.";
        return false;
    }

    if (event->getStatus() != "Draft")
    {
        lastMessage = "Only draft events can be published.";
        return false;
    }

    event->setStatus("Published");
    lastMessage = "Event published successfully.";
    return true;
}

bool CampusSystem::completeEvent(const Session& session, int eventId)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    Event* event = events.searchById(eventId);

    if (event == nullptr)
    {
        lastMessage = "Event not found.";
        return false;
    }

    if (event->getStatus() != "Draft" &&
        event->getStatus() != "Published")
    {
        lastMessage = "Only draft or published events can be completed.";
        return false;
    }

    event->setStatus("Completed");
    lastMessage = "Event completed successfully.";
    return true;
}

bool CampusSystem::cancelEvent(const Session& session, int eventId)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    Event* event = events.searchById(eventId);

    if (event == nullptr)
    {
        lastMessage = "Event not found.";
        return false;
    }

    if (event->getStatus() != "Draft" &&
        event->getStatus() != "Published")
    {
        lastMessage = "Only draft or published events can be cancelled.";
        return false;
    }

    event->setStatus("Cancelled");
    lastMessage = "Event cancelled successfully.";
    return true;
}

bool CampusSystem::displayEvents(const Session& session)
{
    if (getSessionUser(session) == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    events.display();
    lastMessage = events.isEmpty() ? "No events found." :
        "Events displayed.";
    return true;
}

EventRegistration* CampusSystem::registerForEvent(const Session& session,
    int eventId)
{
    if (!hasRole(session, "Student"))
    {
        lastMessage = "Access denied. Student role required.";
        return nullptr;
    }

    Event* event = events.searchById(eventId);

    if (event == nullptr || event->getStatus() != "Published")
    {
        lastMessage = "A published event is required.";
        return nullptr;
    }

    int studentId = session.getRelatedRecordId();

    if (hasActiveRegistration(eventId, studentId, 0))
    {
        lastMessage = "An active registration already exists.";
        return nullptr;
    }

    string status = countOccupiedEventSeats(eventId) < event->getCapacity() ?
        "Registered" : "Waitlisted";
    int registrationId = getNextRegistrationId();

    if (registrationId == 0)
    {
        lastMessage = "Event registration ID limit reached.";
        return nullptr;
    }

    EventRegistration* registration = registrations.insert(
        EventRegistration(registrationId, eventId, studentId, status));
    lastMessage = status == "Registered" ?
        "Event registration confirmed." :
        "Event registration added to the waitlist.";
    return registration;
}

EventRegistration* CampusSystem::findEventRegistration(
    const Session& session, int registrationId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    EventRegistration* registration = registrations.searchById(
        registrationId);

    if (registration == nullptr)
    {
        lastMessage = "Event registration not found.";
        return nullptr;
    }

    if (user->getRole() != "Admin" && user->getRole() != "Staff" &&
        !(user->getRole() == "Student" &&
        registration->getStudentId() == user->getRelatedRecordId()))
    {
        lastMessage = "Access denied for this event registration.";
        return nullptr;
    }

    lastMessage = "Event registration found.";
    return registration;
}

bool CampusSystem::cancelEventRegistration(const Session& session,
    int registrationId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    EventRegistration* registration = registrations.searchById(
        registrationId);

    if (registration == nullptr)
    {
        lastMessage = "Event registration not found.";
        return false;
    }

    if (user->getRole() != "Admin" &&
        !(user->getRole() == "Student" &&
        registration->getStudentId() == user->getRelatedRecordId()))
    {
        lastMessage = "Access denied for this event registration.";
        return false;
    }

    if (registration->getStatus() != "Registered" &&
        registration->getStatus() != "Waitlisted")
    {
        lastMessage = "Only registered or waitlisted records can be cancelled.";
        return false;
    }

    bool hadSeat = registration->getStatus() == "Registered";
    int eventId = registration->getEventId();
    registration->setStatus("Cancelled");
    bool promoted = false;

    if (hadSeat)
    {
        while (promoteRegistrationWaitlist(eventId))
        {
            promoted = true;
        }
    }

    lastMessage = promoted ?
        "Registration cancelled and eligible waitlisted students were promoted." :
        "Event registration cancelled.";
    return true;
}

bool CampusSystem::displayEventRegistrations(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (user->getRole() == "Admin" || user->getRole() == "Staff")
    {
        registrations.display();
        lastMessage = registrations.isEmpty() ?
            "No event registrations found." :
            "Event registrations displayed.";
        return true;
    }

    EventRegistrationNode* current = registrations.getFirst();
    bool found = false;

    while (current != nullptr)
    {
        if (current->getData()->getStudentId() ==
            user->getRelatedRecordId())
        {
            found = true;
            break;
        }

        current = current->getNext();
    }

    if (!found)
    {
        cout << "You have no event registrations." << endl;
        lastMessage = "No event registrations found for this student.";
        return true;
    }

    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(18) << " Registration ID"
        << '|' << setw(14) << " Event ID"
        << '|' << setw(14) << " Student ID"
        << '|' << setw(18) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;

    current = registrations.getFirst();

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();

        if (registration->getStudentId() == user->getRelatedRecordId())
        {
            cout << left << '|' << setw(18)
                << registration->getRegistrationId()
                << '|' << setw(14) << registration->getEventId()
                << '|' << setw(14) << registration->getStudentId()
                << '|' << setw(18) << registration->getStatus()
                << '|' << endl;
        }

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(67) << "" << '+'
        << setfill(' ') << endl;
    lastMessage = "Your event registrations were displayed.";
    return true;
}

Request* CampusSystem::submitRequest(const Session& session,
    const string& requestType, const string& description)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    string cleanedRequestType = trimText(requestType);
    string cleanedDescription = trimText(description);

    if (!hasText(cleanedRequestType) || !hasText(cleanedDescription))
    {
        lastMessage = "Request type and description are required.";
        return nullptr;
    }

    int requestId = getNextRequestId();

    if (requestId == 0)
    {
        lastMessage = "Request ID limit reached.";
        return nullptr;
    }

    Request* request = requests.insert(Request(requestId, user->getUserId(),
        cleanedRequestType, cleanedDescription, "Pending"));
    pendingRequestQueue.enqueue(request);
    lastMessage = "Request submitted successfully.";
    return request;
}

Request* CampusSystem::findRequest(const Session& session, int requestId)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return nullptr;
    }

    Request* request = requests.searchById(requestId);

    if (request == nullptr)
    {
        lastMessage = "Request not found.";
        return nullptr;
    }

    if (user->getRole() != "Admin" && user->getRole() != "Staff" &&
        request->getSubmittedById() != user->getUserId())
    {
        lastMessage = "Access denied for this request.";
        return nullptr;
    }

    lastMessage = "Request found.";
    return request;
}

bool CampusSystem::processNextRequest(const Session& session,
    const string& decision)
{
    if (!hasRole(session, "Admin") && !hasRole(session, "Staff"))
    {
        lastMessage = "Access denied. Administrator or staff role required.";
        return false;
    }

    if (decision != "Approved" && decision != "Rejected")
    {
        lastMessage = "Decision must be Approved or Rejected.";
        return false;
    }

    Request* request = pendingRequestQueue.peek();

    if (request == nullptr)
    {
        lastMessage = "There are no pending requests.";
        return false;
    }

    request->setStatus(decision);
    pendingRequestQueue.dequeue();
    lastMessage = "Request processed successfully.";
    return true;
}

bool CampusSystem::displayRequests(const Session& session)
{
    User* user = getSessionUser(session);

    if (user == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return false;
    }

    if (user->getRole() == "Admin" || user->getRole() == "Staff")
    {
        requests.display();
        lastMessage = requests.isEmpty() ?
            "No requests found." : "Requests displayed.";
        return true;
    }

    RequestListNode* current = requests.getFirst();
    bool found = false;

    while (current != nullptr)
    {
        if (current->getData()->getSubmittedById() == user->getUserId())
        {
            found = true;
            break;
        }

        current = current->getNext();
    }

    if (!found)
    {
        cout << "You have no requests." << endl;
        lastMessage = "No requests found for this user.";
        return true;
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(12) << " Request ID"
        << '|' << setw(16) << " Submitted By"
        << '|' << setw(22) << " Request Type"
        << '|' << setw(32) << " Description"
        << '|' << setw(14) << " Status" << '|' << endl;
    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;

    current = requests.getFirst();

    while (current != nullptr)
    {
        Request* request = current->getData();

        if (request->getSubmittedById() == user->getUserId())
        {
            cout << left << '|' << setw(12) << request->getRequestId()
                << '|' << setw(16) << request->getSubmittedById()
                << '|' << setw(22) << request->getRequestType()
                << '|' << setw(32) << request->getDescription()
                << '|' << setw(14) << request->getStatus()
                << '|' << endl;
        }

        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
    lastMessage = "Your requests were displayed.";
    return true;
}

bool CampusSystem::addCampusLocation(const Session& session,
    const string& locationId, const string& locationName)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    if (!hasText(locationId) || !hasText(locationName))
    {
        lastMessage = "Location ID and name are required.";
        return false;
    }

    if (!campusGraph.addLocation(locationId, locationName))
    {
        lastMessage = "Location ID already exists or is invalid.";
        return false;
    }

    lastMessage = "Campus location added successfully.";
    return true;
}

bool CampusSystem::addCampusConnection(const Session& session,
    const string& firstLocationId, const string& secondLocationId)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    if (!campusGraph.addConnection(firstLocationId, secondLocationId))
    {
        lastMessage = "Campus connection is invalid or already exists.";
        return false;
    }

    lastMessage = "Campus connection added successfully.";
    return true;
}

string CampusSystem::findCampusRoute(const Session& session,
    const string& startLocationId, const string& destinationLocationId)
{
    if (getSessionUser(session) == nullptr)
    {
        lastMessage = "Access denied. Login required.";
        return "";
    }

    string route = campusGraph.findRoute(startLocationId,
        destinationLocationId);

    if (route == "")
    {
        lastMessage = "No campus route was found.";
        return "";
    }

    lastMessage = "Campus route found.";
    return route;
}

bool CampusSystem::displaySummaryReport(const Session& session)
{
    if (!hasRole(session, "Admin"))
    {
        lastMessage = "Access denied. Administrator role required.";
        return false;
    }

    int activeStudents = 0;
    int activeStaff = 0;
    int activeFacilities = 0;
    int confirmedReservations = 0;
    int waitlistedReservations = 0;
    int cancelledReservations = 0;
    int openComplaints = 0;
    int assignedComplaints = 0;
    int inProgressComplaints = 0;
    int resolvedComplaints = 0;
    int closedComplaints = 0;
    int publishedEvents = 0;
    int registeredRegistrations = 0;
    int waitlistedRegistrations = 0;
    int pendingRequests = 0;
    int processedRequests = 0;

    StudentNode* studentNode = students.getFirst();

    while (studentNode != nullptr)
    {
        if (studentNode->getData()->getIsActive())
        {
            activeStudents++;
        }

        studentNode = studentNode->getNext();
    }

    StaffNode* staffNode = staffMembers.getFirst();

    while (staffNode != nullptr)
    {
        if (staffNode->getData()->getIsActive())
        {
            activeStaff++;
        }

        staffNode = staffNode->getNext();
    }

    FacilityNode* facilityNode = facilities.getFirst();

    while (facilityNode != nullptr)
    {
        if (facilityNode->getData()->getIsActive())
        {
            activeFacilities++;
        }

        facilityNode = facilityNode->getNext();
    }

    ReservationNode* reservationNode = reservations.getFirst();

    while (reservationNode != nullptr)
    {
        string status = reservationNode->getData()->getStatus();

        if (status == "Confirmed")
        {
            confirmedReservations++;
        }
        else if (status == "Waitlisted")
        {
            waitlistedReservations++;
        }
        else if (status == "Cancelled")
        {
            cancelledReservations++;
        }

        reservationNode = reservationNode->getNext();
    }

    ComplaintNode* complaintNode = complaints.getFirst();

    while (complaintNode != nullptr)
    {
        string status = complaintNode->getData()->getStatus();

        if (status == "Open")
        {
            openComplaints++;
        }
        else if (status == "Assigned")
        {
            assignedComplaints++;
        }
        else if (status == "InProgress")
        {
            inProgressComplaints++;
        }
        else if (status == "Resolved")
        {
            resolvedComplaints++;
        }
        else if (status == "Closed")
        {
            closedComplaints++;
        }

        complaintNode = complaintNode->getNext();
    }

    EventNode* eventNode = events.getFirst();

    while (eventNode != nullptr)
    {
        if (eventNode->getData()->getStatus() == "Published")
        {
            publishedEvents++;
        }

        eventNode = eventNode->getNext();
    }

    EventRegistrationNode* registrationNode = registrations.getFirst();

    while (registrationNode != nullptr)
    {
        string status = registrationNode->getData()->getStatus();

        if (status == "Registered")
        {
            registeredRegistrations++;
        }
        else if (status == "Waitlisted")
        {
            waitlistedRegistrations++;
        }

        registrationNode = registrationNode->getNext();
    }

    RequestListNode* requestNode = requests.getFirst();

    while (requestNode != nullptr)
    {
        if (requestNode->getData()->getStatus() == "Pending")
        {
            pendingRequests++;
        }
        else
        {
            processedRequests++;
        }

        requestNode = requestNode->getNext();
    }

    cout << '+' << setfill('-') << setw(55) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(42) << "CampusConnect Summary"
        << '|' << setw(12) << "Count" << '|' << endl;
    cout << '+' << setfill('-') << setw(55) << "" << '+'
        << setfill(' ') << endl;
    displaySummaryRow("Active students", activeStudents);
    displaySummaryRow("Active staff", activeStaff);
    displaySummaryRow("Active facilities", activeFacilities);
    displaySummaryRow("Confirmed reservations", confirmedReservations);
    displaySummaryRow("Waitlisted reservations", waitlistedReservations);
    displaySummaryRow("Cancelled reservations", cancelledReservations);
    displaySummaryRow("Open complaints", openComplaints);
    displaySummaryRow("Assigned complaints", assignedComplaints);
    displaySummaryRow("In-progress complaints", inProgressComplaints);
    displaySummaryRow("Resolved complaints", resolvedComplaints);
    displaySummaryRow("Closed complaints", closedComplaints);
    displaySummaryRow("Published events", publishedEvents);
    displaySummaryRow("Registered event registrations",
        registeredRegistrations);
    displaySummaryRow("Waitlisted event registrations",
        waitlistedRegistrations);
    displaySummaryRow("Pending requests", pendingRequests);
    displaySummaryRow("Processed requests", processedRequests);
    cout << '+' << setfill('-') << setw(55) << "" << '+'
        << setfill(' ') << endl;

    lastMessage = "Summary report displayed.";
    return true;
}

const UserList& CampusSystem::getUsers() const
{
    return users;
}

const DepartmentList& CampusSystem::getDepartments() const
{
    return departments;
}

const StudentList& CampusSystem::getStudents() const
{
    return students;
}

const StaffList& CampusSystem::getStaffMembers() const
{
    return staffMembers;
}

const FacilityList& CampusSystem::getFacilities() const
{
    return facilities;
}

const ReservationList& CampusSystem::getReservations() const
{
    return reservations;
}

const ComplaintList& CampusSystem::getComplaints() const
{
    return complaints;
}

const EventList& CampusSystem::getEvents() const
{
    return events;
}

const EventRegistrationList& CampusSystem::getEventRegistrations() const
{
    return registrations;
}

const RequestList& CampusSystem::getRequests() const
{
    return requests;
}

const StudentBST& CampusSystem::getStudentIndex() const
{
    return studentIndex;
}

const ComplaintPriorityQueue& CampusSystem::getComplaintPriorityQueue() const
{
    return complaintPriorityQueue;
}

const PendingRequestQueue& CampusSystem::getPendingRequestQueue() const
{
    return pendingRequestQueue;
}

const UndoStack& CampusSystem::getUndoStack() const
{
    return undoStack;
}

const CampusGraph& CampusSystem::getCampusGraph() const
{
    return campusGraph;
}

#endif
