#include "university_system.h"

// Dashboard - main screen shown when program starts
// shows summary of all data and DSA statistics
void UniversitySystem::showDashboard() {
    cout << "\n" << string(70, '=') << "\n"
         << "    SMART UNIVERSITY - ITM Skills University\n"
         << string(70, '=');

    // summary stats
    cout << "\n  Students: " << allStudents.size()
         << "  Courses: " << allCourses.size()
         << "  Queue: " << regQueue.size()
         << "  Corrections: " << corrections.size();

    // DSA performance stats
    cout << "\n  [DSA Stats] AVL Rotations: " << studentDB.rotations()
         << "  Hash Collisions: " << studentHash.getCollisions()
         << "  Load Factor: " << fixed << setprecision(2)
         << studentHash.loadFactor() << "\n\n";

    // Top 5 students by CGPA using QuickSort
    auto arr = allStudents;
    quickSort(arr, 0, arr.size() - 1);
    cout << "  [TOP 5 CGPA - QuickSort]\n"
         << "  " << left << setw(6) << "ID" << setw(20) << "Name"
         << setw(12) << "Dept" << "CGPA\n"
         << "  " << string(48, '-') << "\n";
    for (int i = 0; i < min(5, (int)arr.size()); i++)
        cout << "  " << setw(6) << arr[i]->id << setw(20) << arr[i]->name
             << setw(12) << arr[i]->department << fixed << setprecision(2)
             << arr[i]->cgpa << "\n";

    // Top 5 by attendance using BubbleSort
    arr = allStudents;
    bubbleSort(arr);
    cout << "\n  [TOP 5 ATTENDANCE - BubbleSort]\n"
         << "  " << setw(6) << "ID" << setw(20) << "Name" << "%\n"
         << "  " << string(30, '-') << "\n";
    for (int i = 0; i < min(5, (int)arr.size()); i++)
        cout << "  " << setw(6) << arr[i]->id
             << setw(20) << arr[i]->name
             << arr[i]->attendance << "%\n";

    // Course enrollment summary
    cout << "\n  [COURSES]\n"
         << "  " << setw(6) << "ID" << setw(26) << "Name"
         << setw(8) << "Enr" << "Cap\n"
         << "  " << string(45, '-') << "\n";
    for (auto c : allCourses)
        cout << "  " << setw(6) << c->id << setw(26) << c->name
             << setw(8) << c->enrolled << c->capacity << "\n";
    cout << "\n";
}
