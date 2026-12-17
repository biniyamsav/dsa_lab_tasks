
#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    double salary;
    Node* prev;
    Node* next;
};

Node* head = NULL;

// 1. Insert at beginning
void insertBeginning(string name, double salary) {
    Node* newNode = new Node;

    newNode->name = name;
    newNode->salary = salary;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }

    head = newNode;
    cout << "Employee inserted!\n";
}

// 2. Delete at beginning
void deleteBeginning() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    head = head->next;

    if (head != NULL) {
        head->prev = NULL;
    }

    delete temp;
    cout << "First employee deleted!\n";
}

// 3. Delete at middle by name
void deleteMiddle(string name) {
    Node* temp = head;

    while (temp != NULL && temp->name != name) {
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Employee not found!\n";
        return;
    }

    if (temp->prev == NULL || temp->next == NULL) {
        cout << "Employee is not in the middle!\n";
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    delete temp;
    cout << "Employee deleted!\n";
}

// 4. Delete at end
void deleteEnd() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    if (temp->prev != NULL) {
        temp->prev->next = NULL;
    } else {
        head = NULL;
    }

    delete temp;
    cout << "Last employee deleted!\n";
}

// 5. Display forward
void display() {
    Node* temp = head;

    if (temp == NULL) {
        cout << "List is empty!\n";
        return;
    }

    while (temp != NULL) {
        cout << "Name: " << temp->name
             << " | Salary: " << temp->salary << endl;

        temp = temp->next;
    }
}

// 6. Insert at middle (after a given employee)
void insertMiddle(string afterName, string name, double salary) {
    Node* temp = head;

    while (temp != NULL && temp->name != afterName) {
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Employee not found!\n";
        return;
    }

    if (temp->next == NULL) {
        cout << "Cannot insert after the last employee as middle!\n";
        return;
    }

    Node* newNode = new Node;

    newNode->name = name;
    newNode->salary = salary;

    newNode->next = temp->next;
    newNode->prev = temp;

    temp->next->prev = newNode;
    temp->next = newNode;

    cout << "Employee inserted in the middle!\n";
}

// 7. Insert at end
void insertEnd(string name, double salary) {
    Node* newNode = new Node;

    newNode->name = name;
    newNode->salary = salary;
    newNode->next = NULL;

    if (head == NULL) {
        newNode->prev = NULL;
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;

    cout << "Employee inserted at end!\n";
}

// 8. Display backward
void displayBackward() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    while (temp != NULL) {
        cout << "Name: " << temp->name
             << " | Salary: " << temp->salary << endl;

        temp = temp->prev;
    }
}

// 9. Search by name (show all matching employees)
void searchEmployee(string name) {
    Node* temp = head;
    bool found = false;

    while (temp != NULL) {
        if (temp->name == name) {
            cout << "Name: " << temp->name
                 << " | Salary: " << temp->salary << endl;

            found = true;
        }

        temp = temp->next;
    }

    if (!found) {
        cout << "Employee not found!\n";
    }
}

int main() {
    int choice;
    string name, afterName;
    double salary;

    // Sample employees
    insertBeginning("Ali", 5000);
    insertBeginning("Abebe", 6000);
    insertBeginning("Sara", 7000);
    insertBeginning("John", 8000);

    do {
        cout << "\n--- EMPLOYEE MANAGEMENT ---\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Delete at beginning\n";
        cout << "3. Delete at middle\n";
        cout << "4. Delete at end\n";
        cout << "5. Display forward\n";
        cout << "6. Insert at middle\n";
        cout << "7. Insert at end\n";
        cout << "8. Display backward\n";
        cout << "9. Search by name\n";
        cout << "10. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter salary: ";
            cin >> salary;
            insertBeginning(name, salary);
            break;

        case 2:
            deleteBeginning();
            break;

        case 3:
            cout << "Enter name to delete: ";
            cin >> name;
            deleteMiddle(name);
            break;

        case 4:
            deleteEnd();
            break;

        case 5:
            display();
            break;

        case 6:
            cout << "Insert after which employee? ";
            cin >> afterName;
            cout << "Enter new employee name: ";
            cin >> name;
            cout << "Enter salary: ";
            cin >> salary;
            insertMiddle(afterName, name, salary);
            break;

        case 7:
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter salary: ";
            cin >> salary;
            insertEnd(name, salary);
            break;

        case 8:
            displayBackward();
            break;

        case 9:
            cout << "Enter name to search: ";
            cin >> name;
            searchEmployee(name);
            break;

        case 10:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 10);

    return 0;
}
