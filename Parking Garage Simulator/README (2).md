# Parking Garage Simulator

**Course:** CS212 – Data Structures  
**Project:** Parking Garage Simulator  
**Language:** C++  
**Source file:** `ParkingGarageSimulator.cpp`

## Overview

Parking Garage Simulator is a console-based C++ application for managing parking places, vehicle entry and exit, waiting vehicles, vehicle lookup, and exit history.

At startup, the user enters the initial number of parking places. The program creates places numbered from 1 to that number and then displays a menu for the available operations.

## Main Features

- Add a new parking place.
- Register a vehicle using its plate number.
- Park a vehicle in the first available place.
- Add a vehicle to the waiting queue when the garage is full.
- Automatically process waiting vehicles when a place becomes available.
- Register vehicle exits.
- Search for a vehicle by plate number.
- Display free and occupied parking places.
- Display the latest exit record.
- Display all exit records, newest first.
- Display parked vehicles in ascending plate order using BST inorder traversal.

## Data Structures

| Data Structure | Implementation | Purpose |
|---|---|---|
| Stack | Dynamic array `s_exit`, with `top` | Stores exit records using LIFO order. |
| Queue | Dynamic array `waitinglist`, with `first` and `last` | Stores waiting vehicles using FIFO order. |
| Singly Linked List | `Parking_node` nodes connected by `next`, starting at `head` | Stores parking-place number, occupancy state, and plate. |
| Binary Search Tree | `Tnode` nodes connected by `left` and `right`, starting at `root` | Indexes parked vehicles by plate for search, insertion, deletion, and ordered traversal. |

## Menu Options

1. Add new parking place
2. Enter new vehicle (park or wait)
3. Exit vehicle
4. Search for vehicle by plate
5. Show free and occupied places
6. Show last exit operation
7. Show all exit operations
8. Show parked vehicles by plate
0. Exit

## Important Functions

Function names below match the submitted source code.

### Stack
- `history_empty`
- `history_full`
- `push`
- `pop`
- `peek`
- `s_size`
- `show_history`

### Queue
- `waitinglist_empty`
- `waitinglist_full`
- `waitinglist_size`
- `enqueue`
- `dequeue`
- `queuepeek`
- `containwaiting_plat`
- `show_waitinglist`

### Linked List
- `hasparked`
- `add_place`
- `find_first_freeplace`
- `take_place`
- `freeing_place`
- `places_count`
- `freeplaces_count`
- `show_places`
- `delete_allplaces`

### Binary Search Tree
- `add_newnode`
- `add_vehicl`
- `search_node`
- `search_vehicl`
- `mini_num`
- `remove_node`
- `remove_vehicl`
- `show_vehcles`
- `remove_tree`
- `show_parkedvehicles`

### General / Application
- `normal_plat`
- `read_line`
- `read_int`
- `park_vehical`
- `parked_waitingvehicles`
- `new_vehicl`
- `exit_vehicl`
- `search_vehiclbyplat`
- `addparkigplace`
- `show_lastexit`
- `show_menu`
- `main`

## Build and Run

Compile with a C++ compiler that supports C++11 or later:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic ParkingGarageSimulator.cpp -o parking_garage
```

Run:

```bash
./parking_garage
```

On Windows with MinGW:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic ParkingGarageSimulator.cpp -o parking_garage.exe
parking_garage.exe
```

## Input Notes

- The initial number of parking places must be greater than zero.
- Vehicle plate input is converted to uppercase by `normal_plat`.
- Empty plate input is rejected.
- A plate already parked or already waiting is rejected.
- Parking-place numbers must be positive and unique.
- `read_int` handles non-integer input by clearing the input state and asking again.

## Complexity Overview

- Stack operations (`push`, `pop`, `peek`): O(1).
- Queue `enqueue`: O(1); `dequeue`: O(q) because remaining entries are shifted.
- Linked-list searches and traversal: O(p), where p is the number of parking places.
- BST operations: O(h) average, O(n) worst case if the tree becomes unbalanced.
- BST inorder traversal: O(n).

## Known Implementation Limits

- `sqsize` is set to the initial number of parking places and is used to allocate both `s_exit` and `waitinglist`.
- Adding a parking place later with `addparkigplace` does not resize these arrays. Therefore, the stack and queue capacities remain equal to the initial capacity.
- `show_waitinglist` is implemented but is not currently connected to a menu option.
- `pop` is implemented, but the current exit-history display retains records and reads the newest one with `peek`.
- There is no separate sorting function. `show_vehcles` uses BST inorder traversal to display plate numbers in ascending order.

## Testing

Use the report's Testing section to record actual results. Add screenshots captured from real program runs. Do not label expected results as actual results until the tests have been executed.

## Team / Submission

Fill in the team names, university IDs, practical section, and submission date in the report. Team members should be from the same registered practical section if required by the project instructions.

Place the source code, report, README, genuine screenshots, and any required supporting files in the shared repository or OneDrive folder. Verify that the shared link opens without requesting access. Each student should submit their own `.txt` file containing the shared link through their own eLearning account.

Acknowledge AI-assisted content according to the university's academic integrity policy. Confirm project-topic approval with the course instructor before final registration or submission.
