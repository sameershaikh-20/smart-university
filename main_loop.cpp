#include "university_system.h"

// Main loop - keeps showing dashboard and menu until user exits
void UniversitySystem::run() {
    int choice;

    do {
        // first show the dashboard with all stats
        showDashboard();

        // show main menu options
        cout << "=== MAIN MENU ===\n"
             << "1. Students  2. Courses  3. Registration (Queue)\n"
             << "4. Corrections (Stack)  5. Exams  6. Sorting Demo\n"
             << "7. Fee Structure  8. Exit\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 8; break; }

        // call the appropriate function based on user choice
        switch (choice) {
            case 1:
                studentMenu();
                break;
            case 2:
                courseMenu();
                break;
            case 3:
                regMenu();
                break;
            case 4:
                corrMenu();
                break;
            case 5:
                showExams();
                break;
            case 6:
                sortDemo();
                break;
            case 7:
                showStrategy();
                break;
            case 8:
                cout << "Exiting. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 8);
}
