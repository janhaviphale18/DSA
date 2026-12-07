#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int n;

    void initialize(int count) {
        n = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int findRoot(int element) {
        while (parent[element] != element) {
            element = parent[element];
        }

        return element;
    }

    void displayParentArray() {
        cout << "\nParent Array:\n";

        cout << "Element: ";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << " ";
        }

        cout << "\nParent:  ";
        for (int i = 0; i < n; i++) {
            cout << parent[i] + 1 << " ";
        }

        cout << endl;
    }

    void displayRoots() {
        cout << "\nRoot of each element:\n";

        for (int i = 0; i < n; i++) {
            cout << "Root of " << i + 1
                 << " = " << findRoot(i) + 1 << endl;
        }
    }
};

int main() {
    DisjointSet ds;
    int n;

    cout << "DSU - UNDERSTANDING REPRESENTATIVES AND ROOTS\n";
    cout << "---------------------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n)) {
        cout << "Invalid input! Please enter an integer.\n";
        return 1;
    }

    if (n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    ds.displayParentArray();
    ds.displayRoots();

    return 0;
}
