#include <iostream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    Student* next;
};

// 1. Add at beginning
void insertAtBeginning(Student*& head, int id, string name) {
    Student* newNode = new Student{id, name, head};
    head = newNode;
}

// 2. Add at end
void insertAtEnd(Student*& head, int id, string name) {
    Student* newNode = new Student{id, name, nullptr};

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Student* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// 3. Add in the middle (position 0 = beginning)
void insertAtPosition(Student*& head, int id, string name, int position) {
    if (position < 0) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (position == 0) {
        insertAtBeginning(head, id, name);
        return;
    }

    Student* temp = head;
    for (int i = 0; i < position - 1 && temp != nullptr; i++) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Invalid position!" << endl;
        return;
    }

    Student* newNode = new Student{id, name, temp->next};
    temp->next = newNode;
}

// 7. Display forward
void displayForward(Student* head) {
    Student* temp = head;
    while (temp != nullptr) {
        cout << "ID: " << temp->id << ", Name: " << temp->name << endl;
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// 8. Display backward (recursion)
void displayBackward(Student* head) {
    if (head == nullptr) {
        return;
    }
    displayBackward(head->next);
    cout << "ID: " << head->id << ", Name: " << head->name << endl;
}

int main() {
    Student* head = nullptr;

    insertAtBeginning(head, 101, "Abebe");
    insertAtEnd(head, 102, "Dawit");
    insertAtEnd(head, 103, "Sara");
    insertAtPosition(head, 104, "Biniyam", 1);

    cout << "Forward:" << endl;
    displayForward(head);

    cout << "\nBackward:" << endl;
    displayBackward(head);
    return 0;
}