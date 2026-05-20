#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Student {
    string id;
    string name;
    string grade;
};

// Function to add a student record
void addRecord() {
    Student s;
    cout << "Enter Student ID: "; cin >> s.id;
    cout << "Enter Name: "; cin.ignore(); getline(cin, s.name);
    cout << "Enter Grade: "; cin >> s.grade;

    ofstream file("records.txt", ios::app);
    file << s.id << "|" << s.name << "|" << s.grade << endl;
    file.close();
    cout << "Record added successfully!\n";
}

// Function to display all records
void displayRecords() {
    ifstream file("records.txt");
    string line;
    cout << "\n--- Student List ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

// Function to delete or update (Logic: Read all, skip/change one, rewrite file)
void modifyRecord(bool isDelete) {
    string targetID;
    cout << "Enter Student ID to " << (isDelete ? "delete: " : "update: ");
    cin >> targetID;

    ifstream file("records.txt");
    vector<string> lines;
    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.substr(0, line.find('|')) == targetID) {
            found = true;
            if (!isDelete) {
                string newName, newGrade;
                cout << "Enter New Name: "; cin.ignore(); getline(cin, newName);
                cout << "Enter New Grade: "; cin >> newGrade;
                lines.push_back(targetID + "|" + newName + "|" + newGrade);
            }
            continue; // Skip the line if deleting
        }
        lines.push_back(line);
    }
    file.close();

    ofstream outFile("records.txt");
    for (const string& l : lines) outFile << l << endl;
    outFile.close();

    if (found) cout << "Operation successful!\n";
    else cout << "Record not found.\n";
}

int main() {
    int choice;
    do {
        cout << "\n1. Add\n2. Display\n3. Update\n4. Delete\n5. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: modifyRecord(false); break;
            case 4: modifyRecord(true); break;
        }
    } while (choice != 5);
    return 0;
}
