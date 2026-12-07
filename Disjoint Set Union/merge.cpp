#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int n;
    int setCount;

    void initialize(int count) {
        n = count;
        setCount = count;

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

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootB] = rootA;
        setCount--;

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

    void displaySetCount() {
        cout << "Number of disjoint sets: "
             << setCount << endl;
    }
};

int main() {
    DisjointSet ds;
    int n, operations, a, b;

    cout << "DSU - MERGING MULTIPLE DISJOINT SETS\n";
    cout << "------------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "\nInitial state:";
    ds.displayParentArray();
    ds.displaySetCount();

    cout << "\nEnter the number of union operations: ";

    if (!(cin >> operations) || operations < 0) {
        cout << "Invalid number of operations!\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        cout << "\nOperation " << i + 1 << "\n";
        cout << "Enter two elements to merge: ";

        if (!(cin >> a >> b)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid elements! Enter values between 1 and "
                 << n << ".\n";
            return 1;
        }

        if (ds.unionSets(a - 1, b - 1)) {
            cout << "Sets merged successfully.\n";
        } else {
            cout << "Both elements already belong to the same set.\n";
        }

        ds.displayParentArray();
        ds.displaySetCount();
    }

    cout << "\nAll union operations completed.\n";

    return 0;
}
