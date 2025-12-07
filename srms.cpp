#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

const int MAX_SEMS = 8;             // Maximum semesters
const int SUBJECTS_PER_SEM = 2;     // UPDATED: Maximum subjects = 2

struct Subject {
    string name;
    int internalMarks{};
    int externalMarks{};
    int totalMarks{};
    int gradePoint{};
};

struct Semester {
    bool hasData{false};
    Subject subjects[SUBJECTS_PER_SEM];
    double sgpa{0.0};
};

class Student {
public:
    string rollNo;
    string name;
    string email;
    string phone;
    string address;
    string course;
    int admissionYear{};
    int currentSemester{};

    Semester sems[MAX_SEMS];

    void registerStudent();
    void updateBasicDetails();
    void enterMarksForSemester();
    void displayBasicInfo() const;
    void displayFullReport();

private:
    int getGradePointFromTotal(int total) const;
    void calculateSGPA(int semIndex);
    double calculateCGPA();
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void Student::registerStudent() {
    cout << "\n===== NEW STUDENT REGISTRATION =====\n";

    cout << "Enter Roll Number: ";
    clearInputBuffer();
    getline(cin, rollNo);

    cout << "Enter Name           : ";
    getline(cin, name);

    cout << "Enter College Email  : ";
    getline(cin, email);

    cout << "Enter Contact Number : ";
    getline(cin, phone);

    cout << "Enter Home Address   : ";
    getline(cin, address);

    cout << "Enter Course (e.g., B.Tech CSE): ";
    getline(cin, course);

    cout << "Enter Admission Year : ";
    cin >> admissionYear;

    cout << "Enter Current Semester (1-" << MAX_SEMS << "): ";
    cin >> currentSemester;

    cout << "\nStudent registered successfully!\n";
}

void Student::updateBasicDetails() {
    int choice;
    do {
        cout << "\n--- Update Basic Details for Roll No: " << rollNo << " ---\n";
        cout << "1. Name\n2. Email\n3. Contact Number\n4. Address\n5. Course\n6. Admission Year\n7. Current Semester\n0. Back\n";
        cout << "Enter your choice: ";
        cin >> choice;

        clearInputBuffer();

        switch (choice) {
            case 1: cout << "Enter new name: "; getline(cin, name); break;
            case 2: cout << "Enter new email: "; getline(cin, email); break;
            case 3: cout << "Enter new contact number: "; getline(cin, phone); break;
            case 4: cout << "Enter new address: "; getline(cin, address); break;
            case 5: cout << "Enter new course: "; getline(cin, course); break;
            case 6: cout << "Enter new admission year: "; cin >> admissionYear; break;
            case 7: cout << "Enter new current semester: "; cin >> currentSemester; break;
            case 0: cout << "Returning...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

int Student::getGradePointFromTotal(int total) const {
    if (total >= 90) return 10;
    else if (total >= 80) return 9;
    else if (total >= 70) return 8;
    else if (total >= 60) return 7;
    else if (total >= 50) return 6;
    else return 0;
}

void Student::calculateSGPA(int semIndex) {
    Semester &s = sems[semIndex];
    int totalCredits = 0, sum = 0;
    const int creditsPerSubject = 3;

    for (int i = 0; i < SUBJECTS_PER_SEM; i++) {
        totalCredits += creditsPerSubject;
        sum += s.subjects[i].gradePoint * creditsPerSubject;
    }

    s.sgpa = (totalCredits > 0) ? (double)sum / totalCredits : 0.0;
}

double Student::calculateCGPA() {
    double sum = 0;
    int count = 0;

    for (int i = 0; i < MAX_SEMS; i++) {
        if (sems[i].hasData) {
            sum += sems[i].sgpa;
            count++;
        }
    }

    return (count == 0 ? 0.0 : sum / count);
}

void Student::enterMarksForSemester() {
    int semNumber;
    cout << "\nEnter semester number (1-" << MAX_SEMS << "): ";
    cin >> semNumber;

    if (semNumber < 1 || semNumber > MAX_SEMS) {
        cout << "Invalid semester!\n";
        return;
    }

    int idx = semNumber - 1;
    clearInputBuffer();
    Semester &s = sems[idx];

    cout << "\n--- Entering Marks for Semester " << semNumber << " ---\n";

    for (int i = 0; i < SUBJECTS_PER_SEM; i++) {
        cout << "\nSubject " << (i + 1) << ":\n";

        cout << "Enter subject name: ";
        getline(cin, s.subjects[i].name);

        cout << "Enter internal marks: ";
        cin >> s.subjects[i].internalMarks;

        cout << "Enter external marks: ";
        cin >> s.subjects[i].externalMarks;

        clearInputBuffer();

        s.subjects[i].totalMarks = s.subjects[i].internalMarks + s.subjects[i].externalMarks;
        s.subjects[i].gradePoint = getGradePointFromTotal(s.subjects[i].totalMarks);
    }

    s.hasData = true;
    calculateSGPA(idx);

    cout << fixed << setprecision(2);
    cout << "\nSGPA for Semester " << semNumber << ": " << s.sgpa << endl;
    cout << "Updated CGPA: " << calculateCGPA() << endl;
}

void Student::displayBasicInfo() const {
    cout << "Roll No        : " << rollNo << '\n';
    cout << "Name           : " << name << '\n';
    cout << "Email          : " << email << '\n';
    cout << "Contact        : " << phone << '\n';
    cout << "Address        : " << address << '\n';
    cout << "Course         : " << course << '\n';
    cout << "Admission Year : " << admissionYear << '\n';
    cout << "Current Sem    : " << currentSemester << '\n';
}

void Student::displayFullReport() {
    cout << "\n=========== STUDENT FULL REPORT ===========\n";
    displayBasicInfo();
    cout << "-------------------------------------------\n";

    for (int i = 0; i < MAX_SEMS; i++) {
        if (sems[i].hasData) {
            cout << "\nSemester " << (i + 1) << ":\n";
            cout << "-----------------------------------\n";

            for (int j = 0; j < SUBJECTS_PER_SEM; j++) {
                Subject &sub = sems[i].subjects[j];
                cout << "Subject " << (j + 1) << ": " << sub.name << "\n";
                cout << "  Internal Marks : " << sub.internalMarks << "\n";
                cout << "  External Marks : " << sub.externalMarks << "\n";
                cout << "  Total Marks    : " << sub.totalMarks << "\n";
                cout << "  Grade Point    : " << sub.gradePoint << "\n";
            }

            cout << "SGPA: " << sems[i].sgpa << "\n";
        }
    }

    cout << "\nOverall CGPA: " << calculateCGPA() << "\n";
    cout << "===========================================\n";
}

int findStudentIndexByRoll(const vector<Student> &students, const string &roll) {
    for (size_t i = 0; i < students.size(); i++)
        if (students[i].rollNo == roll) return i;
    return -1;
}

void printMainMenu() {
    cout << "\n======= STUDENT REGISTRATION & MANAGEMENT PORTAL =======\n";
    cout << "1. Register New Student\n2. Update Student Basic Details\n3. Enter/Update Marks\n4. View Full Report\n5. List All Students\n6. Delete Student\n0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<Student> students;
    int choice;

    while (true) {
        printMainMenu();
        cin >> choice;

        if (!cin) {
            clearInputBuffer();
            cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 0: cout << "Exiting...\n"; return 0;

            case 1: {
                Student s;
                s.registerStudent();
                students.push_back(s);
                break;
            }

            case 2: {
                clearInputBuffer();
                string roll;
                cout << "Enter roll number: ";
                getline(cin, roll);

                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) cout << "Student not found.\n";
                else students[idx].updateBasicDetails();
                break;
            }

            case 3: {
                clearInputBuffer();
                string roll;
                cout << "Enter roll number: ";
                getline(cin, roll);

                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) cout << "Student not found.\n";
                else students[idx].enterMarksForSemester();
                break;
            }

            case 4: {
                clearInputBuffer();
                string roll;
                cout << "Enter roll number: ";
                getline(cin, roll);

                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) cout << "Student not found.\n";
                else students[idx].displayFullReport();
                break;
            }

            case 5: {
                if (students.empty()) cout << "No students registered.\n";
                else {
                    for (size_t i = 0; i < students.size(); i++)
                        students[i].displayBasicInfo();
                }
                break;
            }

            case 6: {
                clearInputBuffer();
                string roll;
                cout << "Enter roll number to delete: ";
                getline(cin, roll);

                int idx = findStudentIndexByRoll(students, roll);
                if (idx == -1) cout << "Student not found.\n";
                else {
                    students.erase(students.begin() + idx);
                    cout << "Deleted successfully.\n";
                }
                break;
            }

            default:
                cout << "Invalid choice.\n";
        }
    }
}
