# Flight Management System

A C++ Data Structures and Algorithms project that simulates an airport flight management system using **Binary Search Trees (BST), Max-Heaps, and Graphs**.

The system manages flight records, prioritizes departures, and finds routes between airports using graph traversal algorithms.

## Project Modules

### Module 1: Flight Database – Binary Search Tree (BST)

The BST is used as the master database for storing and managing flight records.

**Features:**
- Add new flight records.
- Search for flights using Flight ID.
- Delete flight records.
- Display all flights using inorder traversal.
- Search flights by status.
- Calculate Estimated Time of Arrival (ETA).
- Save and load flight records using file handling.

**File:** `flights.txt`

### Module 2: Departure Queue – Max-Heap

A Max-Heap manages flights waiting for departure according to their priority.

**Priority rules:**
- Scheduled: 100
- Delayed: 200 + delay minutes
- Emergency: 300 + delay minutes

**Features:**
- Register flights from the BST into the departure queue.
- View the next highest-priority flight.
- Clear flights from the departure queue.
- Declare emergency flights.
- Update flight delays.
- Display the departure board.
- Save and load departure queue records.

**File:** `priority_flights.txt`

### Module 3: Airport Network and Route Finder – Graph

A directed graph represents connections between airports.

- Airports are represented as vertices.
- Active departure queue flights are represented as directed edges.
- Each edge stores its corresponding flight information.
- The graph is rebuilt from the departure queue at startup and when relevant flight records change.

**Features:**
- Display airport connections.
- Find routes using Breadth-First Search (BFS).
- Find all possible simple routes using Depth-First Search (DFS).
- Find routes with the fewest flight legs.
- Calculate total fares for connecting routes.
- Identify the lowest-fare route.
- Detect when no route exists or an airport is not found.

## Data Structures and Algorithms Used

| Data Structure / Algorithm | Purpose |
|---|---|
| Binary Search Tree | Flight database management |
| Max-Heap | Departure priority management |
| Directed Graph | Airport connections |
| BFS | Finding routes with the fewest legs |
| DFS | Exploring all possible simple routes |
| File Handling | Saving and loading flight records |

## Project Testing

The Graph Module was tested using eight scenarios:

1. **Startup and Graph Verification** – Verified the airport network, 18 edges, reachable airports, direct routes and Lahore–Islamabad routes.
2. **Fewest Legs and Lowest Fare** – Removed selected flights and checked the remaining routes using BFS and fare calculations.
3. **Connecting Flights Only** – Removed the direct flight and verified that BFS found a connecting route.
4. **Four-Leg Route Verification** – Tested routes with different numbers of legs and fares.
5. **No-Route and Invalid Airport Verification** – Tested unavailable routes and an airport not present in the graph.
6. **Clear Flight and Restart Verification** – Verified that a cleared flight disappeared from the graph after restarting but remained in the BST.
7. **Flight Cancellation and Deletion** – Verified that deleted flights were removed from the BST, heap and graph.
8. **Flight Registration Verification** – Tested duplicate registration, invalid Flight IDs and registration of a previously cleared flight.

## File Structure

```text
Flight-Management-System/
│
├── main.cpp
├── flights.txt
├── priority_flights.txt
└── README.md
```

## Technologies Used

- **Programming Language:** C++
- **IDE / Compiler:** Any compatible C++ compiler
- **Libraries:** iostream, string, fstream
- **Concepts:** Object-Oriented Programming, Data Structures, Algorithms and File Handling

## How to Run

1. Clone or download this repository.
2. Open the project in a C++ IDE or terminal.
3. Make sure both data files (`flights.txt` and `priority_flights.txt`) are in the same working directory as the executable.
4. Compile the source code:

```bash
g++ main.cpp -o FlightManagement
```

5. Run the program:

```bash
./FlightManagement
```

On Windows:

```bash
FlightManagement.exe
```

## Important Design Decisions

- The BST acts as the master flight database.
- Removing a flight from the departure queue does not automatically delete it from the BST.
- The graph is generated using flights currently present in the departure queue.
- Deleting a flight from the BST also removes its corresponding heap entry and graph connection.
- The graph is rebuilt when relevant flight records change.
- Flight records and departure queue data are stored separately using text files.

## Learning Outcomes

This project demonstrates the practical implementation and integration of fundamental data structures and algorithms in a real-world-inspired airport management scenario.

It provides hands-on experience with tree operations, heap priority management, graph traversal, file handling, and modular C++ programming.

---

**Project:** Flight Management System  
**Course:** Data Structures and Algorithms (DSA)  
**Language:** C++
