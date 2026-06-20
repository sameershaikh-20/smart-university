#include "university_system.h"

// Fee Structure - shows course fees, per-credit rate, and per-student billing
void UniversitySystem::showStrategy() {
    const double PER_CREDIT_FEE = 15000.0;  // fee per credit in INR

    cout << "\n" << string(60, '=') << "\n"
         << "  FEE STRUCTURE - ITM Skills University\n"
         << string(60, '=') << "\n\n";

    cout << "  Per-Credit Fee: " << fixed << setprecision(0) << PER_CREDIT_FEE << " INR\n";
    cout << "  Semester Fee = Credits x " << PER_CREDIT_FEE << " INR\n\n";

    // course fee table
    cout << "  " << setw(6) << "ID" << setw(26) << "Course"
         << setw(8) << "Cr" << setw(12) << "Fee (INR)" << "\n";
    cout << "  " << string(52, '-') << "\n";

    double totalFeeAll = 0;
    int totalCreditsAll = 0;
    for (auto c : allCourses) {
        double fee = c->credits * PER_CREDIT_FEE;
        totalFeeAll += fee;
        totalCreditsAll += c->credits;
        cout << "  " << setw(6) << c->id << setw(26) << c->name
             << setw(8) << c->credits << setw(12) << fixed << setprecision(0) << fee << "\n";
    }

    cout << "  " << string(52, '-') << "\n";
    cout << "  " << setw(32) << ("Total (" + to_string(allCourses.size()) + " courses)")
         << setw(8) << totalCreditsAll
         << setw(12) << totalFeeAll << "\n\n";

    // student billing summary
    cout << "  " << string(52, '=') << "\n";
    cout << "  STUDENT BILLING (enrolled courses)\n";
    cout << "  " << string(52, '=') << "\n\n";

    cout << "  " << setw(6) << "ID" << setw(20) << "Name"
         << setw(6) << "Enr" << setw(12) << "Total Fee" << "\n";
    cout << "  " << string(44, '-') << "\n";

    for (auto s : allStudents) {
        double totalFee = 0;
        int totalCr = 0;
        for (int cid : s->courseIds) {
            int idx = linearSearch(allCourses, cid);
            if (idx != -1) {
                totalCr += allCourses[idx]->credits;
                totalFee += allCourses[idx]->credits * PER_CREDIT_FEE;
            }
        }
        cout << "  " << setw(6) << s->id << setw(20) << s->name
             << setw(6) << totalCr << setw(12) << fixed << setprecision(0) << totalFee << "\n";
    }

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
