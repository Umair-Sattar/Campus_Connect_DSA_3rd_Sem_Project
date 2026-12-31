#include<iostream>
#include<iomanip>
#include"Modules/CampusSystem.h"
#include"FileHandling/FileManager.h"
#include"UI/ConsoleApp.h"

using namespace std;

bool isAuthoritativeDataEmpty(const CampusSystem& system)
{
    return system.getUsers().isEmpty() &&
        system.getDepartments().isEmpty() &&
        system.getStudents().isEmpty() &&
        system.getStaffMembers().isEmpty() &&
        system.getFacilities().isEmpty() &&
        system.getReservations().isEmpty() &&
        system.getComplaints().isEmpty() &&
        system.getEvents().isEmpty() &&
        system.getEventRegistrations().isEmpty() &&
        system.getRequests().isEmpty() &&
        system.getCampusGraph().isEmpty();
}

void displayCounts(const CampusSystem& system)
{
    cout << "Counts - Users: " << system.getUsers().getSize()
        << ", Departments: " << system.getDepartments().getSize()
        << ", Students: " << system.getStudents().getSize()
        << ", Staff: " << system.getStaffMembers().getSize() << endl;
    cout << "Counts - Facilities: " << system.getFacilities().getSize()
        << ", Reservations: " << system.getReservations().getSize()
        << ", Complaints: " << system.getComplaints().getSize()
        << ", Events: " << system.getEvents().getSize() << endl;
    cout << "Counts - Event registrations: "
        << system.getEventRegistrations().getSize()
        << ", Requests: " << system.getRequests().getSize()
        << ", Campus locations: " << system.getCampusGraph().getSize()
        << endl;
}

int main()
{
    CampusSystem system;
    FileManager fileManager("Data");

    if (!fileManager.ensureFiles())
    {
        cout << "CampusConnect C++ setup failed: "
            << fileManager.getLastError() << endl;
        return 1;
    }

    if (!fileManager.loadAll(system))
    {
        cout << "CampusConnect C++ load failed: "
            << fileManager.getLastError() << endl;
        return 1;
    }

    bool seeded = false;

    if (isAuthoritativeDataEmpty(system))
    {
        if (!system.seedDemoData())
        {
            cout << "CampusConnect C++ seed failed: "
                << system.getLastMessage() << endl;
            return 1;
        }

        if (!fileManager.saveAll(system))
        {
            cout << "CampusConnect C++ save failed: "
                << fileManager.getLastError() << endl;
            return 1;
        }

        seeded = true;
    }

    if (seeded)
    {
        cout << "CampusConnect C++ is ready. Demo data was seeded "
            << "and saved to Data." << endl;
    }
    else
    {
        cout << "CampusConnect C++ is ready. Data was loaded from "
            << "Data." << endl;
    }

    displayCounts(system);

    ConsoleApp app(system, fileManager);
    return app.run();
}
