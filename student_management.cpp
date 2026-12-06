// Student Management System - console-based, C++ (C++11 or later)
// Features: add, update, delete, display, search; data persisted in a text file.

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>
using namespace std;

const string FILE_NAME = "students.txt";

struct Student {
    int roll;
    string name;
    int age;
    string course;
    double marks;
};

// ---------- Input helpers ----------
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string &prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal && x <= maxVal) {
            clearInput();
            return x;
        }
        cout << "  Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
        clearInput();
    }
}

double readDouble(const string &prompt, double minVal, double maxVal) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minVal && x <= maxVal) {
            clearInput();
            return x;
        }
        cout << "  Invalid input. Enter a value between " << minVal << " and " << maxVal << ".\n";
        clearInput();
    }
}

string readLine(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        // reject empty and strip '|' since it is our file delimiter
        s.erase(remove(s.begin(), s.end(), '|'), s.end());
        if (!s.empty()) return s;
        cout << "  Input cannot be empty.\n";
    }
}

// ---------- File handling ----------
// Format per line: roll|name|age|course|marks
vector<Student> loadStudents() {
    vector<Student> list;
    ifstream in(FILE_NAME);
    if (!in) return list; // file doesn't exist yet -> empty list

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string roll, name, age, course, marks;
        if (getline(ss, roll, '|') && getline(ss, name, '|') &&
            getline(ss, age, '|') && getline(ss, course, '|') &&
            getline(ss, marks, '|')) {
            try {
                Student s{stoi(roll), name, stoi(age), course, stod(marks)};
                list.push_back(s);
            } catch (...) {
                // skip corrupted line
            }
        }
    }
    return list;
}

bool saveStudents(const vector<Student> &list) {
    ofstream out(FILE_NAME, ios::trunc);
    if (!out) {
        cout << "  Error: could not write to " << FILE_NAME << "\n";
        return false;
    }
    for (const auto &s : list)
        out << s.roll << '|' << s.name << '|' << s.age << '|' << s.course << '|' << s.marks << '\n';
    return true;
}

int findIndex(const vector<Student> &list, int roll) {
    for (size_t i = 0; i < list.size(); ++i)
        if (list[i].roll == roll) return (int)i;
    return -1;
}

// ---------- Display ----------
void printHeader() {
    cout << left << setw(8) << "Roll" << setw(22) << "Name" << setw(6) << "Age"
         << setw(18) << "Course" << setw(8) << "Marks" << "\n";
    cout << string(62, '-') << "\n";
}

void printStudent(const Student &s) {
    cout << left << setw(8) << s.roll << setw(22) << s.name << setw(6) << s.age
         << setw(18) << s.course << fixed << setprecision(2) << s.marks << "\n";
}

// ---------- Operations ----------
void addStudent(vector<Student> &list) {
    cout << "\n--- Add Student ---\n";
    int roll = readInt("Roll number: ", 1, 999999);
    if (findIndex(list, roll) != -1) {
        cout << "  A student with roll number " << roll << " already exists.\n";
        return;
    }
    Student s;
    s.roll = roll;
    s.name = readLine("Name: ");
    s.age = readInt("Age: ", 1, 120);
    s.course = readLine("Course: ");
    s.marks = readDouble("Marks (0-100): ", 0, 100);

    list.push_back(s);
    if (saveStudents(list)) cout << "  Student added successfully.\n";
}

void displayStudents(const vector<Student> &list) {
    cout << "\n--- All Students ---\n";
    if (list.empty()) {
        cout << "  No records found.\n";
        return;
    }
    printHeader();
    for (const auto &s : list) printStudent(s);
    cout << "Total students: " << list.size() << "\n";
}

void searchStudent(const vector<Student> &list) {
    cout << "\n--- Search Student ---\n";
    int roll = readInt("Enter roll number: ", 1, 999999);
    int idx = findIndex(list, roll);
    if (idx == -1) {
        cout << "  Student not found.\n";
        return;
    }
    printHeader();
    printStudent(list[idx]);
}

void updateStudent(vector<Student> &list) {
    cout << "\n--- Update Student ---\n";
    int roll = readInt("Enter roll number to update: ", 1, 999999);
    int idx = findIndex(list, roll);
    if (idx == -1) {
        cout << "  Student not found.\n";
        return;
    }

    cout << "Current record:\n";
    printHeader();
    printStudent(list[idx]);

    cout << "\nWhat do you want to update?\n"
         << "  1. Name\n  2. Age\n  3. Course\n  4. Marks\n  5. All fields\n";
    int choice = readInt("Choice: ", 1, 5);

    Student &s = list[idx];
    if (choice == 1 || choice == 5) s.name = readLine("New name: ");
    if (choice == 2 || choice == 5) s.age = readInt("New age: ", 1, 120);
    if (choice == 3 || choice == 5) s.course = readLine("New course: ");
    if (choice == 4 || choice == 5) s.marks = readDouble("New marks (0-100): ", 0, 100);

    if (saveStudents(list)) cout << "  Student updated successfully.\n";
}

void deleteStudent(vector<Student> &list) {
    cout << "\n--- Delete Student ---\n";
    int roll = readInt("Enter roll number to delete: ", 1, 999999);
    int idx = findIndex(list, roll);
    if (idx == -1) {
        cout << "  Student not found.\n";
        return;
    }
    printHeader();
    printStudent(list[idx]);

    char confirm;
    cout << "Are you sure you want to delete this record? (y/n): ";
    cin >> confirm;
    clearInput();
    if (confirm == 'y' || confirm == 'Y') {
        list.erase(list.begin() + idx);
        if (saveStudents(list)) cout << "  Student deleted successfully.\n";
    } else {
        cout << "  Deletion cancelled.\n";
    }
}

// ---------- Main menu ----------
void showMenu() {
    cout << "\n==============================\n"
         << "  STUDENT MANAGEMENT SYSTEM\n"
         << "==============================\n"
         << "  1. Add Student\n"
         << "  2. Display All Students\n"
         << "  3. Search Student\n"
         << "  4. Update Student\n"
         << "  5. Delete Student\n"
         << "  6. Exit\n"
         << "------------------------------\n";
}

int main() {
    vector<Student> students = loadStudents();
    cout << "Loaded " << students.size() << " record(s) from " << FILE_NAME << ".\n";

    while (true) {
        showMenu();
        int choice = readInt("Enter your choice (1-6): ", 1, 6);
        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayStudents(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6:
                cout << "Goodbye! All data has been saved to " << FILE_NAME << ".\n";
                return 0;
        }
    }
}
