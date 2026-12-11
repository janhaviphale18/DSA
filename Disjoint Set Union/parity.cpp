#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];
    int parity[MAX];
    int n;

    void initialize(int vertices) {
        n = vertices;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            parity[i] = 0;
        }
    }

    // parity[x] stores the XOR difference between x and its parent.
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        int oldParent = parent[x];
        int root = find(oldParent);

        parity[x] ^= parity[oldParent];
        parent[x] = root;

        return root;
    }

    // Adds a constraint that a and b must have opposite parity.
    bool uniteOpposite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        int parityA = parity[a];
        int parityB = parity[b];

        if (rootA == rootB) {
            return (parityA ^ parityB) == 1;
        }

        if (size[rootA] < size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootB] = rootA;

        // Required parity difference between the two roots.
        parity[rootB] = parityA ^ parityB ^ 1;

        size[rootA] += size[rootB];

        return true;
    }

    bool areSameParity(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            return false;
        }

        return parity[a] == parity[b];
    }

    bool areOppositeParity(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            return false;
        }

        return parity[a] != parity[b];
    }

    void displayParity(int vertex) {
        find(vertex);

        cout << "Vertex " << vertex + 1
             << " has parity " << parity[vertex]
             << " relative to its component root.\n";
    }
};

int main() {
    DSU dsu;
    int n, operations;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    dsu.initialize(n);

    cout << "Enter number of opposite-parity constraints: ";
    cin >> operations;

    if (!cin || operations < 0) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        int u, v;

        cout << "Enter two vertices that must have opposite parity: ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        if (dsu.uniteOpposite(u - 1, v - 1)) {
            cout << "Constraint is consistent.\n";
        } else {
            cout << "Contradiction detected! Constraint cannot be satisfied.\n";
        }
    }

    int queries;

    cout << "\nEnter number of parity queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int u, v;

        cout << "Enter two vertices: ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        int rootU = dsu.find(u - 1);
        int rootV = dsu.find(v - 1);

        if (rootU != rootV) {
            cout << "Parity relationship is unknown because vertices "
                 << "belong to different components.\n";
        } else if (dsu.areSameParity(u - 1, v - 1)) {
            cout << "Both vertices have the same parity.\n";
        } else {
            cout << "Vertices have opposite parity.\n";
        }
    }

    cout << "\nParity relative to component roots:\n";

    for (int i = 0; i < n; i++) {
        dsu.displayParity(i);
    }

    return 0;
}