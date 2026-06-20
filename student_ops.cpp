#include "university_system.h"

// add a new student - assigns next available ID
int UniversitySystem::addStudent(string name, string dept, int semester) {
    int id = nextStudentID++;

    Student* st = new Student();
    st->id = id;
    st->name = name;
    st->department = dept;
    st->semester = semester;
    st->attendance = 0;
    st->cgpa = 0;

    // store in all 3 data structures
    allStudents.push_back(st);  // simple list
    studentDB.insert(st);       // AVL tree
    studentHash.insert(id, st); // hash table

    return id;
}

// print details of a single student
void UniversitySystem::printStudent(Student* s) {
    cout << "\n  ID: " << s->id
         << "  Name: " << s->name
         << "  Dept: " << s->department
         << "  Sem: " << s->semester;
    cout << "\n  CGPA: " << s->cgpa
         << "  Attendance: " << s->attendance << "%\n  Courses: ";

    // show all courses this student is enrolled in
    for (int i = 0; i < (int)s->courseIds.size(); i++) {
        int idx = linearSearch(allCourses, s->courseIds[i]);
        if (idx != -1) {
            cout << allCourses[idx]->name;
            if (s->grades[i] > 0)
                cout << " (" << s->grades[i] << "%)";
            cout << "; ";
        }
    }
    cout << "\n";
}

// Student Menu - all student-related operations
void UniversitySystem::studentMenu() {
    int choice;
    do {
        cout << "\n--- STUDENTS ---\n"
             << "1.Add  2.View(CGPA-QuickSort)  3.View(Name-MergeSort)\n"
             << "4.View(Sem-HeapSort)  5.Search(Binary)  6.Search(Hash)\n"
             << "7.Search(AVL)  8.Remove  9.Back\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 9; break; }

        if (choice == 1) {
            // add a new student
            string name, dept;
            int sem;
            cout << "Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Dept: ";
            getline(cin, dept);
            cout << "Sem: ";
            cin >> sem;
            cout << "Added ID: " << addStudent(name, dept, sem) << "\n";

        } else if (choice == 2) {
            // view all students sorted by CGPA (descending) using QuickSort
            auto arr = allStudents;
            quickSort(arr, 0, arr.size() - 1);
            cout << "\n  [QuickSort by CGPA - O(n log n)]\n";
            cout << left << setw(6) << "ID" << setw(20) << "Name"
                 << setw(12) << "Dept" << setw(4) << "Sem" << "CGPA\n";
            cout << string(48, '-') << "\n";
            for (auto s : arr)
                cout << "  " << setw(6) << s->id << setw(20) << s->name
                     << setw(12) << s->department << setw(4) << s->semester
                     << fixed << setprecision(2) << s->cgpa << "\n";

        } else if (choice == 3) {
            // view all students sorted by name using MergeSort
            auto arr = allStudents;
            mergeSort(arr, 0, arr.size() - 1);
            cout << "\n  [MergeSort by Name - O(n log n)]\n";
            cout << left << setw(6) << "ID" << setw(20) << "Name"
                 << setw(12) << "Dept" << setw(4) << "Sem" << "CGPA\n";
            cout << string(48, '-') << "\n";
            for (auto s : arr)
                cout << "  " << setw(6) << s->id << setw(20) << s->name
                     << setw(12) << s->department << setw(4) << s->semester
                     << fixed << setprecision(2) << s->cgpa << "\n";

        } else if (choice == 4) {
            // view all students sorted by semester using HeapSort
            auto arr = allStudents;
            heapSort(arr);
            cout << "\n  [HeapSort by Semester - O(n log n)]\n";
            cout << left << setw(6) << "ID" << setw(20) << "Name"
                 << setw(12) << "Dept" << setw(4) << "Sem" << "CGPA\n";
            cout << string(48, '-') << "\n";
            for (auto s : arr)
                cout << "  " << setw(6) << s->id << setw(20) << s->name
                     << setw(12) << s->department << setw(4) << s->semester
                     << fixed << setprecision(2) << s->cgpa << "\n";

        } else if (choice == 5) {
            // search by ID using Binary Search (requires sorted array)
            auto arr = allStudents;
            // sort by ID first (binary search needs sorted data)
            sort(arr.begin(), arr.end(),
                 [](Student* a, Student* b) { return a->id < b->id; });
            int id;
            cout << "ID: ";
            cin >> id;
            int idx = binarySearch(arr, id);
            if (idx != -1)
                printStudent(arr[idx]);
            else
                cout << "Not found.\n";

        } else if (choice == 6) {
            // search by ID using Hash Table - O(1) average
            int id;
            cout << "ID: ";
            cin >> id;
            Student* s = studentHash.search(id);
            if (s)
                printStudent(s);
            else
                cout << "Not found.\n";

        } else if (choice == 7) {
            // search by ID using AVL Tree - O(log n)
            int id;
            cout << "ID: ";
            cin >> id;
            Student* s = studentDB.search(id);
            if (s)
                printStudent(s);
            else
                cout << "Not found.\n";

        } else if (choice == 8) {
            // remove a student by ID
            int id;
            cout << "ID: ";
            cin >> id;

            auto it = find_if(allStudents.begin(), allStudents.end(),
                [id](Student* s) { return s->id == id; });

            if (it != allStudents.end()) {
                studentDB.remove(id);    // remove from AVL tree
                studentHash.remove(id);  // remove from hash table
                delete *it;              // free memory
                allStudents.erase(it);   // remove from list
                cout << "Removed.\n";
            } else {
                cout << "Not found.\n";
            }
        }
    } while (choice != 9);
}
