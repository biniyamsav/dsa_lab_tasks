#include <iostream>
using namespace std;

// One node of the tree
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Create a new node
Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// 1. Insert
Node* insert(Node* root, int value) {
    if (root == NULL)
        return newNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        cout << "Duplicate value, not inserted.\n";
    return root;
}

// Smallest node = keep going left
Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Largest node = keep going right
Node* findMax(Node* root) {
    while (root->right != NULL)
        root = root->right;
    return root;
}

// 2. Delete. type: 'a' copy-largest-left, 'b' copy-smallest-right,
//                  'c' merge-largest-left, 'd' merge-smallest-right
Node* deleteNode(Node* root, int key, char type) {
    if (root == NULL) {
        cout << "Value not found.\n";
        return NULL;
    }
    if (key < root->data)
        root->left = deleteNode(root->left, key, type);
    else if (key > root->data)
        root->right = deleteNode(root->right, key, type);
    else {
        // Found the node. Case 1: no left child
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        // Case 2: no right child
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Case 3: two children
        if (type == 'a') {                    // copy largest from left
            Node* m = findMax(root->left);
            root->data = m->data;
            root->left = deleteNode(root->left, m->data, type);
        } else if (type == 'b') {             // copy smallest from right
            Node* m = findMin(root->right);
            root->data = m->data;
            root->right = deleteNode(root->right, m->data, type);
        } else if (type == 'c') {             // merge: largest from left
            Node* m = findMax(root->left);
            m->right = root->right;           // attach right subtree there
            Node* temp = root->left;
            delete root;
            return temp;
        } else {                              // merge: smallest from right
            Node* m = findMin(root->right);
            m->left = root->left;             // attach left subtree there
            Node* temp = root->right;
            delete root;
            return temp;
        }
    }
    return root;
}

// 3. Traversals
void inOrder(Node* root) {
    if (root == NULL) return;
    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

void preOrder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preOrder(root->left);
    preOrder(root->right);
}

void postOrder(Node* root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    cout << root->data << " ";
}

// 5. Search
bool search(Node* root, int key) {
    while (root != NULL) {
        if (key == root->data) return true;
        if (key < root->data) root = root->left;
        else root = root->right;
    }
    return false;
}

// 6. Size = number of nodes
int size(Node* root) {
    if (root == NULL) return 0;
    return 1 + size(root->left) + size(root->right);
}

// Height = number of levels (empty tree = 0)
int height(Node* root) {
    if (root == NULL) return 0;
    int l = height(root->left);
    int r = height(root->right);
    if (l > r) return l + 1;
    return r + 1;
}

// Level of a node (root is level 0), -1 if not found
int level(Node* root, int key) {
    int lvl = 0;
    while (root != NULL) {
        if (key == root->data) return lvl;
        if (key < root->data) root = root->left;
        else root = root->right;
        lvl++;
    }
    return -1;
}

int main() {
    Node* root = NULL;
    int choice, value;
    char sub;

    do {
        cout << "\n----- Menu -----\n";
        cout << "1. Insert a node in a BST\n";
        cout << "2. Delete a node from BST\n";
        cout << "3. Traverse in the tree\n";
        cout << "4. Finding Maximum and Minimum\n";
        cout << "5. Search for a node\n";
        cout << "6. Finding the size, height and level of the tree\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter value: ";
            cin >> value;
            root = insert(root, value);
        }
        else if (choice == 2) {
            cout << "a. By Copy - largest from left\n";
            cout << "b. By Copy - smallest from right\n";
            cout << "c. By Merge - largest from left\n";
            cout << "d. By Merge - smallest from right\n";
            cout << "e. Return to Main Menu\n";
            cout << "Enter choice: ";
            cin >> sub;
            if (sub >= 'a' && sub <= 'd') {
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteNode(root, value, sub);
            }
        }
        else if (choice == 3) {
            cout << "a. In order\n";
            cout << "b. Pre order\n";
            cout << "c. Post order\n";
            cout << "d. Return to Main Menu\n";
            cout << "Enter choice: ";
            cin >> sub;
            if (sub == 'a') inOrder(root);
            else if (sub == 'b') preOrder(root);
            else if (sub == 'c') postOrder(root);
            cout << "\n";
        }
        else if (choice == 4) {
            if (root == NULL)
                cout << "Tree is empty.\n";
            else {
                cout << "Maximum: " << findMax(root)->data << "\n";
                cout << "Minimum: " << findMin(root)->data << "\n";
            }
        }
        else if (choice == 5) {
            cout << "Enter value to search: ";
            cin >> value;
            if (search(root, value)) cout << "Found.\n";
            else cout << "Not found.\n";
        }
        else if (choice == 6) {
            cout << "Size: " << size(root) << "\n";
            cout << "Height: " << height(root) << "\n";
            cout << "Enter value to find its level: ";
            cin >> value;
            int lvl = level(root, value);
            if (lvl == -1) cout << "Value not in tree.\n";
            else cout << "Level: " << lvl << "\n";
        }
        else if (choice != 7) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 7);

    cout << "Goodbye!\n";
    return 0;
}