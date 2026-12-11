#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_OPERATIONS = 1000;

struct Operation {
    int type;
    int u;
    int v;
};

struct DSU {
    int parent[MAX];
    int size[MAX];
    int components;

    void initialize(int n) {
        components = n;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    bool unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        if (size[rootA] < size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
        components--;

        return true;
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }
};

int main() {
    DSU dsu;
    Operation operations[MAX_OPERATIONS];

    int n, m;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    cout << "Enter number of operations (0-" 
         << MAX_OPERATIONS << "): ";
    cin >> m;

    if (!cin || m < 0 || m > MAX_OPERATIONS) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    cout << "\nOperation types:\n";
    cout << "1. Connect two vertices\n";
    cout << "2. Check connectivity\n";
    cout << "3. Display number of components\n";

    // Read all operations before processing them.
    for (int i = 0; i < m; i++) {
        cout << "\nEnter operation type: ";
        cin >> operations[i].type;

        if (!cin || operations[i].type < 1 ||
            operations[i].type > 3) {
            cout << "Invalid operation type.\n";
            return 1;
        }

        operations[i].u = -1;
        operations[i].v = -1;

        if (operations[i].type == 1 ||
            operations[i].type == 2) {

            cout << "Enter two vertices: ";
            cin >> operations[i].u >> operations[i].v;

            if (!cin ||
                operations[i].u < 1 || operations[i].u > n ||
                operations[i].v < 1 || operations[i].v > n) {
                cout << "Invalid vertices.\n";
                return 1;
            }

            operations[i].u--;
            operations[i].v--;
        }
    }

    // Process the stored operations in their original order.
    dsu.initialize(n);

    cout << "\n--- Offline Operation Results ---\n";

    for (int i = 0; i < m; i++) {
        int type = operations[i].type;
        int u = operations[i].u;
        int v = operations[i].v;

        cout << "\nOperation " << i + 1 << ": ";

        if (type == 1) {
            if (dsu.unite(u, v)) {
                cout << "Vertices connected successfully.\n";
            } else {
                cout << "Vertices already belong to the same component.\n";
            }
        }
        else if (type == 2) {
            if (dsu.connected(u, v)) {
                cout << "Vertices are connected.\n";
            } else {
                cout << "Vertices are not connected.\n";
            }
        }
        else if (type == 3) {
            cout << "Number of connected components: "
                 << dsu.components << '\n';
        }
    }

    cout << "\nFinal number of components: "
         << dsu.components << '\n';

    return 0;
}