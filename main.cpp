```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

string filename = "student_data.txt";

struct Student {
    int id;
    string name;
    int age;
    int marks;
};

bool idExists(int searchId) {
    ifstream file(filename);
    Student s;

    while (file >> s.id >> s.name >> s.age >> s.marks) {
        if (s.id == searchId) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void addStudent() {
    Student s;

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    if (idExists(s.id)) {
        cout << "Student ID already exists!\n";
        return;
    }

    cout << "Enter Name: ";
    cin >> s.name;

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file(filename, ios::app);
    file << s.id << " "
         << s.name << " "
         << s.age << " "
         << s.marks << endl;

    file.close();

    cout << "Student Added Successfully!\n";
}

void displayStudents() {
    ifstream file(filename);
    Student s;

    cout << "\n===== STUDENT RECORDS =====\n";

    while (file >> s.id >> s.name >> s.age >> s.marks) {
        cout << "ID: " << s.id
             << " | Name: " << s.name
             << " | Age: " << s.age
             << " | Marks: " << s.marks << endl;
    }

    file.close();
}

void searchStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "Enter Student ID to Search: ";
    cin >> id;

    ifstream file(filename);

    while (file >> s.id >> s.name >> s.age >> s.marks) {
        if (s.id == id) {
            cout << "\nStudent Found\n";
            cout << "ID: " << s.id
                 << "\nName: " << s.name
                 << "\nAge: " << s.age
                 << "\nMarks: " << s.marks << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Student Not Found!\n";
}

void updateStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "Enter Student ID to Update: ";
    cin >> id;

    ifstream file(filename);
    ofstream temp("temp.txt");

    while (file >> s.id >> s.name >> s.age >> s.marks) {

        if (s.id == id) {
            found = true;

            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Marks: ";
            cin >> s.marks;
        }

        temp << s.id << " "
             << s.name << " "
             << s.age << " "
             << s.marks << endl;
    }

    file.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Student Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    int id;
    bool found = false;
    Student s;

    cout << "Enter Student ID to Delete: ";
    cin >> id;

    ifstream file(filename);
    ofstream temp("temp.txt");

    while (file >> s.id >> s.name >> s.age >> s.marks) {

        if (s.id == id) {
            found = true;
            continue;
        }

        temp << s.id << " "
             << s.name << " "
             << s.age << " "
             << s.marks << endl;
    }

    file.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Student Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n=================================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM\n";
        cout << "=================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
```
