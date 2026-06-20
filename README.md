# Smart University - Academic & Student Management System

A console-based university management system built in C++ that uses real data structures and algorithms to manage students, courses, registrations, exams, and more.

I originally started this as a coursework project, but it ended up becoming something I actually found interesting — seeing how things like AVL trees and graph algorithms solve real problems instead of just existing in a textbook.

---

## What It Does

The system manages 55 students and 12 courses with features like:

- **Student Management** — add, search (by 3 different methods), remove, view sorted by CGPA/name/semester
- **Course Management** — add, search (BST or linear), view dependencies between courses
- **Registration** — queue-based enrollment that checks prerequisites and course capacity
- **Corrections** — stack-based undo system for admin corrections (LIFO)
- **Exam Scheduling** — full timetable, personal timetable per student, conflict detection
- **Sorting Demo** — see 6 different sorting algorithms working on actual data
- **Dashboard** — real-time stats showing AVL rotations, hash collisions, load factor

---

## Tech Stack

- **Language:** C++17
- **Build:** `g++` (no external libraries, no CMake, just plain compilation)
- **Platform:** Works on Windows, Linux, macOS

---

## How to Build and Run

```bash
# Clone the repo
git clone https://github.com/sameershaikh-20/smart-university.git
cd smart-university

# Compile
g++ -o university_system *.cpp

# Run
./university_system
```

That's it. No dependencies, no package managers, no build systems to figure out.

---

## Project Structure

```
SmartUniversity/
├── main.cpp                # Entry point
├── university_system.h     # Main class declaration
├── university_system.cpp   # Constructor - creates all data
├── structures.h            # Student, Course, FixRecord, RegRequest structs
├── hashtable.h             # Hash table with linear probing
├── bst.h                   # Binary search tree for courses
├── avltree.h               # Self-balancing AVL tree for students
├── stack_queue.h           # Stack and Queue templates
├── graph.h                 # Graph with BFS, DFS, Dijkstra, Topological Sort
├── sort_search.h           # Sort/search function declarations
├── sort_search.cpp         # All sorting and searching implementations
├── student_ops.cpp         # Student menu operations
├── course_ops.cpp          # Course menu + dependency analysis
├── registration.cpp        # Queue-based enrollment
├── corrections.cpp         # Stack-based undo system
├── dashboard.cpp           # Main dashboard display
├── exams.cpp               # Exam scheduling and conflict detection
├── sort_demo.cpp           # Sorting algorithm demonstrations
├── pricing.cpp             # System benefits and complexity summary
└── main_loop.cpp           # Main menu loop
```

---

## Data Structures Used

I wanted to implement as many DSA concepts as possible in a single system rather than making separate demos for each. Here's what's used and where:

### Sorting (6 algorithms)

| Algorithm | Complexity | Used For |
|-----------|-----------|----------|
| QuickSort | O(n log n) avg | Ranking students by CGPA |
| MergeSort | O(n log n) | Sorting students by name |
| HeapSort | O(n log n) | Sorting by semester |
| BubbleSort | O(n²) | Sorting by attendance |
| SelectionSort | O(n²) | Sorting courses by credits |
| InsertionSort | O(n²) | Sorting courses by enrollment |

### Searching (5 methods)

| Method | Complexity | Used For |
|--------|-----------|----------|
| Binary Search | O(log n) | Student search (sorted array) |
| Linear Search | O(n) | Course search |
| Hash Table | O(1) avg | Fast student lookup |
| AVL Tree | O(log n) | Balanced student search |
| BST | O(log n) avg | Course search |

### Other Structures

| Structure | Purpose |
|-----------|---------|
| **Stack** | Corrections/undo — last correction undone first (LIFO) |
| **Queue** | Registration — first come, first served enrollment (FIFO) |
| **Graph** | Course prerequisites — topological sort, BFS, DFS, Dijkstra |
| **AVL Tree** | Student storage with self-balancing rotations |
| **Hash Table** | O(1) student lookup with collision tracking |

---

## How the Graph Works

I set up a prerequisite graph where edges represent "this course must be taken before that course." For example:

```
Programming Fundamentals → Data Structures → Algorithms → Software Engineering
                         → Database Systems
                         → Calculus → Linear Algebra
Data Structures → AI → Machine Learning
Data Structures → Computer Networks
```

The system uses this for:
- **Topological Sort** — shows the correct order to take courses
- **BFS** — finds all courses reachable from a starting point (level by level)
- **DFS** — same but goes deep into one path first
- **Dijkstra** — finds shortest path (minimum steps between courses)

---

## Dashboard Stats

Every time the main menu appears, the dashboard shows:

- Total students, courses, pending registrations, corrections count
- AVL tree rotation count (shows how much balancing happened)
- Hash table collision count and load factor
- Top 5 students by CGPA (QuickSort)
- Top 5 by attendance (BubbleSort)
- Course enrollment summary

---

## Exam Features

The exam system was one of the more interesting parts to build:

- **Full Schedule** — all 12 exams placed in time slots (2 courses per slot to avoid conflicts)
- **Personal Timetable** — enter a student ID, see only their exams
- **Conflict Detection** — checks every student for overlapping exams and reports them

---

## Pricing Strategy

This section explains how the system benefits a university:

1. **Resource Allocation** — Hash Table and AVL Tree for fast lookups
2. **Course Scheduling** — Graph algorithms find optimal course ordering
3. **Administrative Efficiency** — Dashboard + sorting for quick insights
4. **Registration Conflicts** — Queue ensures fair, orderly enrollment
5. **Student Experience** — Multiple search methods, sorted views, exam access

---

## What I Learned

- **AVL Trees are finicky** — the rotation logic took longer than expected to get right, especially the 4 imbalance cases (LL, RR, LR, RL)
- **Graph algorithms click when you see them work** — topological sort actually gives a valid course order, Dijkstra actually finds shortest paths
- **Hash tables are fast but have tradeoffs** — load factor matters, collisions add up
- **Separating files properly matters** — went from one 478-line file to 20 files, and it was way easier to debug and modify
- **cin/cout edge cases** — learned about buffer issues with mixed `cin >>` and `getline`, and what happens when input runs out

---

## License

This project is for educational purposes. Feel free to use it as reference for your own coursework.

---

Built with curiosity and a lot of debugging.
