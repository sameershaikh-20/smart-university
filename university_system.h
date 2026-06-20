#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include <vector>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <algorithm>
#include "structures.h"
#include "hashtable.h"
#include "bst.h"
#include "avltree.h"
#include "stack_queue.h"
#include "graph.h"
#include "sort_search.h"
using namespace std;

// UniversitySystem - the main class that brings everything together
// it manages:
//   - students (add, search, remove, sort)
//   - courses (add, search, view)
//   - registration using Queue (FIFO)
//   - corrections using Stack (LIFO)
//   - course dependencies using Graph
//   - sorting demos with 6 different algorithms
class UniversitySystem {
private:
    // Data structures we use to store data
    AVLTree studentDB;          // students stored in AVL tree (self-balancing)
    BST courseDB;               // courses stored in BST
    HashTable studentHash;      // same students also in hash table for fast O(1) search
    vector<Student*> allStudents;  // simple list of all students
    vector<Course*> allCourses;    // simple list of all courses
    Stack<FixRecord> corrections;  // stack for undo feature
    Queue<RegRequest> regQueue;    // queue for registration requests
    Graph* graph;                  // graph for course dependencies
    int nextStudentID;             // auto-incrementing student ID (starts at 1001)
    int nextCourseID;              // auto-incrementing course ID (starts at 2001)

    // helper functions used internally
    int addCourse(string name, string instructor, int credits, int capacity, string schedule);
    int addStudent(string name, string dept, int semester);
    bool enroll(int studentId, int courseId);
    void processQueue();
    void printStudent(Student* s);

public:
    UniversitySystem();   // constructor - creates all data
    ~UniversitySystem();  // destructor - cleans up memory

    // menu functions
    void showDashboard();   // main screen with stats
    void studentMenu();     // student operations
    void courseMenu();      // course operations
    void showDeps();        // dependency analysis (graph)
    void regMenu();         // registration (queue)
    void corrMenu();        // corrections (stack)
    void showExams();       // exam menu
    void showFullSchedule();                    // full exam table
    void showStudentTimetable(int studentId);   // personal timetable
    void checkConflicts();                      // detect exam clashes
    void sortDemo();        // sorting demo
    void showStrategy();    // pricing strategy
    void run();             // main loop
};

#endif
