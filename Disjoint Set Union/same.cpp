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

    bool sameSet(int a, int b) {
        return find(a) == find(b);
    }

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootB] = rootA;
        return true;
    }

    void displayParentArray() {
        cout << "\nElement: ";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << " ";
        }

        cout << "\nParent:  ";
        for (int i = 0; i < n; i++) {
            cout << parent[i] + 1 << " ";
        }

        cout << "\n";
    }
};

int main() {
    DisjointSet ds;
    int n, operations, a, b;

    cout << "DSU - CHECKING WHETHER TWO ELEMENTS BELONG TO THE SAME SET\n";
    cout << "----------------------------------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "\nEnter the number of union operations: ";

    if (!(cin >> operations) || operations < 0) {
        cout << "Invalid number of operations!\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        cout << "\nEnter two elements to merge: ";

        if (!(cin >> a >> b)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid elements!\n";
            return 1;
        }

        if (ds.unionSets(a - 1, b - 1)) {
            cout << "Sets merged successfully.\n";
        } else {
            cout << "Elements already belong to the same set.\n";
        }
    }

    ds.displayParentArray();

    cout << "\nEnter two elements to check connectivity: ";

    if (!(cin >> a >> b)) {
        cout << "Invalid input!\n";
        return 1;
    }

    if (a < 1 || a > n || b < 1 || b > n) {
        cout << "Invalid elements!\n";
        return 1;
    }

    if (ds.sameSet(a - 1, b - 1)) {
        cout << a << " and " << b
             << " belong to the same set.\n";
    } else {
        cout << a << " and " << b
             << " belong to different sets.\n";
    }

    return 0;
}
