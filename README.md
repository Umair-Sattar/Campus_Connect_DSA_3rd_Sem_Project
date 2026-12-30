# CampusConnect C++

A menu-driven console program for managing a university campus. It is a Data Structures and Algorithms semester project written in C++14 for MinGW GCC 6.3.0.

## Build and run

Open a terminal in this folder:

```powershell
g++ -std=c++14 main.cpp -o CampusConnect.exe
.\CampusConnect.exe
```

`main.cpp` includes the headers, and each header contains both the declarations and the code, so it is the only file you compile.

## Demo accounts

| Role | Username | Password |
|---|---|---|
| Admin | `admin` | `Admin@123` |
| Staff | `staff1` | `Staff@123` |
| Student | `student1` | `Student@123` |

## Features

- Login with Admin, Staff and Student menus
- Departments, students, staff and facilities
- Reservations with a waiting list and undo
- Complaints processed by priority
- Events and registrations with a waiting list
- Request processing
- Campus route finding
- Summary report
- Data structure demonstration with sample data

## Data structures

All are built by hand with linked nodes.

| Structure | Used for |
|---|---|
| Linked list | Storing all records |
| Stack | Undo of reservation cancellation |
| Queue | Requests and waiting lists |
| Sorted linked priority queue | Complaints |
| Binary search tree | Finding students by ID |
| Graph with breadth-first search | Campus routes |

## Folders

| Folder | Contents |
|---|---|
| `Classes` | Record classes |
| `DataStructures` | Data structures |
| `Modules` | Program rules |
| `FileHandling` | Saving and loading |
| `UI` | Console menus |
| `Data` | Saved text files |

## Data files

Records are saved in `.txt` files in `Data`, with fields separated by `|`. Each save keeps the previous version as a `.bak` file.

## Limitations

- Passwords are stored as plain text, for demonstration only.
- Text cannot contain the `|` character.
- Reservations use whole hours.

## Viva notes

See [VIVA_NOTES.md](VIVA_NOTES.md) for data structures, likely questions and demo steps.
