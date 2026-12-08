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
            parent[element] = parent[parent[element]];
            element = parent[element];
        }

        return element;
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
    int n, operations, a, b, element;

    cout << "DSU - PATH HALVING\n";
    cout << "------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "Enter the number of union operations: ";

    if (!(cin >> operations) || operations < 0 ||
        operations > 10000) {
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

        ds.unionSets(a - 1, b - 1);
    }

    cout << "\nParent array before Find:";
    ds.displayParentArray();

    cout << "\nEnter an element to find its representative: ";

    if (!(cin >> element)) {
        cout << "Invalid input!\n";
        return 1;
    }

    if (element < 1 || element > n) {
        cout << "Element out of range!\n";
        return 1;
    }

    int representative = ds.find(element - 1);

    cout << "\nRepresentative of element "
         << element << " = " << representative + 1 << endl;

    cout << "\nParent array after Path Halving:";
    ds.displayParentArray();

    return 0;
}
