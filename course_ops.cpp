#include "university_system.h"

// add a new course - assigns next available ID
int UniversitySystem::addCourse(string name, string instructor, int credits,
                                 int capacity, string schedule) {
    int id = nextCourseID++;

    Course* c = new Course();
    c->id = id;
    c->name = name;
    c->instructor = instructor;
    c->credits = credits;
    c->capacity = capacity;
    c->enrolled = 0;
    c->schedule = schedule;

    // store in list and BST
    allCourses.push_back(c);
    courseDB.insert(c);

    return id;
}

// Course Menu - all course-related operations
void UniversitySystem::courseMenu() {
    int choice;
    do {
        cout << "\n--- COURSES ---\n"
             << "1.Add  2.View(Credits-SelectionSort)  3.View(Enroll-InsertionSort)\n"
             << "4.Search(BST)  5.Search(Linear)  6.Deps  7.Back\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 7; break; }

        if (choice == 1) {
            // add a new course
            string name, instructor, schedule;
            int credits, capacity;
            cout << "Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Instructor: ";
            getline(cin, instructor);
            cout << "Credits: ";
            cin >> credits;
            cout << "Capacity: ";
            cin >> capacity;
            cout << "Schedule: ";
            cin.ignore();
            getline(cin, schedule);
            cout << "Added ID: " << addCourse(name, instructor, credits, capacity, schedule) << "\n";

        } else if (choice == 2) {
            // view courses sorted by credits using SelectionSort
            auto arr = allCourses;
            selectionSort(arr);
            cout << "\n  [SelectionSort by Credits - O(n^2)]\n";
            cout << "  " << setw(6) << "ID" << setw(26) << "Name"
                 << setw(14) << "Instructor" << setw(4) << "Cr" << "Enr\n";
            cout << string(55, '-') << "\n";
            for (auto c : arr)
                cout << "  " << setw(6) << c->id << setw(26) << c->name
                     << setw(14) << c->instructor << setw(4) << c->credits
                     << c->enrolled << "\n";

        } else if (choice == 3) {
            // view courses sorted by enrolled count using InsertionSort
            auto arr = allCourses;
            insertionSort(arr);
            cout << "\n  [InsertionSort by Enrolled - O(n^2)]\n";
            cout << "  " << setw(6) << "ID" << setw(26) << "Name"
                 << setw(14) << "Instructor" << setw(4) << "Cr" << "Enr\n";
            cout << string(55, '-') << "\n";
            for (auto c : arr)
                cout << "  " << setw(6) << c->id << setw(26) << c->name
                     << setw(14) << c->instructor << setw(4) << c->credits
                     << c->enrolled << "\n";

        } else if (choice == 4 || choice == 5) {
            // search course by ID (BST for option 4, Linear for option 5)
            int id;
            cout << "ID: ";
            cin >> id;

            Course* c = nullptr;
            if (choice == 4) {
                // BST search - O(log n)
                c = courseDB.search(id);
            } else {
                // Linear search - O(n)
                int idx = linearSearch(allCourses, id);
                if (idx != -1)
                    c = allCourses[idx];
            }

            if (c) {
                cout << "\n  ID:" << c->id
                     << "  Name:" << c->name
                     << "  Instructor:" << c->instructor
                     << "  Credits:" << c->credits
                     << "  Enrolled:" << c->enrolled << "/" << c->capacity
                     << "  Schedule:" << c->schedule << "\n";
            } else {
                cout << "Not found.\n";
            }

        } else if (choice == 6) {
            showDeps();
        }
    } while (choice != 7);
}

// Dependency Analysis - uses Graph algorithms
void UniversitySystem::showDeps() {
    cout << "\n--- DEPENDENCY ANALYSIS ---\n";
    cout << "Index: 0=DS,1=Algo,2=Calc,3=LinAlg,4=Physics,5=ProgFund,\n";
    cout << "       6=DB,7=Net,8=OS,9=SE,10=AI,11=ML\n\n";

    // 1. Topological Sort - gives the order to take courses
    // prerequisites come before their dependents
    auto topo = graph->topologicalSort();
    cout << "1. Topological Sort (dependency order):\n  ";
    int num = 1;
    for (int i = 0; i < (int)topo.size(); i++) {
        if (topo[i] >= (int)allCourses.size()) continue;
        cout << "(" << num++ << ") " << allCourses[topo[i]]->name << "  ";
    }
    cout << "\n\n";

    // 2. BFS from Programming Fundamentals
    // shows all courses reachable from ProgFund level by level
    auto bfsResult = graph->bfs(5);
    cout << "2. BFS from Programming Fundamentals:\n  ";
    for (int i = 0; i < (int)bfsResult.size() && i < (int)allCourses.size(); i++) {
        if (bfsResult[i])
            cout << allCourses[i]->name << " -> ";
    }
    cout << "END\n\n";

    // 3. DFS from Programming Fundamentals
    // shows all courses reachable from ProgFund (depth first)
    auto dfsResult = graph->dfs(5);
    cout << "3. DFS from Programming Fundamentals:\n  ";
    for (int i = 0; i < (int)dfsResult.size() && i < (int)allCourses.size(); i++) {
        if (dfsResult[i])
            cout << allCourses[i]->name << " -> ";
    }
    cout << "END\n\n";

    // 4. Dijkstra's shortest path from Programming Fundamentals
    // shows minimum number of steps to reach each course
    auto dist = graph->dijkstra(5);
    cout << "4. Dijkstra from Programming Fundamentals:\n";
    for (int i = 0; i < (int)dist.size() && i < (int)allCourses.size(); i++) {
        if (dist[i] != INT_MAX && i != 5)
            cout << "  " << allCourses[5]->name << " -> "
                 << allCourses[i]->name << " : " << dist[i] << " step(s)\n";
    }
    cout << "\n";
}
