#include <iostream>
using namespace std;

string courses[3] = { "DSA", "OOP", "DBMS" };

struct Student {
    int roll;
    string name;
    int marks;
    Student* next;
};

struct Action {
    int roll;
    int oldMarks;
};

Student* head = NULL;
Action stack[10];
int top = -1;

void push(int r, int m) {
    top++;
    stack[top].roll = r;
    stack[top].oldMarks = m;
}

bool pop(Action& a) {
    if (top < 0) return false;
    a = stack[top];
    top--;
    return true;
}

void addStudent(int r, string n, int m) {
    Student* temp = new Student();
    temp->roll = r;
    temp->name = n;
    temp->marks = m;
    temp->next = head;
    head = temp;
}

void display() {
    Student* curr = head;
    while (curr != NULL) {
        cout << "Roll: " << curr->roll
            << " Name: " << curr->name
            << " Marks: " << curr->marks << endl;
        curr = curr->next;
    }
}

void updateMarks(int r, int newMarks) {
    Student* curr = head;
    while (curr != NULL) {
        if (curr->roll == r) {
            push(r, curr->marks);
            curr->marks = newMarks;
            return;
        }
        curr = curr->next;
    }
    cout << "Student not found!\n";
}

void undo() {
    Action a;
    if (!pop(a)) {
        cout << "Nothing to undo!\n";
        return;
    }

    Student* curr = head;
    while (curr != NULL) {
        if (curr->roll == a.roll) {
            curr->marks = a.oldMarks;
            return;
        }
        curr = curr->next;
    }
}

int main() {

    cout << "Available Courses:\n";
    for (int i = 0; i < 3; i++)
        cout << i + 1 << ". " << courses[i] << endl;

    int n;
    cout << "\nHow many students? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int r, m;
        string name;
        cout << "\nEnter Roll: ";
        cin >> r;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> m;

        addStudent(r, name, m);
    }

    cout << "\n--- Student List ---\n";
    display();

    int r, newMarks;
    cout << "\nEnter roll number to update marks: ";
    cin >> r;
    cout << "Enter new marks: ";
    cin >> newMarks;

    updateMarks(r, newMarks);

    cout << "\nAfter Update:\n";
    display();

    cout << "\nUndoing last update...\n";
    undo();

    cout << "\nAfter Undo:\n";
    display();

    return 0;
}
