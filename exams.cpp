#include "university_system.h"

// Exam Schedule with conflict detection and personal timetable
void UniversitySystem::showExams() {
    int choice;
    do {
        cout << "\n--- EXAMINATION SYSTEM ---\n"
             << "1.Full Schedule  2.My Timetable (by Student ID)\n"
             << "3.Check Conflicts  4.Back\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 4; break; }

        if (choice == 1) {
            // show all exams with proper time slots
            showFullSchedule();

        } else if (choice == 2) {
            // show only exams for a specific student's enrolled courses
            int sid;
            cout << "Student ID: ";
            cin >> sid;
            showStudentTimetable(sid);

        } else if (choice == 3) {
            // check if any two exams happen at the same date+time
            checkConflicts();
        }
    } while (choice != 4);
}

// shows the complete exam schedule for all courses
void UniversitySystem::showFullSchedule() {
    // time slots for exams (each date has 2 slots: morning and afternoon)
    string dates[] = {
        "Dec 10", "Dec 11", "Dec 12", "Dec 13",
        "Dec 14", "Dec 15", "Dec 16", "Dec 17",
        "Dec 18", "Dec 19", "Dec 20", "Dec 21"
    };
    string times[] = {
        "9:00-12:00", "2:00-5:00",   // Dec 10
        "9:00-12:00", "2:00-5:00",   // Dec 11
        "9:00-12:00", "2:00-5:00",   // Dec 12
        "9:00-12:00", "2:00-5:00"    // Dec 13
    };

    cout << "\n--- FULL EXAM SCHEDULE ---\n\n";
    cout << setw(6) << "ID" << setw(22) << "Course"
         << setw(12) << "Date" << setw(14) << "Time" << "Duration\n";
    cout << string(62, '-') << "\n";

    // assign exams to time slots (2 courses per slot to avoid conflicts)
    for (int i = 0; i < (int)allCourses.size(); i++) {
        int slot = i / 2;  // 2 courses share each time slot
        if (slot >= 8) slot = slot % 8;  // wrap around if more than 16 courses

        string date = dates[slot];
        string time = times[slot];
        int credits = allCourses[i]->credits;
        string duration = (credits >= 4) ? "3 hours" : "2 hours";

        cout << setw(6) << allCourses[i]->id
             << setw(22) << allCourses[i]->name
             << setw(12) << date
             << setw(14) << time
             << duration << "\n";
    }
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// shows exam timetable for a specific student (only their enrolled courses)
void UniversitySystem::showStudentTimetable(int studentId) {
    Student* s = studentHash.search(studentId);
    if (s == nullptr) {
        cout << "Student not found.\n";
        return;
    }

    if (s->courseIds.empty()) {
        cout << "No courses enrolled - no exams scheduled.\n";
        return;
    }

    // same schedule as full view
    string dates[] = {
        "Dec 10", "Dec 11", "Dec 12", "Dec 13",
        "Dec 14", "Dec 15", "Dec 16", "Dec 17",
        "Dec 18", "Dec 19", "Dec 20", "Dec 21"
    };
    string times[] = {
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00"
    };

    cout << "\n--- EXAM TIMETABLE for " << s->name << " (ID: " << s->id << ") ---\n\n";
    cout << setw(22) << "Course" << setw(12) << "Date"
         << setw(14) << "Time" << "Duration\n";
    cout << string(55, '-') << "\n";

    int examCount = 0;
    for (int courseId : s->courseIds) {
        int idx = linearSearch(allCourses, courseId);
        if (idx == -1) continue;

        Course* c = allCourses[idx];
        int globalIdx = idx;
        int slot = globalIdx / 2;
        if (slot >= 8) slot = slot % 8;

        int credits = c->credits;
        string duration = (credits >= 4) ? "3 hours" : "2 hours";

        cout << setw(22) << c->name
             << setw(12) << dates[slot]
             << setw(14) << times[slot]
             << duration << "\n";
        examCount++;
    }

    cout << "\nTotal exams: " << examCount << "\n";
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// checks if any student has two exams at the same date+time
void UniversitySystem::checkConflicts() {
    string dates[] = {
        "Dec 10", "Dec 11", "Dec 12", "Dec 13",
        "Dec 14", "Dec 15", "Dec 16", "Dec 17",
        "Dec 18", "Dec 19", "Dec 20", "Dec 21"
    };
    string times[] = {
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00",
        "9:00-12:00", "2:00-5:00"
    };

    cout << "\n--- CONFLICT CHECK ---\n\n";

    int conflictCount = 0;

    // check each student for overlapping exams
    for (auto s : allStudents) {
        // for each pair of courses this student is enrolled in
        for (int i = 0; i < (int)s->courseIds.size(); i++) {
            for (int j = i + 1; j < (int)s->courseIds.size(); j++) {
                int idx1 = linearSearch(allCourses, s->courseIds[i]);
                int idx2 = linearSearch(allCourses, s->courseIds[j]);
                if (idx1 == -1 || idx2 == -1) continue;

                int slot1 = idx1 / 2;
                int slot2 = idx2 / 2;
                if (slot1 >= 8) slot1 %= 8;
                if (slot2 >= 8) slot2 %= 8;

                // same date and time = conflict
                if (dates[slot1] == dates[slot2] && times[slot1] == times[slot2]) {
                    cout << "  CONFLICT: " << s->name << " (ID:" << s->id << ")\n"
                         << "    " << allCourses[idx1]->name << " and "
                         << allCourses[idx2]->name
                         << " both on " << dates[slot1] << " " << times[slot1] << "\n";
                    conflictCount++;
                }
            }
        }
    }

    if (conflictCount == 0)
        cout << "  No conflicts found! All students have non-overlapping exams.\n";
    else
        cout << "\n  Total conflicts: " << conflictCount << "\n";

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
