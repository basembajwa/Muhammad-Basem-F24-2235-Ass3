# DSA Assignment 3 — Airport Check-in Counter Management System

**Course:** Data Structures and Algorithms (Post-Midterm Practical Assignment)  
**Assignment:** ASSIGNMENT 3  
**Department:** Department of Information Technology, University of Haripur  

| Field | Details |
| :--- | :--- |
| **Student Name** | Basem Masood |
| **Roll Number** | F24-2235 |
| **Section** | A |
| **Submission Date** | 18 December 2026 |
| **Language** | C++ (no STL data structure containers or built-in sort/search) |
| **Assigned System** | Airport Check-in Counter (`U = 5`) |
| **GitHub Repository** | https://github.com/basembajwa/Muhammad-Basem-F24-2235-Ass3 |

---

## Project Description

A menu-driven C++ console application simulating an **Airport Check-in Counter Management System** (`U = 5`). All data structures, sorting routines, and searching algorithms are implemented manually using structs, classes, pointers, dynamic memory allocation, and arrays—only `<iostream>`, `<string>`, and `<ctime>` are included (no `std::queue`, `std::deque`, `std::priority_queue`, `std::list`, `std::map`, `std::set`, `std::unordered_map`, or built-in sort/search functions).

On every launch, `displayBanner()` automatically retrieves and displays the current system date and time from the computer clock along with the mandatory identification header:

- `DATA STRUCTURES AND ALGORITHMS`
- `ASSIGNMENT 3`
- Student Name, Roll Number, Live System Date, and Live System Time

---

## Personalized Parameters (`F24-2235`)

| Parameter | Formula / Rule | Value |
| :--- | :--- | :--- |
| **RR** | Last two digits of `F24-2235` | `35` |
| **T** | Tens digit of `RR` | `3` |
| **U** | Units digit of `RR` | `5` (Airport Check-in Counter) |
| **N** | `8 + (RR mod 5)` | `8` records (`3501`–`3508`) |
| **Priority** | `((k * (U + 2) + T) mod 3) + 1` | `1` = Highest, `2` = Medium, `3` = Normal |
| **VIP Record ID** | `RR` joined with `99` | `3599` (Priority `1`) |
| **Existing SearchID** | `RR` followed by two-digit `((RR mod N) + 1)` | `3504` |
| **MissingID** | `RR` followed by `00` | `3500` |

### Generated Passenger Records

| k | Record ID | Passenger Name | Flight | Destination | Details | Priority |
| :-: | :-: | :--- | :-: | :--- | :--- | :-: |
| 1 | `3501` | Basem Masood | PK-785 | London (LHR) | Business, 28 kg | 2 (Medium) |
| 2 | `3502` | Ali Raza | PK-301 | Karachi (KHI) | Economy, 20 kg | 3 (Normal) |
| 3 | `3503` | Ayesha Khan | EK-615 | Dubai (DXB) | First / Urgent, 35 kg | 1 (Highest) |
| 4 | `3504` | Usman Tariq | QR-633 | Doha (DOH) | Business, 25 kg | 2 (Medium) |
| 5 | `3505` | Fatima Zahra | PK-233 | Sharjah (SHJ) | Economy, 18 kg | 3 (Normal) |
| 6 | `3506` | Hamza Siddiqui | TK-711 | Istanbul (IST) | First / Diplomatic, 40 kg | 1 (Highest) |
| 7 | `3507` | Sana Malik | PK-709 | Manchester (MAN) | Business, 30 kg | 2 (Medium) |
| 8 | `3508` | Bilal Ahmed | SV-723 | Jeddah (JED) | Economy, 22 kg | 3 (Normal) |
| VIP | `3599` | Tariq Mehmood (VIP) | EY-234 | Abu Dhabi (AUH) | VIP First Class, 45 kg | 1 (Highest) |

---

## Implemented Data Structures & Operations

1. **Part 1 — Queue (Singly Linked List, FIFO | `PassengerQueue`)**
   - Operations: `enqueue()`, `dequeue()`, `front()`, `rear()`, `isEmpty()`, `display()`
   - Enqueues all `8` records in arrival order, dequeues the first `3` records one by one (reporting front, rear, and queue size after each), drains the remaining records to size `0`, and demonstrates underflow handling when dequeuing from an empty queue.

2. **Part 2 — Priority Queue (Sorted Singly Linked List | `PriorityQueue`)**
   - Operations: `enqueue()`, `dequeue()`, `isEmpty()`, `display()`
   - Maintains nodes in ascending priority order (`1` before `2` before `3`) and uses `<=` during insertion traversal so equal-priority passengers preserve FIFO arrival order.
   - Displays the list after every insertion (Insertion #4 matches the hand-drawn diagram state: `3503(P1) -> 3501(P2) -> 3504(P2) -> 3502(P3) -> NULL`) and serves all records in order:  
     `3503(P1) -> 3506(P1) -> 3501(P2) -> 3504(P2) -> 3507(P2) -> 3502(P3) -> 3505(P3) -> 3508(P3)`

3. **Part 3 — Deque (Doubly Linked List | `PassengerDeque`)**
   - Operations: `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `display()`
   - Inserts all `8` original records at the rear, inserts VIP `3599` at the front, removes `3508` from the rear, and demonstrates insertions/deletions at both ends (`deleteFront`, `insertFront(3598)`, `insertRear(3508)`, `deleteRear`, `deleteFront`).

4. **Part 4 — Searching (Unsorted & Sorted Arrays)**
   - **Linear Search:** Searches for existing ID `3504` (found at index `3`, `4` comparisons) and missing ID `3500` (not found, `8` comparisons).
   - **Bubble Sort:** Manually sorts the array ascending by Record ID (`0` swaps with early-exit optimization).
   - **Binary Search:** Traces `low`, `mid`, and `high` at every iteration for `3504` (found at index `3`, `1` comparison) and `3500` (not found, `3` comparisons).

---

## Repository Structure

```text
Muhammad-Basem-F24-2235-Ass3/
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
├── Screenshots/
│   ├── Part0_Banner_and_Dataset/
│   │   └── 01_banner_and_dataset.png
│   ├── Part1_Queue/
│   │   └── 02_part1_queue.png
│   ├── Part2_Priority_Queue/
│   │   ├── 03_part2_priority_queue_inserts.png
│   │   └── 04_part2_priority_queue_serve.png
│   ├── Part3_Deque/
│   │   └── 05_part3_deque.png
│   └── Part4_Searching/
│       └── 06_part4_searching.png
└── Report/
    └── Assignment3_Report.pdf
```

---

## Compilation & Running Instructions

Requires a C++11 or newer compiler (such as `g++` via MinGW/GCC).

```bash
# Clone the repository
git clone [https://github.com/basembajwa/Muhammad-Basem-F24-2235-Ass3.git](https://github.com/basembajwa/Muhammad-Basem-F24-2235-Ass3.git)
cd Muhammad-Basem-F24-2235-Ass3

# Compile
g++ -std=c++17 -Wall -Wextra Source_Code/Assignment3.cpp -o Assignment3

# Run (Linux / macOS / Git Bash)
./Assignment3

# Run (Windows CMD / PowerShell)
Assignment3.exe
```

### Menu Navigation (Assignment Demo Flow)

| Menu Path | Practical Component |
| :--- | :--- |
| `1` | Display Personalized Parameters & Generated Records |
| `2` → `1` | Part 1: Singly Linked List FIFO Queue Demo |
| `3` → `1` | Part 2: Sorted Linked List Priority Queue Demo |
| `4` → `1` | Part 3: Doubly Linked List Deque Demo |
| `5` → `1` | Part 4: Linear Search, Bubble Sort & Binary Search Demo |
| `6` | Redisplay Identification Banner |
| `0` | Exit |

---

## Submission Notes

- **Screenshots:** Original, unedited, full-screen captures showing `Assignment3.cpp`, live terminal output with the startup banner, and the taskbar system date/time.
- **Printed Report:** Signed on every page in pen, including the hand-drawn 4-node priority queue diagram (`Report/Assignment3_Report.pdf`).
- **Commit History:** Pushed incrementally across meaningful commits covering setup, each data structure module, screenshots, and final report.
