# Community Food Bank Management System

A C++ console program that manages donated food batches in a community food bank. It was built to practice four data structures: linked list, binary search tree, queue and stack.

## What it does

- Donors add batches of food with a quantity and an expiry date.
- Households take a batch. The batch closest to expiry is given first.
- If no batch is available, the household joins a waiting list and is served automatically when a new batch is donated.
- Batches can be searched by ID, updated or deleted.
- The program keeps a record of taken batches and of the last distribution.

## How the data structures are used

| Structure | File | Purpose |
|---|---|---|
| Linked list | `LinkedList.h` | Stores all batches, sorted by expiry date |
| Binary search tree | `BST.h` | Stores the IDs of batches that were taken |
| Queue | `Queue.h` | Waiting list of households (first in, first out) |
| Stack | `Stack.h` | History of distributions, last one on top |

`main.cpp` contains the menu and connects the four parts together.

## Build and run

Requires a C++20 compiler (for example g++ 10 or newer).

```
g++ -std=c++20 main.cpp -o community_food_bank
./community_food_bank
```

On Windows the executable is `community_food_bank.exe`.

With CMake:

```
cmake -S . -B build
cmake --build build
```

## Menu

| Option | Action |
|---|---|
| 1 | Donate a batch |
| 2 | Take a batch |
| 3 | Search a batch by ID, then update the taker's name, update family members, or delete it |
| 4 | View all batches |
| 5 | Show the number of taken batches |
| 6 | Show IDs of taken batches (sorted order or tree order) |
| 7 | Show the last distribution |
| 8 | Show batch IDs in expiry order |
| 9 | Show the waiting list |
| 0 | Exit |

## Rules

- Batch IDs start at 1 and increase by one for each donation.
- Taking a batch reduces its quantity by the number of family members.
- The waiting list and the distribution history each hold up to 100 entries.

## Project files

```
main.cpp         menu and program logic
LinkedList.h     batch list and input helpers
BST.h            binary search tree
Queue.h          waiting list queue
Stack.h          distribution history
CMakeLists.txt   build file
```

## Code Diagram

<img width="3104" height="2000" alt="moamen-ai-community-food-bank-diagram" src="https://github.com/user-attachments/assets/b08dc695-828d-43a1-bbc9-661b67f6e43c" />


## Known limitations

- Dates are not checked for leap years or for being in the past, and the minimum year is fixed at 2026.
- If a family is larger than the batch quantity, the printed distributed quantity is wrong.
- After 100 distributions the history stack is full and new ones are not recorded.
- The header files define variables and functions directly, so they can only be included from one `.cpp` file.

## Tests

Tests are in `test_food_bank.cpp` (unit and integration) and `test_e2e.sh` (end to end). Run everything with:

```
./run_tests.sh
```
