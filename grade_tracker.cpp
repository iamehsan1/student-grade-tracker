#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

struct Subject {
    string name;
    float marks;
    float totalMarks;
};

struct Student {
    string name;
    int rollNo;
    int subjectCount;
    Subject subjects[10];
};

float calculateGPA(Student& s) {
    float total = 0, obtained = 0;
    for (int i = 0; i < s.subjectCount; i++) {
        obtained += s.subjects[i].marks;
        total += s.subjects[i].totalMarks;
    }
    if (total == 0) return 0;
    float percentage = (obtained / total) * 100;
    if (percentage >= 90) return 4.0;
    else if (percentage >= 80) return 3.5;
    else if (percentage >= 70) return 3.0;
    else if (percentage >= 60) return 2.5;
    else if (percentage >= 50) return 2.0;
    else return 0.0;
}

string getGrade(float marks, float total) {
    float pct = (marks / total) * 100;
    if (pct >= 90) return "A+";
    else if (pct >= 80) return "A";
    else if (pct >= 70) return "B";
    else if (pct >= 60) return "C";
    else if (pct >= 50) return "D";
    else return "F";
}

bool isPassing(float marks, float total) {
    return (marks / total) * 100 >= 50;
}

void addStudent() {
    Student s;
    cout << "\n--- Add New Student ---\n";
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, s.name);
    cout << "Enter roll number: ";
    cin >> s.rollNo;
    cout << "How many subjects (max 10): ";
    cin >> s.subjectCount;
    if (s.subjectCount > 10) s.subjectCount = 10;

    cin.ignore();
    for (int i = 0; i < s.subjectCount; i++) {
        cout << "\nSubject " << i + 1 << " name: ";
        getline(cin, s.subjects[i].name);
        cout << "Marks obtained: ";
        cin >> s.subjects[i].marks;
        cout << "Total marks: ";
        cin >> s.subjects[i].totalMarks;
        cin.ignore();
    }

    ofstream file("students.txt", ios::app);
    file << s.rollNo << "\n" << s.name << "\n" << s.subjectCount << "\n";
    for (int i = 0; i < s.subjectCount; i++) {
        file << s.subjects[i].name << "\n"
             << s.subjects[i].marks << "\n"
             << s.subjects[i].totalMarks << "\n";
    }
    file.close();
    cout << "\n✓ Student saved successfully!\n";
}

void displayReport(Student& s) {
    cout << "\n========================================\n";
    cout << "         STUDENT GRADE REPORT\n";
    cout << "========================================\n";
    cout << "Name     : " << s.name << "\n";
    cout << "Roll No  : " << s.rollNo << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(20) << "Subject"
         << setw(10) << "Marks"
         << setw(10) << "Grade"
         << setw(10) << "Status" << "\n";
    cout << "----------------------------------------\n";

    bool allPass = true;
    for (int i = 0; i < s.subjectCount; i++) {
        string status = isPassing(s.subjects[i].marks, s.subjects[i].totalMarks) ? "PASS" : "FAIL";
        if (status == "FAIL") allPass = false;
        cout << left << setw(20) << s.subjects[i].name
             << setw(10) << (to_string((int)s.subjects[i].marks) + "/" + to_string((int)s.subjects[i].totalMarks))
             << setw(10) << getGrade(s.subjects[i].marks, s.subjects[i].totalMarks)
             << setw(10) << status << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "GPA      : " << fixed << setprecision(2) << calculateGPA(s) << " / 4.00\n";
    cout << "Result   : " << (allPass ? "PROMOTED ✓" : "FAILED ✗") << "\n";
    cout << "========================================\n";
}

void viewAllStudents() {
    ifstream file("students.txt");
    if (!file) { cout << "\nNo records found.\n"; return; }

    Student s;
    int count = 0;
    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.subjectCount;
        file.ignore();
        for (int i = 0; i < s.subjectCount; i++) {
            getline(file, s.subjects[i].name);
            file >> s.subjects[i].marks >> s.subjects[i].totalMarks;
            file.ignore();
        }
        displayReport(s);
        count++;
    }
    file.close();
    if (count == 0) cout << "\nNo records found.\n";
}

void searchStudent() {
    int roll;
    cout << "\nEnter roll number to search: ";
    cin >> roll;

    ifstream file("students.txt");
    if (!file) { cout << "\nNo records found.\n"; return; }

    Student s;
    bool found = false;
    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.subjectCount;
        file.ignore();
        for (int i = 0; i < s.subjectCount; i++) {
            getline(file, s.subjects[i].name);
            file >> s.subjects[i].marks >> s.subjects[i].totalMarks;
            file.ignore();
        }
        if (s.rollNo == roll) {
            displayReport(s);
            found = true;
            break;
        }
    }
    file.close();
    if (!found) cout << "\nStudent with roll no " << roll << " not found.\n";
}

int main() {
    int choice;
    cout << "========================================\n";
    cout << "      STUDENT GRADE TRACKER v1.0\n";
    cout << "       Developed by Muhammad Ehsan\n";
    cout << "========================================\n";

    do {
        cout << "\n--- MAIN MENU ---\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student by Roll No\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
