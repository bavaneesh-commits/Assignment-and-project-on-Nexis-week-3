#include <iostream>
#include <string>
using namespace std;

struct Contact { string name, phone; Contact* left; Contact* right; };

Contact* insert(Contact* root, const string& name, const string& phone) {
    if (!root) return new Contact{name, phone, nullptr, nullptr};
    if (name < root->name) root->left = insert(root->left, name, phone);
    else if (name > root->name) root->right = insert(root->right, name, phone);
    else root->phone = phone;   // same name: update number
    return root;
}

Contact* search(Contact* root, const string& name) {
    if (!root || root->name == name) return root;
    return search(name < root->name ? root->left : root->right, name);
}

Contact* removeContact(Contact* root, const string& name) {
    if (!root) return nullptr;
    if (name < root->name) root->left = removeContact(root->left, name);
    else if (name > root->name) root->right = removeContact(root->right, name);
    else {
        if (!root->left || !root->right) {
            Contact* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        Contact* next = root->right;              // smallest in right subtree
        while (next->left) next = next->left;
        root->name = next->name;
        root->phone = next->phone;
        root->right = removeContact(root->right, next->name);
    }
    return root;
}

void inorder(Contact* r) {
    if (!r) return;
    inorder(r->left);
    cout << r->name << " - " << r->phone << endl;
    inorder(r->right);
}

int main() {
    Contact* root = nullptr;
    string name, phone, input;

    cout << "===== Contact Directory =====\n";
    while (true) {
        cout << "\n1.Insert 2.Search 3.Delete 4.Display 5.Exit: ";
        if (!getline(cin, input) || input == "5") break;

        if (input == "4") {
            if (!root) cout << "Directory is empty\n";
            inorder(root);
            continue;
        }
        if (input != "1" && input != "2" && input != "3") { cout << "Invalid choice\n"; continue; }

        cout << "Name: ";
        if (!getline(cin, name) || name.empty()) continue;

        if (input == "1") {
            cout << "Phone: ";
            getline(cin, phone);
            root = insert(root, name, phone);
            cout << "Saved\n";
        } else {
            Contact* c = search(root, name);
            if (!c) cout << "Contact not found\n";
            else if (input == "2") cout << c->name << " - " << c->phone << endl;
            else { root = removeContact(root, name); cout << "Deleted\n"; }
        }
    }
}
