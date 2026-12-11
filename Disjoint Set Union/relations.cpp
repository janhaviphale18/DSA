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

    // relation = 0 means same
    // relation = 1 means opposite
    bool addRelation(int a, int b, int relation) {
        int rootA = find(a);
        int rootB = find(b);

        int parityA = parity[a];
        int parityB = parity[b];

        if (rootA == rootB) {
            return (parityA ^ parityB) == relation;
        }

        if (size[rootA] < size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootB] = rootA;

        parity[rootB] = parityA ^ parityB ^ relation;

        size[rootA] += size[rootB];

        return true;
    }

    int getRelation(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            return -1;
        }

        return parity[a] ^ parity[b];
    }

    void displayRelations() {
        cout << "\nVertex relationships with component roots:\n";

        for (int i = 0; i < n; i++) {
            int root = find(i);

            cout << "Vertex " << i + 1
                 << " | Root: " << root + 1
                 << " | Relative parity: " << parity[i]
                 << '\n';
        }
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

    cout << "\nRelationship types:\n";
    cout << "0 - Same relationship\n";
    cout << "1 - Opposite relationship\n";

    cout << "\nEnter number of relationship constraints: ";
    cin >> operations;

    if (!cin || operations < 0) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    bool consistent = true;

    for (int i = 0; i < operations; i++) {
        int u, v, relation;

        cout << "\nEnter two vertices: ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        cout << "Enter relationship (0 = same, 1 = opposite): ";
        cin >> relation;

        if (!cin || (relation != 0 && relation != 1)) {
            cout << "Invalid relationship type.\n";
            return 1;
        }

        if (dsu.addRelation(u - 1, v - 1, relation)) {
            cout << "Relationship constraint accepted.\n";
        } else {
            cout << "Contradiction detected!\n";
            consistent = false;
        }
    }

    cout << "\nOverall consistency: "
         << (consistent ? "CONSISTENT" : "INCONSISTENT") << '\n';

    int queries;

    cout << "\nEnter number of relationship queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int u, v;

        cout << "\nEnter two vertices to compare: ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        int relation = dsu.getRelation(u - 1, v - 1);

        if (relation == -1) {
            cout << "Relationship is unknown; vertices belong to different components.\n";
        } else if (relation == 0) {
            cout << "Vertices have the same relationship.\n";
        } else {
            cout << "Vertices have opposite relationships.\n";
        }
    }

    dsu.displayRelations();

    return 0;
}