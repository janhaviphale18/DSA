#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int componentSize[MAX];
    int n;
    int componentCount;

    void initialize(int count) {
        n = count;
        componentCount = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            componentSize[i] = 1;
        }
    }

    int find(int element) {
        if (parent[element] != element) {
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

        componentCount--;
        return true;
    }

    bool sameSet(int a, int b) {
        return find(a) == find(b);
    }

    void displayArrays() {
        cout << "\nElement: ";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << " ";
        }

        cout << "\nParent:  ";
        for (int i = 0; i < n; i++) {
            cout << parent[i] + 1 << " ";
        }

        cout << "\nSize:    ";
        for (int i = 0; i < n; i++) {
            cout << componentSize[i] << " ";
        }

        cout << "\n";
    }
};

int main() {
    DisjointSet ds;
    int n, operations, a, b, queries;

    cout << "DSU - PATH COMPRESSION WITH UNION BY SIZE\n";
    cout << "-----------------------------------------\n";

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

        if (ds.unionSets(a - 1, b - 1)) {
            cout << "Sets merged successfully.\n";
        }
        else {
            cout << "Elements already belong to the same set.\n";
        }
    }

    cout << "\nParent Array After Union Operations:";
    ds.displayArrays();

    cout << "\nEnter the number of connectivity queries: ";

    if (!(cin >> queries) || queries < 0 ||
        queries > 10000) {
        cout << "Invalid number of queries!\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        cout << "\nEnter two elements to check: ";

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
        }
        else {
            cout << a << " and " << b
                 << " belong to different sets.\n";
        }
    }

    cout << "\nFinal Parent Array:";
    ds.displayArrays();

    cout << "\nTotal Connected Components: "
         << ds.componentCount << endl;

    return 0;
}
