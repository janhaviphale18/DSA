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

    void displaySets() {
        cout << "\nInitial Disjoint Sets:\n";

        for (int i = 0; i < n; i++) {
            cout << "Element " << i + 1
                 << " belongs to Set {"
                 << i + 1 << "}\n";
        }
    }
};

int main() {
    DisjointSet ds;
    int n;

    cout << "DSU - PARENT ARRAY REPRESENTATION\n";
    cout << "---------------------------------\n";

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
    ds.displaySets();

    return 0;
}
