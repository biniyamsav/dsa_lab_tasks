#include <iostream>
#include <string>
#include <stack>
using namespace std;

struct Person {
    string name;
    int age;
};

Person readPerson() {
    Person p;
    cout << "Name: ";
    cin >> p.name;
    cout << "Age: ";
    cin >> p.age;
    return p;
}


int prec(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}
const int SIZE = 5;
Person cq[SIZE];
int cfront = -1, crear = -1;


void cqEnqueue() {
    if ((crear + 1) % SIZE == cfront) {
        cout << "Queue is full." << endl;
        return;
    }
    Person p = readPerson();
    if (cfront == -1) cfront = crear = 0;
    else crear = (crear + 1) % SIZE;
    cq[crear] = p;
}



int main() {
    int choice;
    do {
        cout << "\n===== Menu =====" << endl;
        cout << "1. Infix to Postfix Conversion" << endl;
        cout << "2. Circular Queue (using Array)" << endl;
        cout << "3. Double Ended Queue (using DLL)" << endl;
        cout << "4. Priority Queue (using SLL)" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: infixToPostfix(); break;
            case 2: circularQueue(); break;
            case 3: doubleEndedQueue(); break;
            case 4: priorityQueue(); break;
            case 5: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    } while (choice != 5);

    return 0;
}