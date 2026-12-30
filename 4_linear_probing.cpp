#include <iostream>
using namespace std;

int main() {
    const int SIZE = 10;
    int table[SIZE], n, key;
    bool used[SIZE] = {false};

    cout << "Number of keys (max 10): ";
    if (!(cin >> n) || n < 1 || n > SIZE) { cout << "Invalid number\n"; return 1; }

    cout << "Enter keys: ";
    for (int i = 0; i < n && cin >> key; i++) {
        int s = (key % SIZE + SIZE) % SIZE;
        while (used[s]) s = (s + 1) % SIZE;   // collision: try next slot
        table[s] = key;
        used[s] = true;
    }

    cout << "\nIndex : Key\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i << "     : ";
        if (used[i]) cout << table[i] << endl;
        else cout << "empty\n";
    }
}
