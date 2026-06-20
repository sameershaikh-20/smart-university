#include "university_system.h"

// Sorting Demo - shows all 6 sorting algorithms working on real data
// each sort shows the top 3 results after sorting
void UniversitySystem::sortDemo() {
    cout << "\n--- SORTING DEMO ---\n\n";

    // 1. QuickSort on students by CGPA (descending)
    auto a = allStudents;
    quickSort(a, 0, a.size() - 1);
    cout << "1. QuickSort (by CGPA):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << a[i]->name << " - " << fixed
             << setprecision(2) << a[i]->cgpa << "\n";

    // 2. MergeSort on students by name (alphabetical)
    a = allStudents;
    mergeSort(a, 0, a.size() - 1);
    cout << "2. MergeSort (by Name):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << a[i]->name << "\n";

    // 3. HeapSort on students by semester
    a = allStudents;
    heapSort(a);
    cout << "3. HeapSort (by Semester):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << a[i]->name << " - Sem " << a[i]->semester << "\n";

    // 4. BubbleSort on students by attendance
    a = allStudents;
    bubbleSort(a);
    cout << "4. BubbleSort (by Attendance):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << a[i]->name << " - " << a[i]->attendance << "%\n";

    // 5. SelectionSort on courses by credits
    auto b = allCourses;
    selectionSort(b);
    cout << "5. SelectionSort (by Credits):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << b[i]->name << " - " << b[i]->credits << " cr\n";

    // 6. InsertionSort on courses by enrolled count
    b = allCourses;
    insertionSort(b);
    cout << "6. InsertionSort (by Enrolled):\n";
    for (int i = 0; i < 3; i++)
        cout << "  " << b[i]->name << " - " << b[i]->enrolled << " enrolled\n";

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
