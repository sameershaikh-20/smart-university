#include "university_system.h"

// Enroll a student in a course
// instead of enrolling directly, we add the request to a Queue
// this demonstrates FIFO (First In, First Out) behavior
bool UniversitySystem::enroll(int studentId, int courseId) {
    // check if student exists
    Student* s = studentHash.search(studentId);
    if (s == nullptr) return false;

    // check if course exists
    int idx = linearSearch(allCourses, courseId);
    if (idx == -1) return false;

    Course* c = allCourses[idx];

    // check if course has space
    if (c->enrolled >= c->capacity) return false;

    // check if already enrolled in this course
    for (int cid : s->courseIds) {
        if (cid == courseId) return false;
    }

    // add to queue - request will be processed later
    regQueue.enqueue(RegRequest(studentId, courseId));
    return true;
}

// Process all pending registration requests in the queue
// checks prerequisites and capacity before enrolling
void UniversitySystem::processQueue() {
    while (!regQueue.isEmpty()) {
        RegRequest req = regQueue.dequeue();

        Student* s = studentHash.search(req.studentId);
        if (s == nullptr) continue;

        int idx = linearSearch(allCourses, req.courseId);
        if (idx == -1) continue;

        Course* c = allCourses[idx];

        // check if already enrolled in this course
        bool alreadyEnrolled = false;
        for (int enrolledId : s->courseIds) {
            if (enrolledId == req.courseId) {
                alreadyEnrolled = true;
                break;
            }
        }
        if (alreadyEnrolled) continue;

        // check prerequisites
        bool canEnroll = true;
        for (int prereqId : c->prerequisites) {
            bool found = false;
            for (int enrolledId : s->courseIds) {
                if (enrolledId == prereqId) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                canEnroll = false;
                break;
            }
        }

        // if prerequisites met and capacity available, enroll
        if (canEnroll && c->enrolled < c->capacity) {
            s->courseIds.push_back(req.courseId);
            s->grades.push_back(0); // grade starts at 0, updated later
            c->enrolled++;
        }
    }
}

// Registration Menu - Queue demo
void UniversitySystem::regMenu() {
    int choice;
    do {
        cout << "\n--- REGISTRATION (Queue - FIFO) ---\n"
             << "1.Enroll  2.Queue Size  3.Process Queue  4.Back\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) { cin.clear(); choice = 4; break; }

        if (choice == 1) {
            int sid, cid;
            cout << "Student ID: ";
            cin >> sid;
            cout << "Course ID: ";
            cin >> cid;
            if (enroll(sid, cid))
                cout << "Request added to queue.\n";
            else
                cout << "Failed (invalid ID / already enrolled / full).\n";

        } else if (choice == 2) {
            // show how many requests are waiting
            cout << "Pending requests in queue: " << regQueue.size() << "\n";

        } else if (choice == 3) {
            // process all queued requests
            processQueue();
            cout << "Queue processed.\n";
        }
    } while (choice != 4);
}
