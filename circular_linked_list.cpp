#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    int id;
    Node* next;
};

Node* head = NULL;

// 1. Insert at the beginning
void insertBeginning(string name, int id) {
    Node* newNode = new Node;
    newNode->name = name;
    newNode->id = id;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

// 2. Insert somewhere in the middle (at a position)
void insertMiddle(string name, int id, int position) {
    if (position <= 1 || head == NULL) {
        insertBeginning(name, id);
        return;
    }

    Node* temp = head;

    for (int i = 1; i < position - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    Node* newNode = new Node;
    newNode->name = name;
    newNode->id = id;

    newNode->next = temp->next;
    temp->next = newNode;
}

// 3. Delete from the last
void deleteLast() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    Node* temp = head;

    while (temp->next->next != head) {
        temp = temp->next;
    }

    Node* last = temp->next;
    temp->next = head;
    delete last;

    cout << "Last customer deleted.\n";
}

// 4. Search for a customer by ID
void search(int id) {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        if (temp->id == id) {
            cout << "Customer found!\n";
            cout << "Name: " << temp->name << endl;
            cout << "ID: " << temp->id << endl;
            return;
        }

        temp = temp->next;
    } while (temp != head);

    cout << "Customer not found.\n";
}

// 5. Display backward
void displayBackward() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;
    Node* last = NULL;

    cout << "Customers in backward order:\n";

    do {
        Node* current = head;

        while (current->next != temp) {
            current = current->next;
        }

        cout << "Name: " << temp->name
             << ", ID: " << temp->id << endl;

        last = temp;
        temp = current;

    } while (last != head);
}


void display() {
    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    Node* temp = head;

    do {
        cout << "Name: " << temp->name
             << ", ID: " << temp->id << endl;

        temp = temp->next;
    } while (temp != head);
}

// Main menu
int main() {
    int choice, id, position;
    string name;

    do {
        cout << "\n===== CUSTOMER LINKED LIST =====\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert in middle\n";
        cout << "3. Delete from last\n";
        cout << "4. Search customer\n";
        cout << "5. Display backward\n";
        cout << "6. Display forward\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter ID: ";
                cin >> id;
                insertBeginning(name, id);
                break;

            case 2:
                cout << "Enter name: ";
                cin >> name;
                cout << "Enter ID: ";
                cin >> id;
                cout << "Enter position: ";
                cin >> position;
                insertMiddle(name, id, position);
                break;

            case 3:
                deleteLast();
                break;

            case 4:
                cout << "Enter customer ID: ";
                cin >> id;
                search(id);
                break;

            case 5:
                displayBackward();
                break;

            case 6:
                display();
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
