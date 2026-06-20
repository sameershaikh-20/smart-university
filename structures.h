#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// Student - stores all info about a student
// we use this everywhere so keeping it simple
struct Student {
    int id;
    int semester;       // which sem they are in (1 to 8)
    int attendance;     // percentage 0-100
    string name;
    string department;  // CS, EE, Math, etc.
    vector<int> courseIds;  // IDs of courses they enrolled in
    vector<int> grades;     // marks for each course
    double cgpa;            // their CGPA out of 4.0
};

// Course - details about each subject offered
struct Course {
    int id;
    int credits;        // 3 or 4 credits per course
    int capacity;       // max seats
    int enrolled;       // how many students currently enrolled
    string name;
    string instructor;
    string schedule;    // like "Mon/Wed 10-11:30"
    vector<int> prerequisites;  // course IDs needed before taking this
};

// FixRecord - used by the corrections (stack) feature
// stores what change was made and when
struct FixRecord {
    int studentId;
    string field;       // which field was changed (Name, Dept, etc.)
    string oldValue;
    string newValue;
    string timestamp;   // auto records current time

    FixRecord() : studentId(0) {}

    FixRecord(int id, string f, string o, string n)
        : studentId(id), field(f), oldValue(o), newValue(n) {
        time_t t = time(0);
        timestamp = ctime(&t);
        if (!timestamp.empty())
            timestamp.pop_back(); // remove extra newline from ctime
    }
};

// RegRequest - a registration request waiting in queue
// when student tries to enroll, it goes in queue first (FIFO)
struct RegRequest {
    int studentId;
    int courseId;
    string status;  // "pending" by default

    RegRequest() : studentId(0), courseId(0), status("pending") {}

    RegRequest(int s, int c) : studentId(s), courseId(c), status("pending") {}
};

#endif
