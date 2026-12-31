#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include<string>
#include<fstream>
#include<iomanip>
#include<vector>

using namespace std;

class CampusSystem;

class FileManager
{
private:
    string dataFolder;
    string lastError;
    bool saveMayHaveChangedFiles;

    string makePath(const string& fileName) const;
    string numberText(int value) const;
    string lineError(const string& fileName, int lineNumber,
        const string& message) const;
    bool fileExists(const string& path) const;
    bool hasRecoveryArtifact(const string& fileName) const;
    bool hasUnfinishedArtifact(const string& fileName) const;
    bool ensureFile(const string& fileName, const string& marker,
        const string& header);

    bool beginLoad(const string& fileName, const string& marker,
        const string& header, ifstream& input);
    vector<string> splitHeaderFields(const string& line) const;
    bool finishLoad(const string& fileName, int lineNumber,
        ifstream& input);
    bool readField(const string& line, int& position, string& value,
        bool finalField) const;
    bool parseInt(const string& value, int& result) const;
    bool parseBool(const string& value, bool& result) const;
    bool importError(const string& fileName, int lineNumber,
        const CampusSystem& system);

    bool loadDepartments(CampusSystem& system);
    bool loadStudents(CampusSystem& system);
    bool loadStaff(CampusSystem& system);
    bool loadUsers(CampusSystem& system);
    bool loadFacilities(CampusSystem& system);
    bool loadReservations(CampusSystem& system);
    bool loadComplaints(CampusSystem& system);
    bool loadEvents(CampusSystem& system);
    bool loadEventRegistrations(CampusSystem& system);
    bool loadRequests(CampusSystem& system);
    bool loadLocations(CampusSystem& system);
    bool loadConnections(CampusSystem& system);

    bool validateText(const string& fileName, int lineNumber,
        const string& fieldName, const string& value, bool allowEmpty);
    bool validateAll(const CampusSystem& system);
    bool beginSave(const string& fileName, const string& marker,
        ofstream& output);
    void writeAlignedTable(ofstream& output, const string& header,
        const vector<vector<string>>& records) const;
    bool finishSave(const string& fileName, ofstream& output);
    bool commitFile(const string& fileName);

    bool saveDepartments(const CampusSystem& system);
    bool saveStudents(const CampusSystem& system);
    bool saveStaff(const CampusSystem& system);
    bool saveUsers(const CampusSystem& system);
    bool saveFacilities(const CampusSystem& system);
    bool saveReservations(const CampusSystem& system);
    bool saveComplaints(const CampusSystem& system);
    bool saveEvents(const CampusSystem& system);
    bool saveEventRegistrations(const CampusSystem& system);
    bool saveRequests(const CampusSystem& system);
    bool saveLocations(const CampusSystem& system);
    bool saveConnections(const CampusSystem& system);

public:
    FileManager(const string& dataFolder);

    bool ensureFiles();
    bool loadAll(CampusSystem& system);
    bool saveAll(const CampusSystem& system);
    string getLastError() const;
    bool getSaveMayHaveChangedFiles() const;
};

// Function definitions
#include<fstream>
#include<cstdio>
#include"../Modules/CampusSystem.h"

using namespace std;

FileManager::FileManager(const string& dataFolder)
{
    this->dataFolder = dataFolder;
    lastError = "";
    saveMayHaveChangedFiles = false;
}

string FileManager::makePath(const string& fileName) const
{
    if (dataFolder == "")
    {
        return fileName;
    }

    char finalCharacter = dataFolder.at(dataFolder.length() - 1);

    if (finalCharacter == '\\' || finalCharacter == '/')
    {
        return dataFolder + fileName;
    }

    return dataFolder + "\\" + fileName;
}

string FileManager::numberText(int value) const
{
    if (value == 0)
    {
        return "0";
    }

    bool negative = value < 0;
    int remaining = value;
    string result = "";

    while (remaining != 0)
    {
        int digit = remaining % 10;

        if (digit < 0)
        {
            digit = -digit;
        }

        result.insert(result.begin(), static_cast<char>('0' + digit));
        remaining = remaining / 10;
    }

    if (negative)
    {
        result.insert(result.begin(), '-');
    }

    return result;
}

string FileManager::lineError(const string& fileName, int lineNumber,
    const string& message) const
{
    return fileName + " line " + numberText(lineNumber) + ": " + message;
}

bool FileManager::fileExists(const string& path) const
{
    ifstream input(path.c_str());
    bool exists = input.is_open();
    input.close();
    return exists;
}

bool FileManager::hasRecoveryArtifact(const string& fileName) const
{
    string path = makePath(fileName);
    return fileExists(path + ".bak") || fileExists(path + ".tmp") ||
        fileExists(path + ".bak.old");
}

bool FileManager::hasUnfinishedArtifact(const string& fileName) const
{
    string path = makePath(fileName);
    return fileExists(path + ".tmp") || fileExists(path + ".bak.old");
}

bool FileManager::ensureFile(const string& fileName, const string& marker,
    const string& header)
{
    string path = makePath(fileName);

    if (fileExists(path))
    {
        return true;
    }

    ofstream output(path.c_str(), ios::out);

    if (!output.is_open())
    {
        lastError = fileName +
            ": data folder is missing or the file cannot be created.";
        return false;
    }

    output << marker << '\n' << header << '\n';
    output.flush();

    if (!output.good())
    {
        output.close();
        lastError = fileName + ": marker and header could not be written.";
        return false;
    }

    output.close();

    if (output.fail())
    {
        lastError = fileName + ": file could not be closed safely.";
        return false;
    }

    return true;
}

bool FileManager::ensureFiles()
{
    lastError = "";

    bool usersExists = fileExists(makePath("Users.txt"));
    bool departmentsExists = fileExists(makePath("Departments.txt"));
    bool studentsExists = fileExists(makePath("Students.txt"));
    bool staffExists = fileExists(makePath("Staff.txt"));
    bool facilitiesExists = fileExists(makePath("Facilities.txt"));
    bool reservationsExists = fileExists(makePath("Reservations.txt"));
    bool complaintsExists = fileExists(makePath("Complaints.txt"));
    bool eventsExists = fileExists(makePath("Events.txt"));
    bool registrationsExists = fileExists(
        makePath("EventRegistrations.txt"));
    bool requestsExists = fileExists(makePath("Requests.txt"));
    bool locationsExists = fileExists(makePath("Locations.txt"));
    bool connectionsExists = fileExists(makePath("Connections.txt"));

    bool usersRecovery = hasRecoveryArtifact("Users.txt");
    bool departmentsRecovery = hasRecoveryArtifact("Departments.txt");
    bool studentsRecovery = hasRecoveryArtifact("Students.txt");
    bool staffRecovery = hasRecoveryArtifact("Staff.txt");
    bool facilitiesRecovery = hasRecoveryArtifact("Facilities.txt");
    bool reservationsRecovery = hasRecoveryArtifact("Reservations.txt");
    bool complaintsRecovery = hasRecoveryArtifact("Complaints.txt");
    bool eventsRecovery = hasRecoveryArtifact("Events.txt");
    bool registrationsRecovery = hasRecoveryArtifact(
        "EventRegistrations.txt");
    bool requestsRecovery = hasRecoveryArtifact("Requests.txt");
    bool locationsRecovery = hasRecoveryArtifact("Locations.txt");
    bool connectionsRecovery = hasRecoveryArtifact("Connections.txt");

    bool usersUnfinished = hasUnfinishedArtifact("Users.txt");
    bool departmentsUnfinished = hasUnfinishedArtifact("Departments.txt");
    bool studentsUnfinished = hasUnfinishedArtifact("Students.txt");
    bool staffUnfinished = hasUnfinishedArtifact("Staff.txt");
    bool facilitiesUnfinished = hasUnfinishedArtifact("Facilities.txt");
    bool reservationsUnfinished = hasUnfinishedArtifact("Reservations.txt");
    bool complaintsUnfinished = hasUnfinishedArtifact("Complaints.txt");
    bool eventsUnfinished = hasUnfinishedArtifact("Events.txt");
    bool registrationsUnfinished = hasUnfinishedArtifact(
        "EventRegistrations.txt");
    bool requestsUnfinished = hasUnfinishedArtifact("Requests.txt");
    bool locationsUnfinished = hasUnfinishedArtifact("Locations.txt");
    bool connectionsUnfinished = hasUnfinishedArtifact("Connections.txt");

    bool allTargetsExist = usersExists && departmentsExists &&
        studentsExists && staffExists && facilitiesExists &&
        reservationsExists && complaintsExists && eventsExists &&
        registrationsExists && requestsExists && locationsExists &&
        connectionsExists;
    bool anyTargetExists = usersExists || departmentsExists ||
        studentsExists || staffExists || facilitiesExists ||
        reservationsExists || complaintsExists || eventsExists ||
        registrationsExists || requestsExists || locationsExists ||
        connectionsExists;
    bool anyRecoveryExists = usersRecovery || departmentsRecovery ||
        studentsRecovery || staffRecovery || facilitiesRecovery ||
        reservationsRecovery || complaintsRecovery || eventsRecovery ||
        registrationsRecovery || requestsRecovery || locationsRecovery ||
        connectionsRecovery;

    if (allTargetsExist)
    {
        string unfinishedFile = "";

        if (usersUnfinished)
        {
            unfinishedFile = "Users.txt";
        }
        else if (departmentsUnfinished)
        {
            unfinishedFile = "Departments.txt";
        }
        else if (studentsUnfinished)
        {
            unfinishedFile = "Students.txt";
        }
        else if (staffUnfinished)
        {
            unfinishedFile = "Staff.txt";
        }
        else if (facilitiesUnfinished)
        {
            unfinishedFile = "Facilities.txt";
        }
        else if (reservationsUnfinished)
        {
            unfinishedFile = "Reservations.txt";
        }
        else if (complaintsUnfinished)
        {
            unfinishedFile = "Complaints.txt";
        }
        else if (eventsUnfinished)
        {
            unfinishedFile = "Events.txt";
        }
        else if (registrationsUnfinished)
        {
            unfinishedFile = "EventRegistrations.txt";
        }
        else if (requestsUnfinished)
        {
            unfinishedFile = "Requests.txt";
        }
        else if (locationsUnfinished)
        {
            unfinishedFile = "Locations.txt";
        }
        else if (connectionsUnfinished)
        {
            unfinishedFile = "Connections.txt";
        }

        if (unfinishedFile != "")
        {
            lastError = unfinishedFile +
                ": recovery required. A .tmp or .bak.old artifact must "
                "be inspected and restored or removed manually.";
            return false;
        }

        return true;
    }

    string firstMissing = "";

    if (!usersExists)
    {
        firstMissing = "Users.txt";
    }
    else if (!departmentsExists)
    {
        firstMissing = "Departments.txt";
    }
    else if (!studentsExists)
    {
        firstMissing = "Students.txt";
    }
    else if (!staffExists)
    {
        firstMissing = "Staff.txt";
    }
    else if (!facilitiesExists)
    {
        firstMissing = "Facilities.txt";
    }
    else if (!reservationsExists)
    {
        firstMissing = "Reservations.txt";
    }
    else if (!complaintsExists)
    {
        firstMissing = "Complaints.txt";
    }
    else if (!eventsExists)
    {
        firstMissing = "Events.txt";
    }
    else if (!registrationsExists)
    {
        firstMissing = "EventRegistrations.txt";
    }
    else if (!requestsExists)
    {
        firstMissing = "Requests.txt";
    }
    else if (!locationsExists)
    {
        firstMissing = "Locations.txt";
    }
    else if (!connectionsExists)
    {
        firstMissing = "Connections.txt";
    }

    if (anyRecoveryExists)
    {
        lastError = firstMissing +
            ": recovery required. A target is missing while a .bak, .tmp, "
            "or .bak.old artifact exists. Inspect and restore the dataset "
            "manually; no files were created.";
        return false;
    }

    if (anyTargetExists)
    {
        lastError = firstMissing +
            ": target is missing from a partial dataset; no files were "
            "created.";
        return false;
    }

    if (!ensureFile("Users.txt", "CC_USERS_V1",
        "UserId|Username|Password|Role|RelatedRecordId|IsActive"))
    {
        return false;
    }

    if (!ensureFile("Departments.txt", "CC_DEPARTMENTS_V1",
        "DepartmentId|Name|Description"))
    {
        return false;
    }

    if (!ensureFile("Students.txt", "CC_STUDENTS_V1",
        "StudentId|RegistrationNo|FullName|DepartmentId|Semester|Email|Phone|IsActive"))
    {
        return false;
    }

    if (!ensureFile("Staff.txt", "CC_STAFF_V1",
        "StaffId|FullName|DepartmentId|Designation|Email|Phone|IsActive"))
    {
        return false;
    }

    if (!ensureFile("Facilities.txt", "CC_FACILITIES_V1",
        "FacilityId|Name|Type|Location|Capacity|IsActive"))
    {
        return false;
    }

    if (!ensureFile("Reservations.txt", "CC_RESERVATIONS_V1",
        "ReservationId|RequesterUserId|FacilityId|BookingDate|StartHour|EndHour|Status"))
    {
        return false;
    }

    if (!ensureFile("Complaints.txt", "CC_COMPLAINTS_V1",
        "ComplaintId|StudentId|Category|Description|Priority|Status|AssignedStaffId|ResolutionNote"))
    {
        return false;
    }

    if (!ensureFile("Events.txt", "CC_EVENTS_V1",
        "EventId|Name|Date|Capacity|Status"))
    {
        return false;
    }

    if (!ensureFile("EventRegistrations.txt", "CC_EVENT_REGISTRATIONS_V1",
        "RegistrationId|EventId|StudentId|Status"))
    {
        return false;
    }

    if (!ensureFile("Requests.txt", "CC_REQUESTS_V1",
        "RequestId|SubmittedById|RequestType|Description|Status"))
    {
        return false;
    }

    if (!ensureFile("Locations.txt", "CC_LOCATIONS_V1",
        "LocationId|LocationName"))
    {
        return false;
    }

    if (!ensureFile("Connections.txt", "CC_CONNECTIONS_V1",
        "FirstLocationId|SecondLocationId"))
    {
        return false;
    }

    return true;
}

bool FileManager::beginLoad(const string& fileName, const string& marker,
    const string& header, ifstream& input)
{
    input.open(makePath(fileName).c_str(), ios::in);

    if (!input.is_open())
    {
        lastError = lineError(fileName, 0,
            "file is missing or cannot be opened.");
        return false;
    }

    string line;

    if (!getline(input, line) || line != marker)
    {
        input.close();
        lastError = lineError(fileName, 1, "invalid marker.");
        return false;
    }

    if (!getline(input, line) ||
        splitHeaderFields(line) != splitHeaderFields(header))
    {
        input.close();
        lastError = lineError(fileName, 2, "invalid header.");
        return false;
    }

    return true;
}

vector<string> FileManager::splitHeaderFields(const string& line) const
{
    vector<string> fields;
    size_t fieldStart = 0;

    while (true)
    {
        size_t delimiterPosition = line.find('|', fieldStart);
        size_t fieldLength = delimiterPosition == string::npos ?
            string::npos : delimiterPosition - fieldStart;
        string field = line.substr(fieldStart, fieldLength);

        while (!field.empty() && field.at(field.length() - 1) == ' ')
        {
            field.erase(field.length() - 1);
        }

        fields.push_back(field);

        if (delimiterPosition == string::npos)
        {
            break;
        }

        fieldStart = delimiterPosition + 1;
    }

    return fields;
}

bool FileManager::finishLoad(const string& fileName, int lineNumber,
    ifstream& input)
{
    if (input.bad())
    {
        input.close();
        lastError = lineError(fileName, lineNumber,
            "file read failed before completion.");
        return false;
    }

    input.close();
    return true;
}

bool FileManager::readField(const string& line, int& position,
    string& value, bool finalField) const
{
    if (position < 0 || position > static_cast<int>(line.length()))
    {
        return false;
    }

    int delimiterPosition = -1;

    for (int index = position; index < static_cast<int>(line.length());
        index++)
    {
        if (line.at(index) == '|')
        {
            delimiterPosition = index;
            break;
        }
    }

    if (finalField)
    {
        if (delimiterPosition != -1)
        {
            return false;
        }

        value = line.substr(position);
        position = static_cast<int>(line.length()) + 1;
    }
    else
    {
        if (delimiterPosition == -1)
        {
            return false;
        }

        value = line.substr(position, delimiterPosition - position);
        position = delimiterPosition + 1;
    }

    while (!value.empty() && value.at(value.length() - 1) == ' ')
    {
        value.erase(value.length() - 1);
    }

    return true;
}

bool FileManager::parseInt(const string& value, int& result) const
{
    if (value == "")
    {
        return false;
    }

    result = 0;

    for (int index = 0; index < static_cast<int>(value.length()); index++)
    {
        char character = value.at(index);

        if (character < '0' || character > '9')
        {
            return false;
        }

        int digit = character - '0';

        if (result > 214748364 ||
            (result == 214748364 && digit > 7))
        {
            return false;
        }

        result = result * 10 + digit;
    }

    return true;
}

bool FileManager::parseBool(const string& value, bool& result) const
{
    if (value == "0")
    {
        result = false;
        return true;
    }

    if (value == "1")
    {
        result = true;
        return true;
    }

    return false;
}

bool FileManager::importError(const string& fileName, int lineNumber,
    const CampusSystem& system)
{
    lastError = lineError(fileName, lineNumber, system.getLastMessage());
    return false;
}

bool FileManager::validateText(const string& fileName, int lineNumber,
    const string& fieldName, const string& value, bool allowEmpty)
{
    if (!allowEmpty && value == "")
    {
        lastError = lineError(fileName, lineNumber,
            fieldName + " cannot be empty.");
        return false;
    }

    for (int index = 0; index < static_cast<int>(value.length()); index++)
    {
        char character = value.at(index);

        if (character == '|' || character == '\r' || character == '\n')
        {
            lastError = lineError(fileName, lineNumber,
                fieldName + " contains a reserved delimiter or line break.");
            return false;
        }
    }

    return true;
}

bool FileManager::beginSave(const string& fileName, const string& marker,
    ofstream& output)
{
    string temporaryPath = makePath(fileName) + ".tmp";
    string oldBackupPath = makePath(fileName) + ".bak.old";

    if (fileExists(temporaryPath))
    {
        lastError = fileName +
            ": recovery required. The pre-existing .tmp file was preserved "
            "for manual inspection.";
        return false;
    }

    if (fileExists(oldBackupPath))
    {
        lastError = fileName +
            ": recovery required. The pre-existing .bak.old file was "
            "preserved for manual inspection.";
        return false;
    }

    output.open(temporaryPath.c_str(), ios::out | ios::trunc);

    if (!output.is_open())
    {
        lastError = fileName + ": temporary file could not be opened.";
        return false;
    }

    output << marker << '\n';
    return true;
}

void FileManager::writeAlignedTable(ofstream& output, const string& header,
    const vector<vector<string>>& records) const
{
    vector<vector<string>> rows;
    rows.push_back(splitHeaderFields(header));

    for (int index = 0; index < static_cast<int>(records.size()); index++)
    {
        rows.push_back(records.at(index));
    }

    vector<int> widths(rows.at(0).size(), 0);

    for (int rowIndex = 0; rowIndex < static_cast<int>(rows.size());
        rowIndex++)
    {
        for (int columnIndex = 0;
            columnIndex < static_cast<int>(rows.at(rowIndex).size());
            columnIndex++)
        {
            int fieldWidth = static_cast<int>(
                rows.at(rowIndex).at(columnIndex).length());

            if (fieldWidth > widths.at(columnIndex))
            {
                widths.at(columnIndex) = fieldWidth;
            }
        }
    }

    for (int rowIndex = 0; rowIndex < static_cast<int>(rows.size());
        rowIndex++)
    {
        for (int columnIndex = 0;
            columnIndex < static_cast<int>(rows.at(rowIndex).size());
            columnIndex++)
        {
            if (columnIndex + 1 <
                static_cast<int>(rows.at(rowIndex).size()))
            {
                output << left << setw(widths.at(columnIndex))
                    << rows.at(rowIndex).at(columnIndex) << '|';
            }
            else
            {
                output << rows.at(rowIndex).at(columnIndex);
            }
        }

        output << '\n';
    }
}

bool FileManager::finishSave(const string& fileName, ofstream& output)
{
    output.flush();

    if (!output.good())
    {
        output.close();
        lastError = fileName + ": temporary file write failed.";
        return false;
    }

    output.close();

    if (output.fail())
    {
        lastError = fileName + ": temporary file could not be closed safely.";
        return false;
    }

    return commitFile(fileName);
}

bool FileManager::commitFile(const string& fileName)
{
    string targetPath = makePath(fileName);
    string temporaryPath = targetPath + ".tmp";
    string backupPath = targetPath + ".bak";
    string oldBackupPath = targetPath + ".bak.old";
    bool hadTarget = fileExists(targetPath);
    bool hadBackup = fileExists(backupPath);
    bool hadOldBackup = fileExists(oldBackupPath);

    if (!hadTarget)
    {
        if (hadBackup || hadOldBackup)
        {
            lastError = fileName +
                ": recovery required. The target is missing while backup "
                "artifacts exist; all artifacts were preserved.";
            return false;
        }

        if (rename(temporaryPath.c_str(), targetPath.c_str()) != 0)
        {
            lastError = fileName +
                ": temporary file could not become the missing target.";
            return false;
        }

        saveMayHaveChangedFiles = true;
        return true;
    }

    if (hadOldBackup)
    {
        lastError = fileName +
            ": recovery required. The pre-existing .bak.old file was "
            "preserved for manual inspection.";
        return false;
    }

    if (hadBackup &&
        rename(backupPath.c_str(), oldBackupPath.c_str()) != 0)
    {
        lastError = fileName +
            ": existing backup could not be staged as .bak.old; all files "
            "were preserved.";
        return false;
    }

    if (rename(targetPath.c_str(), backupPath.c_str()) != 0)
    {
        string error = fileName +
            ": current file could not be moved to backup.";

        if (hadBackup)
        {
            if (rename(oldBackupPath.c_str(), backupPath.c_str()) == 0)
            {
                error = error + " The previous backup was restored.";
            }
            else
            {
                error = error +
                    " The previous backup remains in .bak.old.";
            }
        }

        lastError = error;
        return false;
    }

    if (rename(temporaryPath.c_str(), targetPath.c_str()) != 0)
    {
        string error = fileName +
            ": temporary file could not replace the current file.";
        bool targetRestored =
            rename(backupPath.c_str(), targetPath.c_str()) == 0;

        if (targetRestored)
        {
            error = error + " The current file was restored.";
        }
        else
        {
            error = error +
                " The current file remains in .bak for manual recovery.";
        }

        if (hadBackup)
        {
            if (targetRestored &&
                rename(oldBackupPath.c_str(), backupPath.c_str()) == 0)
            {
                error = error + " The previous backup was restored.";
            }
            else
            {
                error = error +
                    " The previous backup remains in .bak.old.";
            }
        }

        lastError = error;
        return false;
    }

    saveMayHaveChangedFiles = true;

    if (hadBackup && remove(oldBackupPath.c_str()) != 0)
    {
        lastError = fileName +
            ": replacement succeeded, but staged .bak.old cleanup failed. "
            "Recovery artifacts were preserved.";
        return false;
    }

    return true;
}

string FileManager::getLastError() const
{
    return lastError;
}

bool FileManager::getSaveMayHaveChangedFiles() const
{
    return saveMayHaveChangedFiles;
}

#include<fstream>
#include"../Modules/CampusSystem.h"

using namespace std;

bool FileManager::loadDepartments(CampusSystem& system)
{
    const string fileName = "Departments.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_DEPARTMENTS_V1",
        "DepartmentId|Name|Description", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string departmentIdText;
        string name;
        string description;

        if (!readField(line, position, departmentIdText, false) ||
            !readField(line, position, name, false) ||
            !readField(line, position, description, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 3 fields.");
            return false;
        }

        int departmentId = 0;

        if (!parseInt(departmentIdText, departmentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for DepartmentId.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Name", name, false) ||
            !validateText(fileName, lineNumber, "Description",
            description, false))
        {
            input.close();
            return false;
        }

        if (!system.importDepartment(departmentId, name, description))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadStudents(CampusSystem& system)
{
    const string fileName = "Students.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_STUDENTS_V1",
        "StudentId|RegistrationNo|FullName|DepartmentId|Semester|Email|Phone|IsActive",
        input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string studentIdText;
        string registrationNo;
        string fullName;
        string departmentIdText;
        string semesterText;
        string email;
        string phone;
        string isActiveText;

        if (!readField(line, position, studentIdText, false) ||
            !readField(line, position, registrationNo, false) ||
            !readField(line, position, fullName, false) ||
            !readField(line, position, departmentIdText, false) ||
            !readField(line, position, semesterText, false) ||
            !readField(line, position, email, false) ||
            !readField(line, position, phone, false) ||
            !readField(line, position, isActiveText, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 8 fields.");
            return false;
        }

        int studentId = 0;
        int departmentId = 0;
        int semester = 0;
        bool isActive = false;

        if (!parseInt(studentIdText, studentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for StudentId.");
            return false;
        }

        if (!parseInt(departmentIdText, departmentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for DepartmentId.");
            return false;
        }

        if (!parseInt(semesterText, semester))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for Semester.");
            return false;
        }

        if (!parseBool(isActiveText, isActive))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid boolean for IsActive; expected 0 or 1.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "RegistrationNo",
            registrationNo, false) ||
            !validateText(fileName, lineNumber, "FullName", fullName,
            false) ||
            !validateText(fileName, lineNumber, "Email", email, false) ||
            !validateText(fileName, lineNumber, "Phone", phone, false))
        {
            input.close();
            return false;
        }

        if (!system.importStudent(studentId, registrationNo, fullName,
            departmentId, semester, email, phone, isActive))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadStaff(CampusSystem& system)
{
    const string fileName = "Staff.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_STAFF_V1",
        "StaffId|FullName|DepartmentId|Designation|Email|Phone|IsActive",
        input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string staffIdText;
        string fullName;
        string departmentIdText;
        string designation;
        string email;
        string phone;
        string isActiveText;

        if (!readField(line, position, staffIdText, false) ||
            !readField(line, position, fullName, false) ||
            !readField(line, position, departmentIdText, false) ||
            !readField(line, position, designation, false) ||
            !readField(line, position, email, false) ||
            !readField(line, position, phone, false) ||
            !readField(line, position, isActiveText, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 7 fields.");
            return false;
        }

        int staffId = 0;
        int departmentId = 0;
        bool isActive = false;

        if (!parseInt(staffIdText, staffId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for StaffId.");
            return false;
        }

        if (!parseInt(departmentIdText, departmentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for DepartmentId.");
            return false;
        }

        if (!parseBool(isActiveText, isActive))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid boolean for IsActive; expected 0 or 1.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "FullName", fullName,
            false) ||
            !validateText(fileName, lineNumber, "Designation", designation,
            false) ||
            !validateText(fileName, lineNumber, "Email", email, false) ||
            !validateText(fileName, lineNumber, "Phone", phone, false))
        {
            input.close();
            return false;
        }

        if (!system.importStaff(staffId, fullName, departmentId,
            designation, email, phone, isActive))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadUsers(CampusSystem& system)
{
    const string fileName = "Users.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_USERS_V1",
        "UserId|Username|Password|Role|RelatedRecordId|IsActive", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string userIdText;
        string username;
        string password;
        string role;
        string relatedRecordIdText;
        string isActiveText;

        if (!readField(line, position, userIdText, false) ||
            !readField(line, position, username, false) ||
            !readField(line, position, password, false) ||
            !readField(line, position, role, false) ||
            !readField(line, position, relatedRecordIdText, false) ||
            !readField(line, position, isActiveText, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 6 fields.");
            return false;
        }

        int userId = 0;
        int relatedRecordId = 0;
        bool isActive = false;

        if (!parseInt(userIdText, userId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for UserId.");
            return false;
        }

        if (!parseInt(relatedRecordIdText, relatedRecordId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for RelatedRecordId.");
            return false;
        }

        if (!parseBool(isActiveText, isActive))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid boolean for IsActive; expected 0 or 1.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Username", username,
            false) ||
            !validateText(fileName, lineNumber, "Password", password,
            false) ||
            !validateText(fileName, lineNumber, "Role", role, false))
        {
            input.close();
            return false;
        }

        if (!system.importUser(userId, username, password, role,
            relatedRecordId, isActive))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadFacilities(CampusSystem& system)
{
    const string fileName = "Facilities.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_FACILITIES_V1",
        "FacilityId|Name|Type|Location|Capacity|IsActive", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string facilityIdText;
        string name;
        string type;
        string location;
        string capacityText;
        string isActiveText;

        if (!readField(line, position, facilityIdText, false) ||
            !readField(line, position, name, false) ||
            !readField(line, position, type, false) ||
            !readField(line, position, location, false) ||
            !readField(line, position, capacityText, false) ||
            !readField(line, position, isActiveText, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 6 fields.");
            return false;
        }

        int facilityId = 0;
        int capacity = 0;
        bool isActive = false;

        if (!parseInt(facilityIdText, facilityId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for FacilityId.");
            return false;
        }

        if (!parseInt(capacityText, capacity))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for Capacity.");
            return false;
        }

        if (!parseBool(isActiveText, isActive))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid boolean for IsActive; expected 0 or 1.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Name", name, false) ||
            !validateText(fileName, lineNumber, "Type", type, false) ||
            !validateText(fileName, lineNumber, "Location", location,
            false))
        {
            input.close();
            return false;
        }

        if (!system.importFacility(facilityId, name, type, location,
            capacity, isActive))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadReservations(CampusSystem& system)
{
    const string fileName = "Reservations.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_RESERVATIONS_V1",
        "ReservationId|RequesterUserId|FacilityId|BookingDate|StartHour|EndHour|Status",
        input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string reservationIdText;
        string requesterUserIdText;
        string facilityIdText;
        string bookingDate;
        string startHourText;
        string endHourText;
        string status;

        if (!readField(line, position, reservationIdText, false) ||
            !readField(line, position, requesterUserIdText, false) ||
            !readField(line, position, facilityIdText, false) ||
            !readField(line, position, bookingDate, false) ||
            !readField(line, position, startHourText, false) ||
            !readField(line, position, endHourText, false) ||
            !readField(line, position, status, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 7 fields.");
            return false;
        }

        int reservationId = 0;
        int requesterUserId = 0;
        int facilityId = 0;
        int startHour = 0;
        int endHour = 0;

        if (!parseInt(reservationIdText, reservationId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for ReservationId.");
            return false;
        }

        if (!parseInt(requesterUserIdText, requesterUserId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for RequesterUserId.");
            return false;
        }

        if (!parseInt(facilityIdText, facilityId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for FacilityId.");
            return false;
        }

        if (!parseInt(startHourText, startHour))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for StartHour.");
            return false;
        }

        if (!parseInt(endHourText, endHour))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for EndHour.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "BookingDate",
            bookingDate, false) ||
            !validateText(fileName, lineNumber, "Status", status, false))
        {
            input.close();
            return false;
        }

        if (!system.importReservation(reservationId, requesterUserId,
            facilityId, bookingDate, startHour, endHour, status))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadComplaints(CampusSystem& system)
{
    const string fileName = "Complaints.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_COMPLAINTS_V1",
        "ComplaintId|StudentId|Category|Description|Priority|Status|AssignedStaffId|ResolutionNote",
        input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string complaintIdText;
        string studentIdText;
        string category;
        string description;
        string priorityText;
        string status;
        string assignedStaffIdText;
        string resolutionNote;

        if (!readField(line, position, complaintIdText, false) ||
            !readField(line, position, studentIdText, false) ||
            !readField(line, position, category, false) ||
            !readField(line, position, description, false) ||
            !readField(line, position, priorityText, false) ||
            !readField(line, position, status, false) ||
            !readField(line, position, assignedStaffIdText, false) ||
            !readField(line, position, resolutionNote, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 8 fields.");
            return false;
        }

        int complaintId = 0;
        int studentId = 0;
        int priority = 0;
        int assignedStaffId = 0;

        if (!parseInt(complaintIdText, complaintId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for ComplaintId.");
            return false;
        }

        if (!parseInt(studentIdText, studentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for StudentId.");
            return false;
        }

        if (!parseInt(priorityText, priority))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for Priority.");
            return false;
        }

        if (assignedStaffIdText != "" &&
            !parseInt(assignedStaffIdText, assignedStaffId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for AssignedStaffId.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Category", category,
            false) ||
            !validateText(fileName, lineNumber, "Description", description,
            false) ||
            !validateText(fileName, lineNumber, "Status", status, false) ||
            !validateText(fileName, lineNumber, "ResolutionNote",
            resolutionNote, true))
        {
            input.close();
            return false;
        }

        if (!system.importComplaint(complaintId, studentId, category,
            description, priority, status, assignedStaffId, resolutionNote))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadEvents(CampusSystem& system)
{
    const string fileName = "Events.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_EVENTS_V1",
        "EventId|Name|Date|Capacity|Status", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string eventIdText;
        string name;
        string date;
        string capacityText;
        string status;

        if (!readField(line, position, eventIdText, false) ||
            !readField(line, position, name, false) ||
            !readField(line, position, date, false) ||
            !readField(line, position, capacityText, false) ||
            !readField(line, position, status, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 5 fields.");
            return false;
        }

        int eventId = 0;
        int capacity = 0;

        if (!parseInt(eventIdText, eventId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for EventId.");
            return false;
        }

        if (!parseInt(capacityText, capacity))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for Capacity.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Name", name, false) ||
            !validateText(fileName, lineNumber, "Date", date, false) ||
            !validateText(fileName, lineNumber, "Status", status, false))
        {
            input.close();
            return false;
        }

        if (!system.importEvent(eventId, name, date, capacity, status))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadEventRegistrations(CampusSystem& system)
{
    const string fileName = "EventRegistrations.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_EVENT_REGISTRATIONS_V1",
        "RegistrationId|EventId|StudentId|Status", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string registrationIdText;
        string eventIdText;
        string studentIdText;
        string status;

        if (!readField(line, position, registrationIdText, false) ||
            !readField(line, position, eventIdText, false) ||
            !readField(line, position, studentIdText, false) ||
            !readField(line, position, status, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 4 fields.");
            return false;
        }

        int registrationId = 0;
        int eventId = 0;
        int studentId = 0;

        if (!parseInt(registrationIdText, registrationId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for RegistrationId.");
            return false;
        }

        if (!parseInt(eventIdText, eventId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for EventId.");
            return false;
        }

        if (!parseInt(studentIdText, studentId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for StudentId.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "Status", status, false))
        {
            input.close();
            return false;
        }

        if (!system.importEventRegistration(registrationId, eventId,
            studentId, status))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadRequests(CampusSystem& system)
{
    const string fileName = "Requests.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_REQUESTS_V1",
        "RequestId|SubmittedById|RequestType|Description|Status", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string requestIdText;
        string submittedByIdText;
        string requestType;
        string description;
        string status;

        if (!readField(line, position, requestIdText, false) ||
            !readField(line, position, submittedByIdText, false) ||
            !readField(line, position, requestType, false) ||
            !readField(line, position, description, false) ||
            !readField(line, position, status, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 5 fields.");
            return false;
        }

        int requestId = 0;
        int submittedById = 0;

        if (!parseInt(requestIdText, requestId))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for RequestId.");
            return false;
        }

        if (!parseInt(submittedByIdText, submittedById))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "invalid integer for SubmittedById.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "RequestType", requestType,
            false) ||
            !validateText(fileName, lineNumber, "Description", description,
            false) ||
            !validateText(fileName, lineNumber, "Status", status, false))
        {
            input.close();
            return false;
        }

        if (!system.importRequest(requestId, submittedById, requestType,
            description, status))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadLocations(CampusSystem& system)
{
    const string fileName = "Locations.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_LOCATIONS_V1",
        "LocationId|LocationName", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string locationId;
        string locationName;

        if (!readField(line, position, locationId, false) ||
            !readField(line, position, locationName, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 2 fields.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "LocationId", locationId,
            false) ||
            !validateText(fileName, lineNumber, "LocationName",
            locationName, false))
        {
            input.close();
            return false;
        }

        if (!system.importCampusLocation(locationId, locationName))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadConnections(CampusSystem& system)
{
    const string fileName = "Connections.txt";
    ifstream input;

    if (!beginLoad(fileName, "CC_CONNECTIONS_V1",
        "FirstLocationId|SecondLocationId", input))
    {
        return false;
    }

    string line;
    int lineNumber = 2;

    while (getline(input, line))
    {
        lineNumber++;
        int position = 0;
        string firstLocationId;
        string secondLocationId;

        if (!readField(line, position, firstLocationId, false) ||
            !readField(line, position, secondLocationId, true))
        {
            input.close();
            lastError = lineError(fileName, lineNumber,
                "expected 2 fields.");
            return false;
        }

        if (!validateText(fileName, lineNumber, "FirstLocationId",
            firstLocationId, false) ||
            !validateText(fileName, lineNumber, "SecondLocationId",
            secondLocationId, false))
        {
            input.close();
            return false;
        }

        if (!system.importCampusConnection(firstLocationId,
            secondLocationId))
        {
            input.close();
            return importError(fileName, lineNumber, system);
        }
    }

    return finishLoad(fileName, lineNumber + 1, input);
}

bool FileManager::loadAll(CampusSystem& system)
{
    lastError = "";
    system.clearAllData();

    if (!loadDepartments(system) || !loadStudents(system) ||
        !loadStaff(system) || !loadUsers(system) ||
        !loadFacilities(system) || !loadReservations(system) ||
        !loadComplaints(system) || !loadEvents(system) ||
        !loadEventRegistrations(system) || !loadRequests(system) ||
        !loadLocations(system) || !loadConnections(system))
    {
        system.clearAllData();
        return false;
    }

    if (!system.rebuildDerivedStructures())
    {
        lastError = "Derived structures: " + system.getLastMessage();
        system.clearAllData();
        return false;
    }

    return true;
}

#include<fstream>
#include"../Modules/CampusSystem.h"

using namespace std;

bool FileManager::validateAll(const CampusSystem& system)
{
    CampusSystem validation;
    int lineNumber = 3;
    DepartmentNode* departmentNode = system.getDepartments().getFirst();

    while (departmentNode != nullptr)
    {
        Department* department = departmentNode->getData();

        if (!validateText("Departments.txt", lineNumber, "Name",
            department->getName(), false) ||
            !validateText("Departments.txt", lineNumber, "Description",
            department->getDescription(), false))
        {
            return false;
        }

        if (!validation.importDepartment(department->getDepartmentId(),
            department->getName(), department->getDescription()))
        {
            lastError = lineError("Departments.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        departmentNode = departmentNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    StudentNode* studentNode = system.getStudents().getFirst();

    while (studentNode != nullptr)
    {
        Student* student = studentNode->getData();

        if (!validateText("Students.txt", lineNumber, "RegistrationNo",
            student->getRegistrationNo(), false) ||
            !validateText("Students.txt", lineNumber, "FullName",
            student->getFullName(), false) ||
            !validateText("Students.txt", lineNumber, "Email",
            student->getEmail(), false) ||
            !validateText("Students.txt", lineNumber, "Phone",
            student->getPhone(), false))
        {
            return false;
        }

        if (!validation.importStudent(student->getStudentId(),
            student->getRegistrationNo(), student->getFullName(),
            student->getDepartmentId(), student->getSemester(),
            student->getEmail(), student->getPhone(),
            student->getIsActive()))
        {
            lastError = lineError("Students.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        studentNode = studentNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    StaffNode* staffNode = system.getStaffMembers().getFirst();

    while (staffNode != nullptr)
    {
        Staff* staffMember = staffNode->getData();

        if (!validateText("Staff.txt", lineNumber, "FullName",
            staffMember->getFullName(), false) ||
            !validateText("Staff.txt", lineNumber, "Designation",
            staffMember->getDesignation(), false) ||
            !validateText("Staff.txt", lineNumber, "Email",
            staffMember->getEmail(), false) ||
            !validateText("Staff.txt", lineNumber, "Phone",
            staffMember->getPhone(), false))
        {
            return false;
        }

        if (!validation.importStaff(staffMember->getStaffId(),
            staffMember->getFullName(), staffMember->getDepartmentId(),
            staffMember->getDesignation(), staffMember->getEmail(),
            staffMember->getPhone(), staffMember->getIsActive()))
        {
            lastError = lineError("Staff.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        staffNode = staffNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    UserNode* userNode = system.getUsers().getFirst();

    while (userNode != nullptr)
    {
        User* user = userNode->getData();

        if (!validateText("Users.txt", lineNumber, "Username",
            user->getUsername(), false) ||
            !validateText("Users.txt", lineNumber, "Password",
            user->getPassword(), false) ||
            !validateText("Users.txt", lineNumber, "Role",
            user->getRole(), false))
        {
            return false;
        }

        if (!validation.importUser(user->getUserId(), user->getUsername(),
            user->getPassword(), user->getRole(),
            user->getRelatedRecordId(), user->getIsActive()))
        {
            lastError = lineError("Users.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        userNode = userNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    FacilityNode* facilityNode = system.getFacilities().getFirst();

    while (facilityNode != nullptr)
    {
        Facility* facility = facilityNode->getData();

        if (!validateText("Facilities.txt", lineNumber, "Name",
            facility->getName(), false) ||
            !validateText("Facilities.txt", lineNumber, "Type",
            facility->getType(), false) ||
            !validateText("Facilities.txt", lineNumber, "Location",
            facility->getLocation(), false))
        {
            return false;
        }

        if (!validation.importFacility(facility->getFacilityId(),
            facility->getName(), facility->getType(),
            facility->getLocation(), facility->getCapacity(),
            facility->getIsActive()))
        {
            lastError = lineError("Facilities.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        facilityNode = facilityNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    ReservationNode* reservationNode = system.getReservations().getFirst();

    while (reservationNode != nullptr)
    {
        Reservation* reservation = reservationNode->getData();

        if (!validateText("Reservations.txt", lineNumber, "BookingDate",
            reservation->getBookingDate(), false) ||
            !validateText("Reservations.txt", lineNumber, "Status",
            reservation->getStatus(), false))
        {
            return false;
        }

        if (!validation.importReservation(reservation->getReservationId(),
            reservation->getRequesterUserId(), reservation->getFacilityId(),
            reservation->getBookingDate(), reservation->getStartHour(),
            reservation->getEndHour(), reservation->getStatus()))
        {
            lastError = lineError("Reservations.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        reservationNode = reservationNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    ComplaintNode* complaintNode = system.getComplaints().getFirst();

    while (complaintNode != nullptr)
    {
        Complaint* complaint = complaintNode->getData();

        if (!validateText("Complaints.txt", lineNumber, "Category",
            complaint->getCategory(), false) ||
            !validateText("Complaints.txt", lineNumber, "Description",
            complaint->getDescription(), false) ||
            !validateText("Complaints.txt", lineNumber, "Status",
            complaint->getStatus(), false) ||
            !validateText("Complaints.txt", lineNumber, "ResolutionNote",
            complaint->getResolutionNote(), true))
        {
            return false;
        }

        if (!validation.importComplaint(complaint->getComplaintId(),
            complaint->getStudentId(), complaint->getCategory(),
            complaint->getDescription(), complaint->getPriority(),
            complaint->getStatus(), complaint->getAssignedStaffId(),
            complaint->getResolutionNote()))
        {
            lastError = lineError("Complaints.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        complaintNode = complaintNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    EventNode* eventNode = system.getEvents().getFirst();

    while (eventNode != nullptr)
    {
        Event* event = eventNode->getData();

        if (!validateText("Events.txt", lineNumber, "Name",
            event->getName(), false) ||
            !validateText("Events.txt", lineNumber, "Date",
            event->getDate(), false) ||
            !validateText("Events.txt", lineNumber, "Status",
            event->getStatus(), false))
        {
            return false;
        }

        if (!validation.importEvent(event->getEventId(), event->getName(),
            event->getDate(), event->getCapacity(), event->getStatus()))
        {
            lastError = lineError("Events.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        eventNode = eventNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    EventRegistrationNode* registrationNode =
        system.getEventRegistrations().getFirst();

    while (registrationNode != nullptr)
    {
        EventRegistration* registration = registrationNode->getData();

        if (!validateText("EventRegistrations.txt", lineNumber, "Status",
            registration->getStatus(), false))
        {
            return false;
        }

        if (!validation.importEventRegistration(
            registration->getRegistrationId(), registration->getEventId(),
            registration->getStudentId(), registration->getStatus()))
        {
            lastError = lineError("EventRegistrations.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        registrationNode = registrationNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    RequestListNode* requestNode = system.getRequests().getFirst();

    while (requestNode != nullptr)
    {
        Request* request = requestNode->getData();

        if (!validateText("Requests.txt", lineNumber, "RequestType",
            request->getRequestType(), false) ||
            !validateText("Requests.txt", lineNumber, "Description",
            request->getDescription(), false) ||
            !validateText("Requests.txt", lineNumber, "Status",
            request->getStatus(), false))
        {
            return false;
        }

        if (!validation.importRequest(request->getRequestId(),
            request->getSubmittedById(), request->getRequestType(),
            request->getDescription(), request->getStatus()))
        {
            lastError = lineError("Requests.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        requestNode = requestNode->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    GraphVertex* vertex = system.getCampusGraph().getFirst();

    while (vertex != nullptr)
    {
        if (!validateText("Locations.txt", lineNumber, "LocationId",
            vertex->getLocationId(), false) ||
            !validateText("Locations.txt", lineNumber, "LocationName",
            vertex->getLocationName(), false))
        {
            return false;
        }

        if (!validation.importCampusLocation(vertex->getLocationId(),
            vertex->getLocationName()))
        {
            lastError = lineError("Locations.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        vertex = vertex->getNext();
        lineNumber++;
    }

    lineNumber = 3;
    GraphConnectionNode* connection =
        system.getCampusGraph().getFirstConnection();

    while (connection != nullptr)
    {
        GraphVertex* firstLocation = connection->getFirstLocation();
        GraphVertex* secondLocation = connection->getSecondLocation();

        if (!validation.importCampusConnection(
            firstLocation->getLocationId(), secondLocation->getLocationId()))
        {
            lastError = lineError("Connections.txt", lineNumber,
                validation.getLastMessage());
            return false;
        }

        connection = connection->getNext();
        lineNumber++;
    }

    return true;
}

bool FileManager::saveDepartments(const CampusSystem& system)
{
    const string fileName = "Departments.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_DEPARTMENTS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    DepartmentNode* current = system.getDepartments().getFirst();

    while (current != nullptr)
    {
        Department* department = current->getData();
        records.push_back(vector<string>{
            numberText(department->getDepartmentId()),
            department->getName(),
            department->getDescription()
        });
        current = current->getNext();
    }

    writeAlignedTable(output, "DepartmentId|Name|Description", records);
    return finishSave(fileName, output);
}

bool FileManager::saveStudents(const CampusSystem& system)
{
    const string fileName = "Students.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_STUDENTS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    StudentNode* current = system.getStudents().getFirst();

    while (current != nullptr)
    {
        Student* student = current->getData();
        records.push_back(vector<string>{
            numberText(student->getStudentId()),
            student->getRegistrationNo(),
            student->getFullName(),
            numberText(student->getDepartmentId()),
            numberText(student->getSemester()),
            student->getEmail(),
            student->getPhone(),
            student->getIsActive() ? "1" : "0"
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "StudentId|RegistrationNo|FullName|DepartmentId|Semester|Email|Phone|IsActive",
        records);
    return finishSave(fileName, output);
}

bool FileManager::saveStaff(const CampusSystem& system)
{
    const string fileName = "Staff.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_STAFF_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    StaffNode* current = system.getStaffMembers().getFirst();

    while (current != nullptr)
    {
        Staff* staffMember = current->getData();
        records.push_back(vector<string>{
            numberText(staffMember->getStaffId()),
            staffMember->getFullName(),
            numberText(staffMember->getDepartmentId()),
            staffMember->getDesignation(),
            staffMember->getEmail(),
            staffMember->getPhone(),
            staffMember->getIsActive() ? "1" : "0"
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "StaffId|FullName|DepartmentId|Designation|Email|Phone|IsActive",
        records);
    return finishSave(fileName, output);
}

bool FileManager::saveUsers(const CampusSystem& system)
{
    const string fileName = "Users.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_USERS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    UserNode* current = system.getUsers().getFirst();

    while (current != nullptr)
    {
        User* user = current->getData();
        records.push_back(vector<string>{
            numberText(user->getUserId()),
            user->getUsername(),
            user->getPassword(),
            user->getRole(),
            numberText(user->getRelatedRecordId()),
            user->getIsActive() ? "1" : "0"
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "UserId|Username|Password|Role|RelatedRecordId|IsActive", records);
    return finishSave(fileName, output);
}

bool FileManager::saveFacilities(const CampusSystem& system)
{
    const string fileName = "Facilities.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_FACILITIES_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    FacilityNode* current = system.getFacilities().getFirst();

    while (current != nullptr)
    {
        Facility* facility = current->getData();
        records.push_back(vector<string>{
            numberText(facility->getFacilityId()),
            facility->getName(),
            facility->getType(),
            facility->getLocation(),
            numberText(facility->getCapacity()),
            facility->getIsActive() ? "1" : "0"
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "FacilityId|Name|Type|Location|Capacity|IsActive", records);
    return finishSave(fileName, output);
}

bool FileManager::saveReservations(const CampusSystem& system)
{
    const string fileName = "Reservations.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_RESERVATIONS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    ReservationNode* current = system.getReservations().getFirst();

    while (current != nullptr)
    {
        Reservation* reservation = current->getData();
        records.push_back(vector<string>{
            numberText(reservation->getReservationId()),
            numberText(reservation->getRequesterUserId()),
            numberText(reservation->getFacilityId()),
            reservation->getBookingDate(),
            numberText(reservation->getStartHour()),
            numberText(reservation->getEndHour()),
            reservation->getStatus()
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "ReservationId|RequesterUserId|FacilityId|BookingDate|StartHour|EndHour|Status",
        records);
    return finishSave(fileName, output);
}

bool FileManager::saveComplaints(const CampusSystem& system)
{
    const string fileName = "Complaints.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_COMPLAINTS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    ComplaintNode* current = system.getComplaints().getFirst();

    while (current != nullptr)
    {
        Complaint* complaint = current->getData();
        string assignedStaffId =
            complaint->getAssignedStaffId() > 0 ?
            numberText(complaint->getAssignedStaffId()) : "";
        records.push_back(vector<string>{
            numberText(complaint->getComplaintId()),
            numberText(complaint->getStudentId()),
            complaint->getCategory(),
            complaint->getDescription(),
            numberText(complaint->getPriority()),
            complaint->getStatus(),
            assignedStaffId,
            complaint->getResolutionNote()
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "ComplaintId|StudentId|Category|Description|Priority|Status|AssignedStaffId|ResolutionNote",
        records);
    return finishSave(fileName, output);
}

bool FileManager::saveEvents(const CampusSystem& system)
{
    const string fileName = "Events.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_EVENTS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    EventNode* current = system.getEvents().getFirst();

    while (current != nullptr)
    {
        Event* event = current->getData();
        records.push_back(vector<string>{
            numberText(event->getEventId()),
            event->getName(),
            event->getDate(),
            numberText(event->getCapacity()),
            event->getStatus()
        });
        current = current->getNext();
    }

    writeAlignedTable(output, "EventId|Name|Date|Capacity|Status", records);
    return finishSave(fileName, output);
}

bool FileManager::saveEventRegistrations(const CampusSystem& system)
{
    const string fileName = "EventRegistrations.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_EVENT_REGISTRATIONS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    EventRegistrationNode* current =
        system.getEventRegistrations().getFirst();

    while (current != nullptr)
    {
        EventRegistration* registration = current->getData();
        records.push_back(vector<string>{
            numberText(registration->getRegistrationId()),
            numberText(registration->getEventId()),
            numberText(registration->getStudentId()),
            registration->getStatus()
        });
        current = current->getNext();
    }

    writeAlignedTable(output, "RegistrationId|EventId|StudentId|Status",
        records);
    return finishSave(fileName, output);
}

bool FileManager::saveRequests(const CampusSystem& system)
{
    const string fileName = "Requests.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_REQUESTS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    RequestListNode* current = system.getRequests().getFirst();

    while (current != nullptr)
    {
        Request* request = current->getData();
        records.push_back(vector<string>{
            numberText(request->getRequestId()),
            numberText(request->getSubmittedById()),
            request->getRequestType(),
            request->getDescription(),
            request->getStatus()
        });
        current = current->getNext();
    }

    writeAlignedTable(output,
        "RequestId|SubmittedById|RequestType|Description|Status", records);
    return finishSave(fileName, output);
}

bool FileManager::saveLocations(const CampusSystem& system)
{
    const string fileName = "Locations.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_LOCATIONS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    GraphVertex* current = system.getCampusGraph().getFirst();

    while (current != nullptr)
    {
        records.push_back(vector<string>{
            current->getLocationId(),
            current->getLocationName()
        });
        current = current->getNext();
    }

    writeAlignedTable(output, "LocationId|LocationName", records);
    return finishSave(fileName, output);
}

bool FileManager::saveConnections(const CampusSystem& system)
{
    const string fileName = "Connections.txt";
    ofstream output;

    if (!beginSave(fileName, "CC_CONNECTIONS_V1", output))
    {
        return false;
    }

    vector<vector<string>> records;
    GraphConnectionNode* connection =
        system.getCampusGraph().getFirstConnection();

    while (connection != nullptr)
    {
        records.push_back(vector<string>{
            connection->getFirstLocation()->getLocationId(),
            connection->getSecondLocation()->getLocationId()
        });
        connection = connection->getNext();
    }

    writeAlignedTable(output, "FirstLocationId|SecondLocationId", records);
    return finishSave(fileName, output);
}

bool FileManager::saveAll(const CampusSystem& system)
{
    lastError = "";
    saveMayHaveChangedFiles = false;

    if (!ensureFiles())
    {
        return false;
    }

    if (!validateAll(system))
    {
        return false;
    }

    if (!saveDepartments(system) || !saveStudents(system) ||
        !saveStaff(system) || !saveUsers(system) ||
        !saveFacilities(system) || !saveReservations(system) ||
        !saveComplaints(system) || !saveEvents(system) ||
        !saveEventRegistrations(system) || !saveRequests(system) ||
        !saveLocations(system) || !saveConnections(system))
    {
        return false;
    }

    return true;
}

#endif
