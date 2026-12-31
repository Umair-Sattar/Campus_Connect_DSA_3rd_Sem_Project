#ifndef CONSOLE_APP_H
#define CONSOLE_APP_H

#include<string>
#include"../Classes/Session.h"

using namespace std;

class CampusSystem;
class FileManager;
class Student;
class Staff;

class ConsoleApp
{
private:
    CampusSystem& system;
    FileManager& fileManager;
    Session session;
    bool exitRequested;
    bool sessionEnded;
    bool fatalError;

    int readInt(const string& prompt, int minimum, int maximum);
    string readRequiredText(const string& prompt);
    string readOptionalText(const string& prompt);
    bool readYesNo(const string& prompt);
    string trimText(const string& value) const;
    bool containsReservedCharacter(const string& value) const;
    string numberText(int value) const;
    void clearScreen() const;
    void pauseScreen() const;

    bool saveChanges();
    void handleMutation(bool success);
    bool loginFlow();
    void adminMenu();
    void staffMenu();
    void studentMenu();

    void departmentsMenu();
    void studentsMenu();
    void staffMembersMenu();
    void facilitiesMenu();
    void reservationsMenu();
    void complaintsMenu();
    void eventsMenu();
    void requestsMenu();
    void navigationMenu();
    void reportsMenu();
    void dsaMenu();

    void displayStudentRecord(const Student& student) const;
    void displayStaffRecord(const Staff& staffMember) const;
    void displayDetailStart(const string& title) const;
    void displayDetailRow(const string& label, const string& value) const;
    void displayDetailEnd() const;
    void displayCampusGraph() const;
    void displaySampleDsaStructures(int choice) const;

public:
    ConsoleApp(CampusSystem& system, FileManager& fileManager);
    int run();
};

// Function definitions
#include<iostream>
#include<iomanip>
#include<sstream>
#include<cstdlib>
#include"../Modules/CampusSystem.h"
#include"../FileHandling/FileManager.h"
#include"../Classes/Student.h"
#include"../Classes/Staff.h"

using namespace std;

ConsoleApp::ConsoleApp(CampusSystem& system, FileManager& fileManager)
    : system(system), fileManager(fileManager)
{
    exitRequested = false;
    sessionEnded = true;
    fatalError = false;
}

void ConsoleApp::clearScreen() const
{
    if (exitRequested)
    {
        return;
    }

#ifdef _WIN32
    ::system("cls");
#else
    ::system("clear");
#endif
}

void ConsoleApp::pauseScreen() const
{
    cout << "\nPress Enter to continue...";
    string ignored;
    getline(cin, ignored);
}

string ConsoleApp::trimText(const string& value) const
{
    int start = 0;
    int end = static_cast<int>(value.length()) - 1;

    while (start <= end &&
        (value.at(start) == ' ' || value.at(start) == '\t' ||
        value.at(start) == '\r' || value.at(start) == '\n'))
    {
        start++;
    }

    while (end >= start &&
        (value.at(end) == ' ' || value.at(end) == '\t' ||
        value.at(end) == '\r' || value.at(end) == '\n'))
    {
        end--;
    }

    if (start > end)
    {
        return "";
    }

    return value.substr(start, end - start + 1);
}

bool ConsoleApp::containsReservedCharacter(const string& value) const
{
    for (int index = 0; index < static_cast<int>(value.length()); index++)
    {
        char character = value.at(index);

        if (character == '|' || character == '\r' || character == '\n')
        {
            return true;
        }
    }

    return false;
}

string ConsoleApp::numberText(int value) const
{
    ostringstream output;
    output << value;
    return output.str();
}

int ConsoleApp::readInt(const string& prompt, int minimum, int maximum)
{
    do
    {
        cout << prompt;
        string input;

        if (!getline(cin, input))
        {
            cout << "Input ended. Closing CampusConnect." << endl;
            exitRequested = true;
            sessionEnded = true;
            return minimum - 1;
        }

        string cleaned = trimText(input);
        bool valid = !cleaned.empty();
        bool negative = false;
        int position = 0;

        if (valid && (cleaned.at(0) == '-' || cleaned.at(0) == '+'))
        {
            negative = cleaned.at(0) == '-';
            position++;
            valid = position < static_cast<int>(cleaned.length());
        }

        long long parsed = 0;

        while (valid && position < static_cast<int>(cleaned.length()))
        {
            char character = cleaned.at(position);

            if (character < '0' || character > '9')
            {
                valid = false;
                break;
            }

            int digit = character - '0';

            if (parsed > (2147483648LL - digit) / 10)
            {
                valid = false;
                break;
            }

            parsed = parsed * 10 + digit;
            position++;
        }

        if (valid && !negative && parsed > 2147483647LL)
        {
            valid = false;
        }

        long long signedValue = negative ? -parsed : parsed;

        if (valid && signedValue >= minimum && signedValue <= maximum)
        {
            return static_cast<int>(signedValue);
        }

        cout << "Invalid input. Enter a whole number from "
            << minimum << " to " << maximum << "." << endl;
    }
    while (!exitRequested);

    return minimum - 1;
}

string ConsoleApp::readRequiredText(const string& prompt)
{
    do
    {
        cout << prompt;
        string value;

        if (!getline(cin, value))
        {
            cout << "Input ended. Closing CampusConnect." << endl;
            exitRequested = true;
            sessionEnded = true;
            return "";
        }

        if (containsReservedCharacter(value))
        {
            cout << "Text cannot contain | or a line break." << endl;
        }
        else if (trimText(value).empty())
        {
            cout << "This value is required." << endl;
        }
        else
        {
            return value;
        }
    }
    while (!exitRequested);

    return "";
}

string ConsoleApp::readOptionalText(const string& prompt)
{
    do
    {
        cout << prompt;
        string value;

        if (!getline(cin, value))
        {
            cout << "Input ended. Closing CampusConnect." << endl;
            exitRequested = true;
            sessionEnded = true;
            return "";
        }

        if (!containsReservedCharacter(value))
        {
            return value;
        }

        cout << "Text cannot contain | or a line break." << endl;
    }
    while (!exitRequested);

    return "";
}

bool ConsoleApp::readYesNo(const string& prompt)
{
    do
    {
        string value = trimText(readOptionalText(prompt));

        for (int index = 0; index < static_cast<int>(value.length()); index++)
        {
            if (value.at(index) >= 'A' && value.at(index) <= 'Z')
            {
                value.at(index) = value.at(index) + ('a' - 'A');
            }
        }

        if (value == "y" || value == "yes")
        {
            return true;
        }

        if (value == "n" || value == "no")
        {
            return false;
        }

        if (!exitRequested)
        {
            cout << "Enter yes or no." << endl;
        }
    }
    while (!exitRequested);

    return false;
}

bool ConsoleApp::saveChanges()
{
    string operationMessage = system.getLastMessage();

    if (fileManager.saveAll(system))
    {
        cout << operationMessage << endl;
        cout << "Changes saved successfully." << endl;
        return true;
    }

    cout << "Save failed: " << fileManager.getLastError() << endl;
    session.clear();
    sessionEnded = true;

    if (fileManager.getSaveMayHaveChangedFiles())
    {
        cout << "Fatal save recovery failure: disk may contain a partial "
            << "snapshot and the targets and backups need inspection."
            << endl;
        cout << "CampusConnect must close without reloading or claiming "
            << "rollback." << endl;
        fatalError = true;
        exitRequested = true;
        return false;
    }

    if (!fileManager.loadAll(system))
    {
        cout << "Fatal recovery failure: " << fileManager.getLastError()
            << endl;
        cout << "CampusConnect must close to protect the data." << endl;
        fatalError = true;
        exitRequested = true;
        return false;
    }

    cout << "Unsaved changes were discarded. The last disk state was "
        << "reloaded; please log in again." << endl;
    return false;
}

void ConsoleApp::handleMutation(bool success)
{
    if (exitRequested)
    {
        return;
    }

    if (success)
    {
        saveChanges();
    }
    else
    {
        cout << system.getLastMessage() << endl;
    }
}

bool ConsoleApp::loginFlow()
{
    clearScreen();
    cout << "\nLogin" << endl;
    string username = readRequiredText("Username: ");
    string password = readOptionalText(
        "Password (visible, academic demo): ");

    if (exitRequested)
    {
        return false;
    }

    if (!system.login(username, password, session))
    {
        cout << system.getLastMessage() << endl;
        pauseScreen();
        return false;
    }

    sessionEnded = false;
    cout << system.getLastMessage() << " Welcome, "
        << session.getDisplayName() << "." << endl;
    pauseScreen();
    return true;
}

int ConsoleApp::run()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\n========================================" << endl;
        cout << "CampusConnect C++" << endl;
        cout << "Academic console demonstration" << endl;
        cout << "========================================" << endl;
        cout << "1. Login" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Select an option: ", 0, 1);

        switch (choice)
        {
        case 1:
            if (loginFlow())
            {
                if (session.getRole() == "Admin")
                {
                    adminMenu();
                }
                else if (session.getRole() == "Staff")
                {
                    staffMenu();
                }
                else if (session.getRole() == "Student")
                {
                    studentMenu();
                }
                else
                {
                    cout << "This account has an unsupported role." << endl;
                    session.clear();
                    sessionEnded = true;
                }
            }
            break;
        case 0:
            exitRequested = true;
            break;
        }
    }
    while (!exitRequested);

    cout << "CampusConnect closed." << endl;
    return fatalError ? 1 : 0;
}

void ConsoleApp::adminMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nAdmin Menu - " << session.getDisplayName() << endl;
        cout << "1. Summary report" << endl;
        cout << "2. Departments" << endl;
        cout << "3. Students" << endl;
        cout << "4. Staff" << endl;
        cout << "5. Facilities" << endl;
        cout << "6. Reservations" << endl;
        cout << "7. Complaints" << endl;
        cout << "8. Events" << endl;
        cout << "9. Requests" << endl;
        cout << "10. Navigation" << endl;
        cout << "11. DSA demonstration" << endl;
        cout << "12. Logout" << endl;
        cout << "13. Exit" << endl;
        choice = readInt("Select an option: ", 1, 13);
        clearScreen();

        switch (choice)
        {
        case 1:
            reportsMenu();
            break;
        case 2:
            departmentsMenu();
            break;
        case 3:
            studentsMenu();
            break;
        case 4:
            staffMembersMenu();
            break;
        case 5:
            facilitiesMenu();
            break;
        case 6:
            reservationsMenu();
            break;
        case 7:
            complaintsMenu();
            break;
        case 8:
            eventsMenu();
            break;
        case 9:
            requestsMenu();
            break;
        case 10:
            navigationMenu();
            break;
        case 11:
            dsaMenu();
            break;
        case 12:
            system.logout(session);
            cout << system.getLastMessage() << endl;
            sessionEnded = true;
            break;
        case 13:
            session.clear();
            sessionEnded = true;
            exitRequested = true;
            break;
        }
        if (choice >= 1 && choice <= 11)
        {
            pauseScreen();
        }
    }
    while (!sessionEnded && !exitRequested);
}

void ConsoleApp::staffMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nStaff Menu - " << session.getDisplayName() << endl;
        cout << "1. Own profile" << endl;
        cout << "2. Student directory" << endl;
        cout << "3. Departments" << endl;
        cout << "4. Facilities" << endl;
        cout << "5. Own reservations" << endl;
        cout << "6. Assigned complaints" << endl;
        cout << "7. Events" << endl;
        cout << "8. Requests" << endl;
        cout << "9. Navigation" << endl;
        cout << "10. DSA demonstration" << endl;
        cout << "11. Logout" << endl;
        cout << "12. Exit" << endl;
        choice = readInt("Select an option: ", 1, 12);
        clearScreen();

        switch (choice)
        {
        case 1:
            staffMembersMenu();
            break;
        case 2:
            studentsMenu();
            break;
        case 3:
            departmentsMenu();
            break;
        case 4:
            facilitiesMenu();
            break;
        case 5:
            reservationsMenu();
            break;
        case 6:
            complaintsMenu();
            break;
        case 7:
            eventsMenu();
            break;
        case 8:
            requestsMenu();
            break;
        case 9:
            navigationMenu();
            break;
        case 10:
            dsaMenu();
            break;
        case 11:
            system.logout(session);
            cout << system.getLastMessage() << endl;
            sessionEnded = true;
            break;
        case 12:
            session.clear();
            sessionEnded = true;
            exitRequested = true;
            break;
        }
        if (choice >= 1 && choice <= 10)
        {
            pauseScreen();
        }
    }
    while (!sessionEnded && !exitRequested);
}

void ConsoleApp::studentMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nStudent Menu - " << session.getDisplayName() << endl;
        cout << "1. Own profile" << endl;
        cout << "2. Departments" << endl;
        cout << "3. Facilities" << endl;
        cout << "4. Own reservations" << endl;
        cout << "5. Own complaints" << endl;
        cout << "6. Events and own registrations" << endl;
        cout << "7. Requests" << endl;
        cout << "8. Navigation" << endl;
        cout << "9. DSA demonstration" << endl;
        cout << "10. Logout" << endl;
        cout << "11. Exit" << endl;
        choice = readInt("Select an option: ", 1, 11);
        clearScreen();

        switch (choice)
        {
        case 1:
            studentsMenu();
            break;
        case 2:
            departmentsMenu();
            break;
        case 3:
            facilitiesMenu();
            break;
        case 4:
            reservationsMenu();
            break;
        case 5:
            complaintsMenu();
            break;
        case 6:
            eventsMenu();
            break;
        case 7:
            requestsMenu();
            break;
        case 8:
            navigationMenu();
            break;
        case 9:
            dsaMenu();
            break;
        case 10:
            system.logout(session);
            cout << system.getLastMessage() << endl;
            sessionEnded = true;
            break;
        case 11:
            session.clear();
            sessionEnded = true;
            exitRequested = true;
            break;
        }
        if (choice >= 1 && choice <= 9)
        {
            pauseScreen();
        }
    }
    while (!sessionEnded && !exitRequested);
}

void ConsoleApp::displayDetailStart(const string& title) const
{
    cout << '+' << setfill('-') << setw(75) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(75) << title << '|' << endl;
    cout << '+' << setfill('-') << setw(75) << "" << '+'
        << setfill(' ') << endl;
}

void ConsoleApp::displayDetailRow(const string& label,
    const string& value) const
{
    cout << left << '|' << setw(22) << label
        << '|' << setw(52) << value << '|' << endl;
}

void ConsoleApp::displayDetailEnd() const
{
    cout << '+' << setfill('-') << setw(75) << "" << '+'
        << setfill(' ') << endl;
}

void ConsoleApp::displayStudentRecord(const Student& student) const
{
    displayDetailStart("Student Record");
    displayDetailRow("Student ID", numberText(student.getStudentId()));
    displayDetailRow("Registration No", student.getRegistrationNo());
    displayDetailRow("Full Name", student.getFullName());
    displayDetailRow("Department ID",
        numberText(student.getDepartmentId()));
    displayDetailRow("Semester", numberText(student.getSemester()));
    displayDetailRow("Email", student.getEmail());
    displayDetailRow("Phone", student.getPhone());
    displayDetailRow("Active", student.getIsActive() ? "Yes" : "No");
    displayDetailEnd();
}

void ConsoleApp::displayStaffRecord(const Staff& staffMember) const
{
    displayDetailStart("Staff Record");
    displayDetailRow("Staff ID", numberText(staffMember.getStaffId()));
    displayDetailRow("Full Name", staffMember.getFullName());
    displayDetailRow("Department ID",
        numberText(staffMember.getDepartmentId()));
    displayDetailRow("Designation", staffMember.getDesignation());
    displayDetailRow("Email", staffMember.getEmail());
    displayDetailRow("Phone", staffMember.getPhone());
    displayDetailRow("Active",
        staffMember.getIsActive() ? "Yes" : "No");
    displayDetailEnd();
}

#include<iostream>
#include"../Modules/CampusSystem.h"
#include"../Classes/Student.h"
#include"../Classes/Staff.h"

using namespace std;

void ConsoleApp::departmentsMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";

    do
    {
        clearScreen();
        cout << "\nDepartments" << endl;
        cout << "1. List departments" << endl;

        if (isAdmin)
        {
            cout << "2. Create department" << endl;
            cout << "3. Update department" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, isAdmin ? 3 : 1);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayDepartments(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
            if (isAdmin)
            {
                int departmentId = readInt("Department ID: ", 1,
                    2147483647);
                string name = readRequiredText("Name: ");
                string description = readRequiredText("Description: ");
                handleMutation(system.createDepartment(session,
                    departmentId, name, description));
            }
            break;
        case 3:
            if (isAdmin)
            {
                int departmentId = readInt("Department ID to update: ",
                    1, 2147483647);
                string name = readRequiredText("New name: ");
                string description = readRequiredText(
                    "New description: ");
                handleMutation(system.updateDepartment(session,
                    departmentId, name, description));
            }
            break;
        }
        if (choice != 0)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::studentsMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";
    bool isStaff = session.getRole() == "Staff";
    int maximumChoice = isAdmin ? 6 : (isStaff ? 2 : 1);

    do
    {
        clearScreen();
        cout << "\nStudents" << endl;

        if (isAdmin || isStaff)
        {
            cout << "1. List student directory" << endl;
            cout << "2. Search student by ID" << endl;
        }
        else
        {
            cout << "1. Display own profile" << endl;
        }

        if (isAdmin)
        {
            cout << "3. Create student" << endl;
            cout << "4. Update student" << endl;
            cout << "5. Activate student" << endl;
            cout << "6. Deactivate student" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, maximumChoice);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (isAdmin || isStaff)
            {
                if (!system.displayStudentDirectory(session))
                {
                    cout << system.getLastMessage() << endl;
                }
            }
            else
            {
                Student* student = system.findStudentById(session,
                    session.getRelatedRecordId());

                if (student == nullptr)
                {
                    cout << system.getLastMessage() << endl;
                }
                else
                {
                    displayStudentRecord(*student);
                    student = nullptr;
                }
            }
            break;
        case 2:
            if (isAdmin || isStaff)
            {
                int studentId = readInt("Student ID: ", 1, 2147483647);
                Student* student = system.findStudentById(session,
                    studentId);

                if (student == nullptr)
                {
                    cout << system.getLastMessage() << endl;
                }
                else
                {
                    displayStudentRecord(*student);
                    student = nullptr;
                }
            }
            break;
        case 3:
            if (isAdmin)
            {
                int studentId = readInt("Student ID: ", 1, 2147483647);
                string registrationNo = readRequiredText(
                    "Registration number: ");
                string fullName = readRequiredText("Full name: ");
                int departmentId = readInt("Department ID: ", 1,
                    2147483647);
                int semester = readInt("Semester: ", 1, 12);
                string email = readRequiredText("Email: ");
                string phone = readRequiredText("Phone: ");
                string username = readRequiredText("Username: ");
                string password = readRequiredText(
                    "Password (visible, academic demo): ");
                handleMutation(system.createStudent(session, studentId,
                    registrationNo, fullName, departmentId, semester,
                    email, phone, username, password));
            }
            break;
        case 4:
            if (isAdmin)
            {
                int studentId = readInt("Student ID to update: ", 1,
                    2147483647);
                string registrationNo = readRequiredText(
                    "Registration number: ");
                string fullName = readRequiredText("Full name: ");
                int departmentId = readInt("Department ID: ", 1,
                    2147483647);
                int semester = readInt("Semester: ", 1, 12);
                string email = readRequiredText("Email: ");
                string phone = readRequiredText("Phone: ");
                string username = readRequiredText("Username: ");
                string password = readRequiredText(
                    "Password (visible, academic demo): ");
                handleMutation(system.updateStudent(session, studentId,
                    registrationNo, fullName, departmentId, semester,
                    email, phone, username, password));
            }
            break;
        case 5:
            if (isAdmin)
            {
                int studentId = readInt("Student ID to activate: ", 1,
                    2147483647);
                handleMutation(system.activateStudent(session, studentId));
            }
            break;
        case 6:
            if (isAdmin)
            {
                int studentId = readInt("Student ID to deactivate: ", 1,
                    2147483647);
                handleMutation(system.deactivateStudent(session,
                    studentId));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::staffMembersMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";
    int maximumChoice = isAdmin ? 6 : 1;

    do
    {
        clearScreen();
        cout << "\nStaff" << endl;

        if (isAdmin)
        {
            cout << "1. List staff directory" << endl;
            cout << "2. Search staff by ID" << endl;
            cout << "3. Create staff member" << endl;
            cout << "4. Update staff member" << endl;
            cout << "5. Activate staff member" << endl;
            cout << "6. Deactivate staff member" << endl;
        }
        else
        {
            cout << "1. Display own profile" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, maximumChoice);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (isAdmin)
            {
                if (!system.displayStaffDirectory(session))
                {
                    cout << system.getLastMessage() << endl;
                }
            }
            else
            {
                Staff* staffMember = system.findStaffById(session,
                    session.getRelatedRecordId());

                if (staffMember == nullptr)
                {
                    cout << system.getLastMessage() << endl;
                }
                else
                {
                    displayStaffRecord(*staffMember);
                    staffMember = nullptr;
                }
            }
            break;
        case 2:
            if (isAdmin)
            {
                int staffId = readInt("Staff ID: ", 1, 2147483647);
                Staff* staffMember = system.findStaffById(session, staffId);

                if (staffMember == nullptr)
                {
                    cout << system.getLastMessage() << endl;
                }
                else
                {
                    displayStaffRecord(*staffMember);
                    staffMember = nullptr;
                }
            }
            break;
        case 3:
            if (isAdmin)
            {
                int staffId = readInt("Staff ID: ", 1, 2147483647);
                string fullName = readRequiredText("Full name: ");
                int departmentId = readInt("Department ID: ", 1,
                    2147483647);
                string designation = readRequiredText("Designation: ");
                string email = readRequiredText("Email: ");
                string phone = readRequiredText("Phone: ");
                string username = readRequiredText("Username: ");
                string password = readRequiredText(
                    "Password (visible, academic demo): ");
                handleMutation(system.createStaff(session, staffId,
                    fullName, departmentId, designation, email, phone,
                    username, password));
            }
            break;
        case 4:
            if (isAdmin)
            {
                int staffId = readInt("Staff ID to update: ", 1,
                    2147483647);
                string fullName = readRequiredText("Full name: ");
                int departmentId = readInt("Department ID: ", 1,
                    2147483647);
                string designation = readRequiredText("Designation: ");
                string email = readRequiredText("Email: ");
                string phone = readRequiredText("Phone: ");
                string username = readRequiredText("Username: ");
                string password = readRequiredText(
                    "Password (visible, academic demo): ");
                handleMutation(system.updateStaff(session, staffId,
                    fullName, departmentId, designation, email, phone,
                    username, password));
            }
            break;
        case 5:
            if (isAdmin)
            {
                int staffId = readInt("Staff ID to activate: ", 1,
                    2147483647);
                handleMutation(system.activateStaff(session, staffId));
            }
            break;
        case 6:
            if (isAdmin)
            {
                int staffId = readInt("Staff ID to deactivate: ", 1,
                    2147483647);
                handleMutation(system.deactivateStaff(session, staffId));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::facilitiesMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";

    do
    {
        clearScreen();
        cout << "\nFacilities" << endl;
        cout << "1. List facilities" << endl;

        if (isAdmin)
        {
            cout << "2. Create facility" << endl;
            cout << "3. Update facility" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, isAdmin ? 3 : 1);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayFacilities(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
            if (isAdmin)
            {
                int facilityId = readInt("Facility ID: ", 1, 2147483647);
                string name = readRequiredText("Name: ");
                string type = readRequiredText("Type: ");
                string location = readRequiredText("Location: ");
                int capacity = readInt("Capacity: ", 1, 2147483647);
                bool isActive = readYesNo("Active? (yes/no): ");

                if (exitRequested)
                {
                    break;
                }

                handleMutation(system.createFacility(session, facilityId,
                    name, type, location, capacity, isActive));
            }
            break;
        case 3:
            if (isAdmin)
            {
                int facilityId = readInt("Facility ID to update: ", 1,
                    2147483647);
                string name = readRequiredText("Name: ");
                string type = readRequiredText("Type: ");
                string location = readRequiredText("Location: ");
                int capacity = readInt("Capacity: ", 1, 2147483647);
                bool isActive = readYesNo("Active? (yes/no): ");

                if (exitRequested)
                {
                    break;
                }

                handleMutation(system.updateFacility(session, facilityId,
                    name, type, location, capacity, isActive));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

#include<iostream>
#include<iomanip>
#include"../Modules/CampusSystem.h"
#include"../Classes/Student.h"
#include"../Classes/Complaint.h"
#include"../Classes/Request.h"
#include"../Classes/UndoAction.h"
#include"../DataStructures/StudentList.h"
#include"../DataStructures/StudentBST.h"
#include"../DataStructures/ComplaintList.h"
#include"../DataStructures/ComplaintPriorityQueue.h"
#include"../DataStructures/RequestQueue.h"
#include"../DataStructures/UndoStack.h"
#include"../DataStructures/CampusGraph.h"

using namespace std;

void ConsoleApp::reservationsMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nReservations" << endl;
        cout << "1. List visible reservations" << endl;
        cout << "2. Request reservation" << endl;
        cout << "3. Cancel reservation" << endl;
        cout << "4. Undo latest reservation cancellation" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, 4);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayReservations(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
        {
            int facilityId = readInt("Facility ID: ", 1, 2147483647);
            string bookingDate = readRequiredText(
                "Booking date (YYYY-MM-DD): ");
            int startHour = readInt("Start hour (0-23): ", 0, 23);
            int endHour = readInt("End hour (1-24): ", 1, 24);
            bool joinWaitlist = readYesNo(
                "Join the waitlist if this time conflicts? (yes/no): ");

            if (exitRequested)
            {
                break;
            }

            bool success = system.requestReservation(session, facilityId,
                bookingDate, startHour, endHour, joinWaitlist) != nullptr;
            handleMutation(success);
            break;
        }
        case 3:
        {
            int reservationId = readInt("Reservation ID to cancel: ", 1,
                2147483647);
            handleMutation(system.cancelReservation(session,
                reservationId));
            break;
        }
        case 4:
            handleMutation(system.undoLastReservationAction(session));
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::complaintsMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";
    bool isStaff = session.getRole() == "Staff";
    int maximumChoice = isAdmin ? 7 : (isStaff ? 3 : 2);

    do
    {
        clearScreen();
        cout << "\nComplaints" << endl;
        cout << "1. List visible complaints" << endl;

        if (isAdmin)
        {
            cout << "2. Show complaint priority queue" << endl;
            cout << "3. Change complaint priority" << endl;
            cout << "4. Assign complaint" << endl;
            cout << "5. Start complaint" << endl;
            cout << "6. Resolve complaint" << endl;
            cout << "7. Close complaint" << endl;
        }
        else if (isStaff)
        {
            cout << "2. Start assigned complaint" << endl;
            cout << "3. Resolve assigned complaint" << endl;
        }
        else
        {
            cout << "2. Submit complaint" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, maximumChoice);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayComplaints(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
            if (isAdmin)
            {
                system.getComplaintPriorityQueue().display();
            }
            else if (isStaff)
            {
                int complaintId = readInt("Complaint ID to start: ", 1,
                    2147483647);
                handleMutation(system.startComplaint(session, complaintId));
            }
            else
            {
                string category = readRequiredText("Category: ");
                string description = readRequiredText("Description: ");
                bool success = system.submitComplaint(session, category,
                    description) != nullptr;
                handleMutation(success);
            }
            break;
        case 3:
            if (isAdmin)
            {
                int complaintId = readInt("Complaint ID: ", 1,
                    2147483647);
                int priority = readInt("Priority (1-4): ", 1, 4);
                handleMutation(system.changeComplaintPriority(session,
                    complaintId, priority));
            }
            else if (isStaff)
            {
                int complaintId = readInt("Complaint ID to resolve: ", 1,
                    2147483647);
                string note = readRequiredText("Resolution note: ");
                handleMutation(system.resolveComplaint(session,
                    complaintId, note));
            }
            break;
        case 4:
            if (isAdmin)
            {
                int complaintId = readInt("Complaint ID: ", 1,
                    2147483647);
                int staffId = readInt("Staff ID: ", 1, 2147483647);
                handleMutation(system.assignComplaint(session, complaintId,
                    staffId));
            }
            break;
        case 5:
            if (isAdmin)
            {
                int complaintId = readInt("Complaint ID to start: ", 1,
                    2147483647);
                handleMutation(system.startComplaint(session, complaintId));
            }
            break;
        case 6:
            if (isAdmin)
            {
                int complaintId = readInt("Complaint ID to resolve: ", 1,
                    2147483647);
                string note = readRequiredText("Resolution note: ");
                handleMutation(system.resolveComplaint(session,
                    complaintId, note));
            }
            break;
        case 7:
            if (isAdmin)
            {
                int complaintId = readInt("Complaint ID to close: ", 1,
                    2147483647);
                handleMutation(system.closeComplaint(session, complaintId));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::requestsMenu()
{
    int choice = -1;
    bool canProcess = session.getRole() == "Admin" ||
        session.getRole() == "Staff";

    do
    {
        clearScreen();
        cout << "\nRequests" << endl;
        cout << "1. List visible requests" << endl;
        cout << "2. Submit request" << endl;

        if (canProcess)
        {
            cout << "3. Process next pending request" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, canProcess ? 3 : 2);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayRequests(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
        {
            string requestType = readRequiredText("Request type: ");
            string description = readRequiredText("Description: ");
            bool success = system.submitRequest(session, requestType,
                description) != nullptr;
            handleMutation(success);
            break;
        }
        case 3:
            if (canProcess)
            {
                int decisionChoice = readInt(
                    "Decision (1 Approved, 2 Rejected): ", 1, 2);

                if (exitRequested)
                {
                    break;
                }

                string decision = decisionChoice == 1 ?
                    "Approved" : "Rejected";
                handleMutation(system.processNextRequest(session,
                    decision));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::displayCampusGraph() const
{
    const CampusGraph& graph = system.getCampusGraph();

    if (graph.isEmpty())
    {
        cout << "Campus graph is empty." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(16) << " Location ID"
        << '|' << setw(30) << " Location Name"
        << '|' << setw(52) << " Connections" << '|' << endl;
    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;

    GraphVertex* current = graph.getFirst();

    while (current != nullptr)
    {
        string connections = "";
        GraphEdge* edge = current->getFirstEdge();

        while (edge != nullptr)
        {
            if (!connections.empty())
            {
                connections += ", ";
            }

            connections += edge->getDestination()->getLocationId();
            edge = edge->getNext();
        }

        if (connections.empty())
        {
            connections = "None";
        }

        cout << left << '|' << setw(16) << current->getLocationId()
            << '|' << setw(30) << current->getLocationName()
            << '|' << setw(52) << connections << '|' << endl;
        current = current->getNext();
    }

    cout << '+' << setfill('-') << setw(100) << "" << '+'
        << setfill(' ') << endl;
}

void ConsoleApp::navigationMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";

    do
    {
        clearScreen();
        cout << "\nCampus Navigation" << endl;
        cout << "1. Display campus graph" << endl;
        cout << "2. Find route" << endl;

        if (isAdmin)
        {
            cout << "3. Add location" << endl;
            cout << "4. Add connection" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, isAdmin ? 4 : 2);
        clearScreen();

        switch (choice)
        {
        case 1:
            displayCampusGraph();
            break;
        case 2:
        {
            string start = readRequiredText("Start location ID: ");
            string destination = readRequiredText(
                "Destination location ID: ");
            string route = system.findCampusRoute(session, start,
                destination);

            if (route.empty())
            {
                cout << system.getLastMessage() << endl;
            }
            else
            {
                displayDetailStart("Campus Route");
                displayDetailRow("Route", route);
                displayDetailEnd();
            }
            break;
        }
        case 3:
            if (isAdmin)
            {
                string locationId = readRequiredText("Location ID: ");
                string locationName = readRequiredText("Location name: ");
                handleMutation(system.addCampusLocation(session,
                    locationId, locationName));
            }
            break;
        case 4:
            if (isAdmin)
            {
                string firstId = readRequiredText("First location ID: ");
                string secondId = readRequiredText("Second location ID: ");
                handleMutation(system.addCampusConnection(session, firstId,
                    secondId));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::reportsMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nReports" << endl;
        cout << "1. Display summary report" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, 1);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displaySummaryReport(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

void ConsoleApp::displaySampleDsaStructures(int choice) const
{
    // Owning lists are declared before their non-owning indexes.
    StudentList sampleStudents;
    StudentBST sampleStudentIndex;
    ComplaintList sampleComplaints;
    ComplaintPriorityQueue sampleComplaintQueue;
    RequestQueue sampleRequests;
    UndoStack sampleUndoActions;
    CampusGraph sampleGraph;

    sampleStudents.insert(Student(30, "SAMPLE-030", "Sample Student C", 1,
        3, "sample.c@campus.edu", "030", true));
    sampleStudents.insert(Student(10, "SAMPLE-010", "Sample Student A", 1,
        1, "sample.a@campus.edu", "010", true));
    sampleStudents.insert(Student(20, "SAMPLE-020", "Sample Student B", 1,
        2, "sample.b@campus.edu", "020", true));
    sampleStudentIndex.insert(sampleStudents.searchById(30));
    sampleStudentIndex.insert(sampleStudents.searchById(10));
    sampleStudentIndex.insert(sampleStudents.searchById(20));

    Complaint* networkComplaint = sampleComplaints.insert(Complaint(2, 10,
        "Network", "Sample wireless issue", 2, "Open", 0, ""));
    Complaint* facilityComplaint = sampleComplaints.insert(Complaint(1, 20,
        "Facility", "Sample projector issue", 4, "Open", 0, ""));
    sampleComplaintQueue.insert(networkComplaint);
    sampleComplaintQueue.insert(facilityComplaint);

    sampleRequests.enqueue(Request(1, 10, "Document",
        "Sample transcript request", "Pending"));
    sampleRequests.enqueue(Request(2, 20, "Access",
        "Sample laboratory request", "Pending"));

    sampleUndoActions.push(UndoAction("CancelReservation", 1,
        "Confirmed"));
    sampleUndoActions.push(UndoAction("CancelReservation", 2,
        "Waitlisted"));

    sampleGraph.addLocation("SAMPLE-GATE", "Sample Main Gate");
    sampleGraph.addLocation("SAMPLE-LIB", "Sample Library");
    sampleGraph.addLocation("SAMPLE-LAB", "Sample Laboratory");
    sampleGraph.addConnection("SAMPLE-GATE", "SAMPLE-LIB");
    sampleGraph.addConnection("SAMPLE-LIB", "SAMPLE-LAB");

    if (choice == 1 || choice == 7)
    {
        cout << "\nStudent linked list (sample insertion order)" << endl;
        sampleStudents.display();
    }

    if (choice == 2 || choice == 7)
    {
        cout << "\nStudentBST (sample ascending Student ID)" << endl;
        sampleStudentIndex.displayInOrder();
    }

    if (choice == 3 || choice == 7)
    {
        cout << "\nComplaint priority queue (sample highest first)" << endl;
        sampleComplaintQueue.display();
    }

    if (choice == 4 || choice == 7)
    {
        cout << "\nPending request queue (sample FIFO)" << endl;
        sampleRequests.display();
    }

    if (choice == 5 || choice == 7)
    {
        cout << "\nReservation undo stack (sample latest first)" << endl;
        sampleUndoActions.display();
    }

    if (choice == 6 || choice == 7)
    {
        cout << "\nCampus graph adjacency (sample data)" << endl;
        sampleGraph.display();
    }
}

void ConsoleApp::dsaMenu()
{
    int choice = -1;

    do
    {
        clearScreen();
        cout << "\nDSA Demonstration" << endl;
        cout << "1. Student linked list" << endl;
        cout << "2. StudentBST in-order" << endl;
        cout << "3. Complaint priority queue" << endl;
        cout << "4. Pending request queue" << endl;
        cout << "5. Reservation undo stack" << endl;
        cout << "6. Campus graph" << endl;
        cout << "7. Display all structures" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, 7);
        clearScreen();

        switch (choice)
        {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            displaySampleDsaStructures(choice);
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

#include<iostream>
#include"../Modules/CampusSystem.h"

using namespace std;

void ConsoleApp::eventsMenu()
{
    int choice = -1;
    bool isAdmin = session.getRole() == "Admin";
    bool canManage = isAdmin || session.getRole() == "Staff";
    int maximumChoice = canManage ? (isAdmin ? 8 : 7) : 4;

    do
    {
        clearScreen();
        cout << "\nEvents" << endl;
        cout << "1. List events" << endl;
        cout << "2. List visible event registrations" << endl;

        if (canManage)
        {
            cout << "3. Create event" << endl;
            cout << "4. Update event" << endl;
            cout << "5. Publish event" << endl;
            cout << "6. Complete event" << endl;
            cout << "7. Cancel event" << endl;

            if (isAdmin)
            {
                cout << "8. Cancel event registration" << endl;
            }
        }
        else
        {
            cout << "3. Register for event" << endl;
            cout << "4. Cancel own event registration" << endl;
        }

        cout << "0. Back" << endl;
        choice = readInt("Select an option: ", 0, maximumChoice);
        clearScreen();

        switch (choice)
        {
        case 1:
            if (!system.displayEvents(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 2:
            if (!system.displayEventRegistrations(session))
            {
                cout << system.getLastMessage() << endl;
            }
            break;
        case 3:
            if (canManage)
            {
                string name = readRequiredText("Event name: ");
                string date = readRequiredText(
                    "Event date (YYYY-MM-DD): ");
                int capacity = readInt("Capacity: ", 1, 2147483647);
                bool success = system.createEvent(session, name, date,
                    capacity) != nullptr;
                handleMutation(success);
            }
            else
            {
                int eventId = readInt("Event ID: ", 1, 2147483647);
                bool success = system.registerForEvent(session, eventId) !=
                    nullptr;
                handleMutation(success);
            }
            break;
        case 4:
            if (canManage)
            {
                int eventId = readInt("Event ID to update: ", 1,
                    2147483647);
                string name = readRequiredText("Event name: ");
                string date = readRequiredText(
                    "Event date (YYYY-MM-DD): ");
                int capacity = readInt("Capacity: ", 1, 2147483647);
                handleMutation(system.updateEvent(session, eventId, name,
                    date, capacity));
            }
            else
            {
                int registrationId = readInt(
                    "Registration ID to cancel: ", 1, 2147483647);
                handleMutation(system.cancelEventRegistration(session,
                    registrationId));
            }
            break;
        case 5:
            if (canManage)
            {
                int eventId = readInt("Event ID to publish: ", 1,
                    2147483647);
                handleMutation(system.publishEvent(session, eventId));
            }
            break;
        case 6:
            if (canManage)
            {
                int eventId = readInt("Event ID to complete: ", 1,
                    2147483647);
                handleMutation(system.completeEvent(session, eventId));
            }
            break;
        case 7:
            if (canManage)
            {
                int eventId = readInt("Event ID to cancel: ", 1,
                    2147483647);
                handleMutation(system.cancelEvent(session, eventId));
            }
            break;
        case 8:
            if (isAdmin)
            {
                int registrationId = readInt(
                    "Registration ID to cancel: ", 1, 2147483647);
                handleMutation(system.cancelEventRegistration(session,
                    registrationId));
            }
            break;
        }
        if (choice != 0 && !exitRequested)
        {
            pauseScreen();
        }
    }
    while (choice != 0 && !sessionEnded && !exitRequested);
}

#endif
