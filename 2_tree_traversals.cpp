#include <iostream>
using namespace std;

struct Node { int data; Node* left; Node* right; };

Node* insert(Node* root, int value) {
    if (!root) return new Node{value, nullptr, nullptr};
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    return root;
}

void inorder(Node* r)   { if (r) { inorder(r->left); cout << r->data << " "; inorder(r->right); } }
void preorder(Node* r)  { if (r) { cout << r->data << " "; preorder(r->left); preorder(r->right); } }
void postorder(Node* r) { if (r) { postorder(r->left); postorder(r->right); cout << r->data << " "; } }

int main() {
    Node* root = nullptr;
    int n, value;
    cout << "Number of values: ";
    cin >> n;
    cout << "Enter values: ";
    for (int i = 0; i < n && cin >> value; i++) root = insert(root, value);

    cout << "Inorder: ";     inorder(root);
    cout << "\nPreorder: ";  preorder(root);
    cout << "\nPostorder: "; postorder(root);
    cout << endl;
}
