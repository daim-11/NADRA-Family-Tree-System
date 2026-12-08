# NADRA Family Tree & Conflict Management System

A console-based C++ application that loads citizen records and incoming
relationship claims, explores family connections, and identifies
inconsistencies in family data. The project uses graph traversal and
validation techniques to examine parent-child relationships without
modifying the original CSV records.

> **Disclaimer:** This is an independent academic project for
> educational purposes. It is not developed, operated, or endorsed by
> NADRA or any government authority.

## Overview

The system works with two CSV datasets:

-   `citizen_records_1000.csv` --- existing citizen and family
    relationship records.
-   `incoming_relationship_claims.csv` --- incoming claims that may
    introduce changes or conflicts.

After loading the datasets, users can search for citizens, explore
family relationships, trace ancestors and descendants, view family
groups, traverse the parent-child graph, and generate a conflict report.

## Features

### Citizen record management

-   Loads up to 1,000 citizen records from `citizen_records_1000.csv`.
-   Searches for a citizen using their ID.
-   Displays a citizen's personal and family fields.

### Family relationship exploration

-   Displays a citizen's father, mother, spouse, children, and siblings.
-   Lists ancestors and descendants recursively.
-   Displays all records belonging to a specified family group.

### Graph representation and traversal

-   Builds a directed parent-to-child graph using an adjacency list.
-   Uses linked-list nodes to store graph edges.
-   Performs Breadth-First Search (BFS) to traverse descendants.
-   Uses Depth-First Search (DFS) to detect circular parent-child
    relationships.
-   Limits recursive ancestor and descendant exploration to a depth of
    20 and tracks visited citizens to avoid repeated traversal.

### Relationship conflict detection

The system checks original records and incoming claims for issues
including:

-   Duplicate citizen IDs.
-   Missing or unknown parent records.
-   A citizen recorded as their own parent.
-   Implausible parent-child age differences (based on the year portion
    of the date of birth).
-   Father or mother gender-role inconsistencies.
-   The same ID assigned as both parents.
-   Missing or inconsistent spouse relationships.
-   Duplicate identity claims.
-   Claims for unknown citizens.
-   Conflicting parent or spouse information.
-   Circular parent-child relationships in the graph.

### Conflict review

-   Displays a detailed conflict report.
-   Shows a summary of verified, rejected, and unresolved findings.
-   Allows a user to mark a finding as `VERIFIED`, `REJECTED`, or
    `UNRESOLVED`.
-   Keeps the original CSV records unchanged; validation outcomes are
    maintained in memory during the program session.

## Technologies and Concepts

-   **Language:** C++
-   **Standard libraries:** `iostream`, `fstream`, and `string`
-   **Data structures:** Structures, fixed-size arrays, linked lists,
    adjacency lists, and queues implemented with arrays
-   **Algorithms:** Linear search, BFS, recursive DFS, and cycle
    detection
-   **File handling:** CSV input using `ifstream`
-   **Programming concepts:** Functions, pointers, dynamic memory
    allocation, recursion, and structured data management

## Project Files

The program expects the following files in its working directory:

``` text
NADRA-Family-Tree-System/
├── main.cpp
├── citizen_records_1000.csv
├── incoming_relationship_claims.csv
└── README.md
```

The CSV datasets are input files required by the program. They are not
created automatically by the source code.

## CSV File Format

The program skips the first line of each CSV file as a header and
expects exactly nine comma-separated fields per data row.

### `citizen_records_1000.csv`

The fields must appear in this order:

  Position   Field
  ---------- ----------
  1          `id`
  2          `name`
  3          `gender`
  4          `dob`
  5          `city`
  6          `father`
  7          `mother`
  8          `spouse`
  9          `family`

### `incoming_relationship_claims.csv`

The fields must appear in this order:

  Position   Field
  ---------- -------------
  1          `claimID`
  2          `citizenID`
  3          `type`
  4          `father`
  5          `mother`
  6          `spouse`
  7          `name`
  8          `dob`
  9          `source`

Claim types recognized by the current implementation include:

-   `DUPLICATE_IDENTITY`
-   `PARENT_UPDATE`
-   `SPOUSE_UPDATE`

Use `NULL` or an empty field for unavailable relationship values. Keep
each row to nine fields. The current parser uses simple comma separation
and does not implement quoted CSV-field handling, so avoid commas inside
field values.

## Requirements

-   A C++ compiler that supports the code's features (for example,
    `g++`).
-   The source file `main.cpp`.
-   Both CSV input files in the program's working directory.

## How to Compile and Run

### Windows (g++)

Open a terminal in the project directory and run:

``` bash
g++ main.cpp -o main
main.exe
```

### Linux / macOS (g++)

``` bash
g++ main.cpp -o family_tree
./family_tree
```

Load the datasets by selecting **option 1** in the program menu before
using the other features.

## Main Menu

  Option   Operation
  -------- ------------------------------------------
  1        Load citizen records and incoming claims
  2        Search and display a citizen
  3        Explore family connections
  4        Display ancestors and descendants
  5        Display a family group
  6        Build the graph and run BFS traversal
  7        Detect relationship conflicts
  8        Display the conflict report
  9        Show the conflict summary
  10       Update a conflict validation outcome
  0        Exit

## Current Implementation Notes

-   The program stores up to 1,000 citizens, 100 incoming claims, and
    1,000 conflict findings in fixed-size arrays.
-   Citizen and claim data are loaded from CSV files; the application
    does not provide a feature to add or edit citizen records.
-   Conflict detection reports potential data issues for review. It does
    not automatically correct or approve relationship claims.
-   Conflict validation statuses are not saved back to a file and will
    be lost when the program exits.
-   The program's CSV parser expects simple comma-separated rows with
    exactly nine fields.

## Privacy and Test Data

Do not upload real CNIC numbers, addresses, phone numbers, dates of
birth, or other sensitive personal or family information to a public
repository. Use fictional or anonymized sample records, and only publish
datasets you have permission to share.

## Author

**Muhammad Daim Zahid**

-   GitHub: [@daim-11](https://github.com/daim-11)

------------------------------------------------------------------------

*Developed as an academic C++ project.*
