# Disk Storage Simulator (C++)

A low-level hard disk drive (HDD) storage simulator built in **C++** using **Object-Oriented Programming (OOP)** to model how structured records from a CSV dataset are sized, stored, and read back across physical disk abstractions.

---

## Overview

Developed in 2024 for a Databases course, this project simulates how data is laid out across storage units while accounting for byte-level sizing by data type (such as `int`, `float`, `double`, `string`, and `bool`) and reading/writing records from a CSV input.

---

## Architecture & OOP Design

The simulation models disk hierarchy through dedicated C++ classes:

- **HDD / Disk:** Top-level container configured via constructor parameters for the number of platters, tracks, and sections/sectors.
- **Platter:** Represents each magnetic disk surface.
- **Track:** Concentric data path within a platter.
- **Section (Sector):** Granular storage unit where typed byte allocations are placed.

---

## Key Engineering Challenge: Cross-Track Data Chaining

When a record or data block exceeded the remaining capacity of a single track, storing it required tracking continuation across tracks. To preserve data integrity and accurate reconstruction during reads, the design incorporated a pointer/reference to the next track where the remaining data continues.

---

## Interface & Execution

- **Terminal / CLI:** All core operations (disk initialization, CSV ingestion, byte allocation, read/write, and chained-track traversal) are operated and verified through a command-line interface.
- *(Note: An experimental visual interface was also explored during development, with core validation focused on the CLI workflow.)*
