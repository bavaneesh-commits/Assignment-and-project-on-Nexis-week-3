#include <iostream>
using namespace std;

struct Node { int data; Node* left; Node* right; };

Node* insert(Node* root, int value) {
    if (!root) return new Node{value, nullptr, nullptr};
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    return root;   // duplicates are ignored
}

bool search(Node* root, int key) {
    if (!root) return false;
    if (root->data == key) return true;
    return search(key < root->data ? root->left : root->right, key);
}

int main() {
    Node* root = nullptr;
    int n, value;
    cout << "Number of values: ";
    cin >> n;
    cout << "Enter values: ";
    for (int i = 0; i < n && cin >> value; i++) root = insert(root, value);
    cout << "Value to search: ";
    if (cin >> value) cout << (search(root, value) ? "Found\n" : "Not found\n");
}
