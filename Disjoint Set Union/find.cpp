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

    int find(int element) {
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
};

int main() {
    DisjointSet ds;
    int n, element;

    cout << "DSU - FIND OPERATION\n";
    cout << "--------------------\n";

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

    cout << "\nEnter the element to find its representative: ";

    if (!(cin >> element)) {
        cout << "Invalid input!\n";
        return 1;
    }

    if (element < 1 || element > n) {
        cout << "Element out of range!\n";
        return 1;
    }

    int representative = ds.find(element - 1);

    cout << "\nRepresentative of element " << element
         << " is: " << representative + 1 << endl;

    return 0;
}
