# CampusConnect Viva Notes

## Project in one paragraph

CampusConnect is a console program that manages a university campus. Admin, Staff and Student users log in and get different menus. All records are kept in linked lists that I wrote myself, and they are saved in text files.

## How the program is organised

```text
main.cpp
 ├── CampusSystem   program rules (Modules)
 ├── FileManager    saving and loading (FileHandling)
 └── ConsoleApp     menus (UI)
```

`main` creates the three objects, loads the data and starts the menu. Menus call `CampusSystem`, and after a successful change `FileManager` saves the files.

## Data structures

| Structure | Class | Used for | Main functions |
|---|---|---|---|
| Singly linked list | `StudentList`, `StaffList` and others | Storing all records | `insert`, `searchById`, `display` |
| Stack | `UndoStack` | Undoing a reservation cancellation | `push`, `pop`, `peek` |
| Queue | `PendingRequestQueue` | Processing requests in arrival order | `enqueue`, `dequeue`, `peek` |
| Queue | `ReservationQueue`, `RegistrationQueue` | Choosing who leaves a waiting list first | `enqueue`, `dequeue` |
| Sorted linked priority queue | `ComplaintPriorityQueue` | Listing unassigned complaints by priority | `insert`, `peek` |
| Binary search tree | `StudentBST` | Finding a student by ID | `insert`, `searchById`, `displayInOrder` |
| Graph (adjacency list) | `CampusGraph` | Campus routes | `addLocation`, `addConnection`, `findRoute` |

`RequestQueue` is a simpler queue used only in the data structure demonstration.

## Time complexity

| Operation | Cost | Reason |
|---|---|---|
| Linked list insert | O(n) | It first searches for a duplicate ID |
| Linked list search | O(n) | Nodes are checked one by one |
| Stack push and pop | O(1) | Only the top changes |
| Queue dequeue | O(1) | Only the front changes |
| Queue enqueue (project queues) | O(n) | It first checks for a duplicate |
| Priority queue insert | O(n) | It walks to the correct position |
| Priority queue peek or extract | O(1) | The highest is at the front |
| BST search | O(log n) average, O(n) worst | Depends on the tree's height |
| Breadth-first search | O(V + E) | Each location and path is visited once |

## Important functions in `CampusSystem`

| Function | What it does |
|---|---|
| `login` | Checks username, password and whether the account is active |
| `requestReservation` | Confirms a booking, or puts it on the waiting list if the time clashes |
| `cancelReservation` | Cancels, then promotes waiting bookings that now fit |
| `undoLastReservationAction` | Restores the last cancellation if it is still valid |
| `submitComplaint`, `assignComplaint` | Creates a complaint and gives it to a staff member |
| `registerForEvent` | Registers a student, or waitlists them if the event is full |
| `processNextRequest` | Approves or rejects the request at the front of the queue |
| `findCampusRoute` | Returns the route with the fewest connections |

## Likely questions

**Why linked lists and not arrays?**
A linked list grows one node at a time, so there is no fixed size. The cost is that searching is O(n).

**What is the difference between a stack and a queue?**
A stack removes the newest item first (LIFO). A queue removes the oldest item first (FIFO).

**Why is the priority queue not a heap?**
A heap is usually built on an array, and this project uses no arrays. A sorted linked list is simpler, with O(n) insert and O(1) removal.

**Which complaint comes first when priorities are equal?**
The one with the smaller complaint ID, which is the older one.

**When does the BST become slow?**
When IDs are added in increasing order, the tree becomes a chain and search is O(n). An AVL tree would keep it balanced.

**Why breadth-first search and not Dijkstra?**
Connections have no distances. Breadth-first search finds the route with the fewest connections.

**How do you know two bookings clash?**
Same facility and date, and `newStart < oldEnd && newEnd > oldStart`. A booking may start when another ends.

**Where is recursion used?**
In the BST (insert, search, delete, traversal) and in `buildRoute` of the graph.

**What is a destructor doing in your structures?**
It deletes every node that the structure created with `new`.

**Why do the queues and BST hold pointers?**
The linked list owns each record. Other structures point to it, so there is only one copy.

**How is data kept after closing?**
Each record type has a text file in `Data`, with fields separated by `|`.

## Demo steps

Log in by choosing `1` on the first menu. These steps assume no reservations or complaints exist yet.

| Step | Login | Menu choices and input | Expected result |
|---|---|---|---|
| 1 | `student1` | 4, 2: facility 1, date 2027-03-10, 10 to 12, yes | Reservation confirmed |
| 2 | `staff1` | 5, 2: facility 1, date 2027-03-10, 11 to 13, yes | Added to the waiting list |
| 3 | `student1` | 4, 3: cancel your reservation | Staff booking is promoted |
| 4 | `student1` | 4, 2: book facility 2, then 3 to cancel it, then 4 | Cancellation is undone |
| 5 | `student1` | 5, 2: submit two complaints | Both are saved |
| 6 | `admin` | 7, 3: set the second to priority 4, then 2 | It is listed first |
| 7 | `student1` | 8, 2: from `GATE` to `LAB` | `GATE -> LIB -> LAB` |
| 8 | `student1` | 8, 2: from `GATE` to `SPORTS` | No route found |
| 9 | `student1` | 7, 2: submit a request | Request is pending |
| 10 | `admin` | 9, 3: approve | Request is approved |
| 11 | any | Exit, run again and list the records | Records are still there |

## Limitations to mention honestly

- Passwords are stored as plain text.
- The BST does not balance itself.
- The priority queue shows the order, but Admin still chooses which complaint to assign.
- Undo works only for reservation cancellations.
