#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int componentSize[MAX];
    int n;
    int findCalls;
    int traversals;

    void initialize(int count) {
        n = count;
        findCalls = 0;
        traversals = 0;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            componentSize[i] = 1;
        }
    }

    int find(int element) {
        findCalls++;

        if (parent[element] != element) {
            traversals++;
            parent[element] = find(parent[element]);
        }

        return parent[element];
    }

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (componentSize[rootA] < componentSize[rootB]) {
            parent[rootA] = rootB;
            componentSize[rootB] += componentSize[rootA];
        }
        else {
            parent[rootB] = rootA;
            componentSize[rootA] += componentSize[rootB];
        }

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

    void displayStatistics() {
        cout << "\nFind Operations: " << findCalls << endl;
        cout << "Parent Traversals: " << traversals << endl;

        if (findCalls > 0) {
            cout << "Average Traversals per Find: "
                 << static_cast<double>(traversals) / findCalls
                 << endl;
        }
    }
};

int main() {
    DisjointSet ds;
    int n, operations, queries;
    int a, b;

    cout << "DSU - AMORTIZED COMPLEXITY DEMONSTRATION\n";
    cout << "----------------------------------------\n";

    cout << "Enter the number of elements (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of elements!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "\nEnter the number of union operations: ";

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

    cout << "\nEnter the number of Find queries: ";

    if (!(cin >> queries) || queries < 0 ||
        queries > 10000) {
        cout << "Invalid number of queries!\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        cout << "\nEnter element to find: ";

        if (!(cin >> a)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n) {
            cout << "Invalid element!\n";
            return 1;
        }

        int representative = ds.find(a - 1);

        cout << "Representative of " << a
             << " = " << representative + 1 << endl;
    }

    ds.displayParentArray();
    ds.displayStatistics();

    return 0;
}
