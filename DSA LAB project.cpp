#include <iostream>
using namespace std;

// ================= STUDENT NODE =================
struct Student {
    int rollNo;
    char name[30];
    int age;
    int marks;
    float attendance;
    char grade[10];
    Student* next;
};

Student* head = NULL;

// ================= STRING FUNCTIONS =================
void copyString(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int compareString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return (a[i] == b[i]);
}

// ================= GRADE CALCULATION =================
void calculateGrade(Student* s) {
    if (s->marks >= 85)
        copyString(s->grade, "A");
    else if (s->marks >= 70)
        copyString(s->grade, "B");
    else if (s->marks >= 50)
        copyString(s->grade, "C");
    else
        copyString(s->grade, "F");
}

// ================= ADD STUDENT =================
void addStudent() {
    Student* newNode = new Student();
    char tempName[30];

    cout << "Enter Roll Number: ";
    cin >> newNode->rollNo;

    cout << "Enter Name: ";
    cin >> tempName;
    copyString(newNode->name, tempName);

    cout << "Enter Age: ";
    cin >> newNode->age;

    cout << "Enter Marks: ";
    cin >> newNode->marks;

    cout << "Enter Attendance (%): ";
    cin >> newNode->attendance;

    calculateGrade(newNode);

    newNode->next = head;
    head = newNode;

    cout << "Student added successfully!\n";
}

// ================= DISPLAY STUDENTS =================
void displayStudents() {
    if (head == NULL) {
        cout << "No student records found!\n";
        return;
    }

    Student* temp = head;
    cout << "\nRoll\tName\tAge\tMarks\tAttend\tGrade\tResult\n";

    while (temp != NULL) {
        cout << temp->rollNo << "\t"
             << temp->name << "\t"
             << temp->age << "\t"
             << temp->marks << "\t"
             << temp->attendance << "\t"
             << temp->grade << "\t"
             << (temp->marks >= 50 ? "Pass" : "Fail") << endl;
        temp = temp->next;
    }
}

// ================= SEARCH BY ROLL =================
void searchByRoll() {
    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->rollNo == roll) {
            cout << "Student Found!\n";
            cout << "Name: " << temp->name << endl;
            cout << "Marks: " << temp->marks << endl;
            cout << "Grade: " << temp->grade << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Student not found!\n";
}

// ================= SEARCH BY NAME =================
void searchByName() {
    char key[30];
    cout << "Enter Name: ";
    cin >> key;

    Student* temp = head;
    while (temp != NULL) {
        if (compareString(temp->name, key)) {
            cout << "Student Found!\n";
            cout << "Roll No: " << temp->rollNo << endl;
            cout << "Marks: " << temp->marks << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Student not found!\n";
}

// ================= UPDATE STUDENT =================
void updateStudent() {
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->rollNo == roll) {
            cout << "Enter New Marks: ";
            cin >> temp->marks;

            cout << "Enter New Attendance: ";
            cin >> temp->attendance;

            calculateGrade(temp);

            cout << "Record updated successfully!\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Student not found!\n";
}

// ================= DELETE STUDENT =================
void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    Student* temp = head;
    Student* prev = NULL;

    while (temp != NULL && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Student not found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    cout << "Student deleted successfully!\n";
}

// ================= SORT BY ROLL =================
void sortByRoll() {
    for (Student* i = head; i != NULL; i = i->next) {
        for (Student* j = i->next; j != NULL; j = j->next) {
            if (i->rollNo > j->rollNo) {
                swap(i->rollNo, j->rollNo);
                swap(i->age, j->age);
                swap(i->marks, j->marks);
                swap(i->attendance, j->attendance);

                char tempName[30], tempGrade[10];
                copyString(tempName, i->name);
                copyString(i->name, j->name);
                copyString(j->name, tempName);

                copyString(tempGrade, i->grade);
                copyString(i->grade, j->grade);
                copyString(j->grade, tempGrade);
            }
        }
    }
    cout << "Sorted by Roll Number!\n";
}

// ================= COUNT STUDENTS =================
void countStudents() {
    int count = 0;
    Student* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    cout << "Total Students: " << count << endl;
}

// ================= CLEAR ALL RECORDS =================
void clearAll() {
    while (head != NULL) {
        Student* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "All records cleared!\n";
}

// ================= MAIN MENU =================
int main() {
    int choice;

    do {
        cout << "\n===== SCHOOL MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search by Roll No\n";
        cout << "4. Search by Name\n";
        cout << "5. Update Student\n";
        cout << "6. Delete Student\n";
        cout << "7. Sort by Roll No\n";
        cout << "8. Count Students\n";
        cout << "9. Clear All Records\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchByRoll(); break;
            case 4: searchByName(); break;
            case 5: updateStudent(); break;
            case 6: deleteStudent(); break;
            case 7: sortByRoll(); break;
            case 8: countStudents(); break;
            case 9: clearAll(); break;
            case 0: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
