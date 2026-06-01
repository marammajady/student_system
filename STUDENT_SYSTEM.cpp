#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Student {
public:
    string rollNumber;
    string name;
    int age;

    Student(string roll, string n, int a) {
        rollNumber = roll;
        name = n;
        age = a;
    }

    string toCSV() const {
        return rollNumber + ", " + name + ", " + to_string(age);
    }
};

void displayAllStudents() {
    ifstream file("student.txt");
    if (!file) {
        cout << "No student records found. File is empty." << endl;
        return;
    }

    string line;
    cout << "\n--- All Students Records ---" << endl;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void searchStudent() {
    string searchRoll;
    cout << "Enter Roll Number to search: ";
    cin >> searchRoll;

    ifstream file("student.txt");
    if (!file) {
        cout << "Error opening file." << endl;
        return;
    }

    string line;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, ageStr;

        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, ageStr, ',');

        roll.erase(0, roll.find_first_not_of(" "));
        roll.erase(roll.find_last_not_of(" ") + 1);

        if (roll == searchRoll) {
            cout << "Student Found: " << line << endl;
            found = true;
            break;
        }
    }
    file.close();

    if (!found) {
        cout << "Student not found" << endl;
    }
}

void updateStudent() {
    string targetRoll;
    cout << "Enter Roll Number to update: ";
    cin >> targetRoll;

    ifstream file("student.txt");
    ofstream tempFile("temp.txt");

    if (!file) {
        cout << "File not found." << endl;
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string roll;
        getline(ss, roll, ',');
        roll.erase(0, roll.find_first_not_of(" "));
        roll.erase(roll.find_last_not_of(" ") + 1);

        if (roll == targetRoll) {
            found = true;
            string newName;
            int newAge;
            cout << "Enter New Name: ";
            cin.ignore();
            getline(cin, newName);
            cout << "Enter New Age: ";
            cin >> newAge;

            Student updated(roll, newName, newAge);
            tempFile << updated.toCSV() << endl;
        } else {
            tempFile << line << endl;
        }
    }

    file.close();
    tempFile.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    if (found) {
        cout << "Student updated successfully!" << endl;
    } else {
        cout << "Student not found" << endl;
    }
}

void deleteStudent() {
    string targetRoll;
    cout << "Enter Roll Number to delete: ";
    cin >> targetRoll;

    ifstream file("student.txt");
    ofstream tempFile("temp.txt");

    if (!file) {
        cout << "File not found." << endl;
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        string roll;
        getline(ss, roll, ',');
        roll.erase(0, roll.find_first_not_of(" "));
        roll.erase(roll.find_last_not_of(" ") + 1);

        if (roll == targetRoll) {
            found = true;
        } else {
            tempFile << line << endl;
        }
    }

    file.close();
    tempFile.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    if (found) {
        cout << "Student deleted successfully!" << endl;
    } else {
        cout << "Student not found" << endl;
    }
}

int main() {
    ifstream checkFile("student.txt");
    if (!checkFile) {
        ofstream createFile("student.txt");
        createFile << "202511090, lena, 18" << endl;
        createFile << "202511789, dane, 18" << endl;
        createFile << "20256873, zeinab, 20" << endl;
        createFile.close();
    } else {
        checkFile.close();
    }

    int choice;
    while (true) {
        cout << "\n=== Student Records System ===" << endl;
        cout << "1. Display All Students" << endl;
        cout << "2. Search Student" << endl;
        cout << "3. Update Student" << endl;
        cout << "4. Delete Student" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayAllStudents(); break;
            case 2: searchStudent(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Exiting program..." << endl; return 0;
            default: cout << "Invalid choice! Try again." << endl;
        }
    }
    return 0;
}