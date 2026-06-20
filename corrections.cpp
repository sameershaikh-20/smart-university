#include "university_system.h"

// Corrections Menu - Stack (LIFO) demo
// useful for undo functionality - last correction can be undone first
void UniversitySystem::corrMenu() {
    int choice;
    do {
        cout << "\n--- CORRECTIONS (Stack - LIFO) ---\n"
             << "1.Add Record  2.View History  3.Undo Last  4.Back\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 4; break; }

        if (choice == 1) {
            // add a new correction record (push to stack)
            int id;
            string field, oldVal, newVal;
            cout << "Student ID: ";
            cin >> id;
            cout << "Field changed: ";
            cin.ignore();
            getline(cin, field);
            cout << "Old value: ";
            getline(cin, oldVal);
            cout << "New value: ";
            getline(cin, newVal);
            corrections.push(FixRecord(id, field, oldVal, newVal));
            cout << "Recorded.\n";

        } else if (choice == 2) {
            // view all corrections (from newest to oldest)
            if (corrections.isEmpty()) {
                cout << "No corrections recorded yet.\n";
                continue;
            }

            // we need a temp stack to restore items after viewing
            Stack<FixRecord> tempStack;
            while (!corrections.isEmpty()) {
                FixRecord r = corrections.pop();
                cout << "  " << r.studentId << " | "
                     << r.field << " | "
                     << r.oldValue << " -> " << r.newValue
                     << " | " << r.timestamp << "\n";
                tempStack.push(r);
            }
            // restore items back to original stack
            while (!tempStack.isEmpty())
                corrections.push(tempStack.pop());

        } else if (choice == 3) {
            // undo the most recent correction (pop from stack)
            if (!corrections.isEmpty()) {
                FixRecord r = corrections.pop();
                cout << "Undone: Student " << r.studentId
                     << " - " << r.field << "\n";
            } else {
                cout << "Nothing to undo.\n";
            }
        }
    } while (choice != 4);
}
