#include <iostream>
using namespace std;

const int SIZE = 10;
int keys[SIZE], vals[SIZE];
bool used[SIZE];

// returns slot of key, or the first empty slot, or -1 if full
int findSlot(int key) {
    int start = (key % SIZE + SIZE) % SIZE;
    for (int i = 0; i < SIZE; i++) {
        int s = (start + i) % SIZE;
        if (!used[s] || keys[s] == key) return s;
    }
    return -1;
}

int main() {
    int choice, key, value;
    while (true) {
        cout << "\n1.Put 2.Get 3.Exit: ";
        if (!(cin >> choice) || choice == 3) break;
        if (choice == 1) {
            cout << "Key and value: ";
            if (!(cin >> key >> value)) break;
            int s = findSlot(key);
            if (s == -1) { cout << "HashMap is full\n"; continue; }
            keys[s] = key; vals[s] = value; used[s] = true;
            cout << "Saved\n";
        } else if (choice == 2) {
            cout << "Key: ";
            if (!(cin >> key)) break;
            int s = findSlot(key);
            if (s != -1 && used[s]) cout << "Value: " << vals[s] << endl;
            else cout << "Key not found\n";
        } else cout << "Invalid choice\n";
    }
}
