
#include <iostream>
#include <string>
using namespace std;

// ---------- Array-based stack ----------
struct ArrayStack {
    int data[100];
    int top = -1;

    void push(int x) { data[++top] = x; }

    int pop() { return data[top--]; }

    int peek() { return data[top]; }

    bool empty() { return top == -1; }
};

// ---------- Linked-list-based stack ----------
struct Node {
    int data;
    Node* next;
};

struct LinkedStack {
    Node* top = nullptr;

    void push(int x) {
        top = new Node{x, top};
    }

    int pop() {
        Node* t = top;
        int x = t->data;
        top = t->next;
        delete t;
        return x;
    }

    int peek() { return top->data; }

    bool empty() { return top == nullptr; }
};

// ---------- 1. String Reversing & Palindrome ----------
void reverseAndPalindrome() {
    string s;

    cout << "Enter a string: ";
    cin >> s;

    ArrayStack st;

    for (char c : s)
        st.push(c);

    string rev = "";

    while (!st.empty())
        rev += (char)st.pop();

    cout << "Reversed: " << rev << endl;

    if (rev == s)
        cout << "It is a palindrome." << endl;
    else
        cout << "It is NOT a palindrome." << endl;
}

// ---------- 2. Decimal to Binary ----------
void decimalToBinary() {
    int n;

    cout << "Enter a decimal number: ";
    cin >> n;

    if (n < 0) {
        cout << "Enter a positive number." << endl;
        return;
    }

    if (n == 0) {
        cout << "Binary: 0" << endl;
        return;
    }

    LinkedStack st;

    while (n > 0) {
        st.push(n % 2);
        n /= 2;
    }

    cout << "Binary: ";

    while (!st.empty())
        cout << st.pop();

    cout << endl;
}

// ---------- 3. Evaluation of Postfix Expression ----------
void evaluatePostfix() {
    string exp;

    cout << "Enter postfix expression: ";
    cin >> exp;

    ArrayStack st;

    for (char c : exp) {

        if (c >= '0' && c <= '9') {
            st.push(c - '0');//converts the digit character into an integer.
        }

        // Unary minus
        else if (c == '~') {
            int a = st.pop();
            st.push(-a);
        }

        // Unary plus
        else if (c == '#') {
            int a = st.pop();
            st.push(a);
        }

        // Binary operators
        else {
            int b = st.pop();

            int a = st.pop();

            if (c == '+') st.push(a + b);
            else if (c == '-') st.push(a - b);
            else if (c == '*') st.push(a * b);
            else if (c == '/') st.push(a / b);
        }
    }

    cout << "Result: " << st.pop() << endl;
}

// ---------- Operator Precedence ----------
int precedence(char op) {
    if (op == '~' || op == '#') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;

    return 0;
}

// ---------- 4. Infix to Postfix ----------

int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix() {
    string infix, post = "";

    cout << "Enter infix expression: ";
    cin >> infix;

    LinkedStack st;

    for (char c : infix) {

        if (isalnum(c)) {
            post += c;
        }

        else {
            while (!st.empty() &&
                   precedence(st.peek()) >= precedence(c)) {
                post += (char)st.pop();
            }

            st.push(c);
        }
    }

    while (!st.empty()) {
        post += (char)st.pop();
    }

    cout << "Postfix: " << post << endl;
}


// ---------- 5. Main Menu ----------
int main() {
    int choice;

    do {
        cout << "\n===== Applications of Stack =====" << endl;

        cout << "1. String Reversing & Palindrome Checking (Array-Stack)" << endl;
        cout << "2. Decimal to Binary Conversion (Linked List-Stack)" << endl;
        cout << "3. Evaluation of Postfix Expression (Array-Stack)" << endl;
        cout << "4. Infix to Postfix Conversion (Linked List-Stack)" << endl;
        cout << "5. Exit" << endl;

        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: reverseAndPalindrome(); break;
            case 2: decimalToBinary(); break;
            case 3: evaluatePostfix(); break;
            case 4: infixToPostfix(); break;
            case 5: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice." << endl;
        }

    } while (choice != 5);

    return 0;
}
