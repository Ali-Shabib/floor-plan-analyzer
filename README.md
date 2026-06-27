# Floor Plan Analyzer 🏢

## Overview
This project is a C-based analysis tool designed to parse 2D grid representations of building floor plans. It dynamically identifies, traces, and categorizes distinct spatial areas (e.g., Offices, Labs, Hallways, Storage Rooms) based on spatial logic and door configurations. 

## Technical Features
* **Recursive Pathfinding:** Utilizes recursive algorithms (similar to Depth-First Search) to trace room boundaries and calculate exact square footage without relying on static or secondary array allocations.
* **Dynamic Memory Management:** Extensively uses `malloc` and `free` to construct and manage linked lists of rooms and door structures, ensuring zero memory leaks.
* **Automated Categorization:** Implements logic to classify rooms automatically based on their calculated capacity and the number of connected doors.

## Skills Demonstrated
C Programming, Recursion, Dynamic Memory Allocation, Linked Lists, Struct Management, Algorithm Optimization.
