# Car Rental Management System

A command-line fleet management application written in C. I developed this project for CIS*2520 (Data Structures) at the University of Guelph to apply linked lists, dynamic memory management, sorting algorithms, and persistent file storage to a practical rental workflow.

## Features

- Manage vehicles across three singly linked lists: available, rented, and in repair.
- Prioritize available vehicles by mileage and rented vehicles by expected return date using stable bubble sort.
- Register vehicles, process rentals and returns, and transfer vehicles between fleet states.
- Calculate rental charges automatically: $80 for the first 200 km, plus $0.15 per additional kilometre.
- Validate plate numbers, duplicate registrations, mileage, and return dates.
- Save fleet records to local text files and restore them on startup.
- Release dynamically allocated list nodes on shutdown.

## Technology

C99, Clang, Make, standard C libraries, singly linked lists, pointer-to-pointer manipulation, and file I/O.

## Getting started

Install Clang and Make, then run the following in a compatible terminal (Linux, macOS, or WSL):

```sh
git clone https://github.com/mshayan150-creator/Car-Rental-Management-System.git
cd Car-Rental-Management-System
make
./a1rental
```

Use `make clean` to remove compiled files.

## Project structure

| File | Purpose |
| --- | --- |
| `a1.c` | Menu, transaction handlers, and input validation |
| `a1.h` | Vehicle structure, constants, and function declarations |
| `a1_functions.c` | Linked list operations, sorting, billing, and persistence |
| `Makefile` | Compilation and cleanup |

Fleet data is stored in `available.txt`, `rented.txt`, and `repair.txt` when the application exits normally.

## Engineering considerations

The implementation uses stable bubble sort (O(n²) worst-case time) and linear linked-list searches. Future improvements could include sorted insertion, transferring existing nodes without reallocating them, stronger validation of persisted records, and automated tests.

## Author

Muhammad Shayan — Computer Science, University of Guelph.

Originally developed as an academic project in Fall 2026.
