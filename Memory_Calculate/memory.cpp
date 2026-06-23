
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

template <typename T>
class MemoryCalculate {
private:
    T id;
    string name;

public:
    
    MemoryCalculate(T id, string name) : id(id), name(name) {}

    // Getters
    T getId() const { return id; }
    string getName() const { return name; }

    
    void display() const {
        cout << "  ID   : " << id << endl;
        cout << "  Name : " << name << endl;
        cout << "  ----------------------" << endl;
    }
};

template <typename T>
class StudentManagement {
private:
    vector<MemoryCalculate<T>> students;

public:

    void addStudent(T id, string name) {
        students.push_back(MemoryCalculate<T>(id, name));
        cout << "\n  [SUCCESS] Student '" << name << "' added successfully.\n";
    }

    void displayAllStudents() const {
        if (students.empty()) {
            cout << "\n  [INFO] No students found in the list.\n";
            return;
        }
        cout << "\n  ===== Student List (" << students.size() << " record(s)) =====\n";
        for (const auto& s : students) {
            s.display();
        }
    }

    void removeStudentById(T id) {
        auto it = find_if(students.begin(), students.end(),
            [&id](const MemoryCalculate<T>& s) {
                return s.getId() == id;
            });

        if (it != students.end()) {
            cout << "\n  [SUCCESS] Student '" << it->getName()
                 << "' (ID: " << id << ") removed successfully.\n";
            students.erase(it);
        } else {
            cout << "\n  [ERROR] Student with ID " << id << " not found.\n";
        }
    }

    void searchStudentById(T id) const {
        auto it = find_if(students.begin(), students.end(),
            [&id](const MemoryCalculate<T>& s) {
                return s.getId() == id;
            });

        if (it != students.end()) {
            cout << "\n  ===== Student Found =====\n";
            it->display();
        } else {
            cout << "\n  [ERROR] Student with ID " << id << " not found.\n";
        }
    }

    bool isEmpty() const {
        return students.empty();
    }
};

int main() {
    cout << "==========================================" << endl;
    cout << "   RED & WHITE MULTIMEDIA EDUCATION       " << endl;
    cout << "   Project-11: Memory Calculate (Vector)  " << endl;
    cout << "   Student Management System (C++)        " << endl;
    cout << "==========================================" << endl;

    StudentManagement<int> sms;

    int choice;
    do {
        cout << "\n  -------- MENU --------" << endl;
        cout << "  1. Add Student" << endl;
        cout << "  2. Display All Students" << endl;
        cout << "  3. Remove Student by ID" << endl;
        cout << "  4. Search Student by ID" << endl;
        cout << "  0. Exit" << endl;
        cout << "  Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int id;
                string name;
                cout << "\n  Enter Student ID   : ";
                cin >> id;
                cin.ignore();
                cout << "  Enter Student Name : ";
                getline(cin, name);
                sms.addStudent(id, name);
                break;
            }
            case 2: {
                sms.displayAllStudents();
                break;
            }
            case 3: {
                int id;
                cout << "\n  Enter Student ID to remove: ";
                cin >> id;
                sms.removeStudentById(id);
                break;
            }
            case 4: {
                int id;
                cout << "\n  Enter Student ID to search: ";
                cin >> id;
                sms.searchStudentById(id);
                break;
            }
            case 0: {
                cout << "\n  Exiting... Thank you!\n";
                cout << "  BRING ON YOUR CODING ATTITUDE!\n\n";
                break;
            }
            default: {
                cout << "\n  [WARNING] Invalid choice. Please try again.\n";
            }
        }
    } while (choice != 0);

    return 0;
}