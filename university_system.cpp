#include "university_system.h"

// Constructor - runs automatically when program starts
// creates all courses, students, and sets up relationships
UniversitySystem::UniversitySystem() : nextStudentID(1001), nextCourseID(2001) {

    // --- create graph for course dependencies ---
    // 50 vertices is enough for all courses
    graph = new Graph(50);

    // --- create 12 courses ---
    // each course has: name, instructor, credits, max capacity, schedule
    addCourse("Data Structures",           "Dr. Sharma", 4, 60, "Mon/Wed 10-11:30");
    addCourse("Algorithms",                "Dr. Patel",  4, 55, "Tue/Thu 10-11:30");
    addCourse("Calculus I",                "Dr. Verma",  3, 80, "Mon/Wed/Fri 9-10");
    addCourse("Linear Algebra",            "Dr. Gupta",  3, 75, "Tue/Thu 1-2:30");
    addCourse("Physics I",                 "Dr. Reddy",  4, 70, "Mon/Wed 2-3:30");
    addCourse("Programming Fundamentals",  "Dr. Joshi",  4, 65, "Tue/Thu 9-10:30");
    addCourse("Database Systems",          "Dr. Nair",   3, 50, "Wed/Fri 11-12:30");
    addCourse("Computer Networks",         "Dr. Desai",  3, 45, "Mon/Wed 3-4:30");
    addCourse("Operating Systems",         "Dr. Iyer",   3, 50, "Tue/Thu 2-3:30");
    addCourse("Software Engineering",      "Dr. Menon",  3, 55, "Fri 9-12");
    addCourse("Artificial Intelligence",   "Dr. Chopra", 4, 40, "Mon/Wed 11-12:30");
    addCourse("Machine Learning",          "Dr. Malhotra",4, 35, "Tue/Thu 11-12:30");

    // --- set up prerequisite relationships ---
    // edges in the graph: from prerequisite to dependent course
    // index mapping: 0=DS, 1=Algo, 2=Calc, 3=LinAlg, 4=Physics,
    //                5=ProgFund, 6=DB, 7=Net, 8=OS, 9=SE, 10=AI, 11=ML
    graph->addEdge(5, 0);   // ProgFund -> Data Structures
    graph->addEdge(0, 1);   // DS -> Algorithms
    graph->addEdge(2, 3);   // Calculus -> Linear Algebra
    graph->addEdge(5, 6);   // ProgFund -> Database Systems
    graph->addEdge(0, 6);   // DS -> Database Systems
    graph->addEdge(1, 9);   // Algorithms -> Software Engg
    graph->addEdge(0, 10);  // DS -> AI
    graph->addEdge(10, 11); // AI -> Machine Learning
    graph->addEdge(1, 8);   // Algorithms -> Operating Systems
    graph->addEdge(0, 7);   // DS -> Computer Networks
    graph->addEdge(5, 2);   // ProgFund -> Calculus (just for demo)

    // --- create 55 students with random names ---
    string firstNames[] = {
        "Aarav","Aditi","Aisha","Akash","Amit","Ananya","Arjun","Avni",
        "Chirag","Deepa","Deepak","Divya","Gaurav","Geeta","Harish","Isha",
        "Karan","Kavita","Lakshmi","Manish","Maya","Naveen","Neha","Nikhil",
        "Nita","Pooja","Prakash","Priya","Rahul","Rajesh","Rakesh","Rani",
        "Rohit","Sakshi","Sameer","Sandeep","Sanjay","Sapna","Sarita","Seema",
        "Shiva","Shreya","Sneha","Sonia","Suman","Sunil","Tanvi","Uday",
        "Uma","Varun","Vijay","Vikram","Vishal","Yash","Zara"
    };
    string lastNames[] = {
        "Patel","Kumar","Singh","Sharma","Gupta","Reddy","Joshi","Verma",
        "Mehta","Nair","Das","Chopra","Malhotra","Saxena","Rao","Desai",
        "Iyer","Menon","Chaudhary","Agarwal","Bhatt","Tripathi","Mishra",
        "Pandey","Dubey"
    };
    string departments[] = {
        "CS","EE","Math","Physics","Mech","Civil","Electronics","Biotech",
        "Chem","Econ"
    };

    srand(time(0)); // randomize based on current time
    int studentIDs[55];

    for (int i = 0; i < 55; i++) {
        // generate name: firstname[looped] + random lastname
        string fullName = firstNames[i % 28] + " " + lastNames[rand() % 25];
        string dept = departments[rand() % 10];
        int sem = 1 + rand() % 4; // semester 1 to 4
        studentIDs[i] = addStudent(fullName, dept, sem);
    }

    // --- enroll each student in 2-4 random courses ---
    int courseIDs[] = {2001,2002,2003,2004,2005,2006,2007,2008,2009,2010,2011,2012};

    for (int i = 0; i < 55; i++) {
        int numCourses = 2 + rand() % 3; // 2, 3, or 4 courses
        for (int j = 0; j < numCourses; j++) {
            enroll(studentIDs[i], courseIDs[rand() % 12]);
        }
    }
    // process all queued enrollments from initialization
    processQueue();

    // --- assign random attendance and grades ---
    for (auto s : allStudents) {
        s->attendance = 60 + rand() % 41; // 60% to 100%

        double total = 0;
        for (int i = 0; i < (int)s->courseIds.size(); i++) {
            int grade = 50 + rand() % 51; // 50 to 100 marks
            s->grades.push_back(grade);
            total += grade;
        }

        // calculate CGPA: marks/25 gives approx GPA, then cap at 4.0
        if (!s->courseIds.empty()) {
            double avgMarks = total / s->courseIds.size();
            s->cgpa = min(4.0, round((avgMarks / 25.0 + 0.5) * 100) / 100.0);
        }
    }
}

// Destructor - clean up memory when program ends
UniversitySystem::~UniversitySystem() {
    delete graph;
    for (auto s : allStudents) delete s;
    for (auto c : allCourses) delete c;
}
