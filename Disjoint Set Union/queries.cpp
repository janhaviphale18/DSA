#include <iostream>
using namespace std;

const int MAX = 100;
const int MAX_QUERIES = 1000;

struct Query {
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

    int getComponentSize(int x) {
        return size[find(x)];
    }
};

int main() {
    DSU dsu;
    Query queries[MAX_QUERIES];

    int n, q;

    cout << "Enter number of vertices (1-" << MAX << "): ";
    cin >> n;

    if (!cin || n < 1 || n > MAX) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    cout << "Enter number of queries (0-" << MAX_QUERIES << "): ";
    cin >> q;

    if (!cin || q < 0 || q > MAX_QUERIES) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    cout << "\nQuery types:\n";
    cout << "1. Connect two vertices\n";
    cout << "2. Check connectivity\n";
    cout << "3. Find component size\n";
    cout << "4. Find number of components\n";

    // Store all queries before processing.
    for (int i = 0; i < q; i++) {
        cout << "\nEnter query type: ";
        cin >> queries[i].type;

        if (!cin || queries[i].type < 1 ||
            queries[i].type > 4) {
            cout << "Invalid query type.\n";
            return 1;
        }

        queries[i].u = -1;
        queries[i].v = -1;

        if (queries[i].type == 1 ||
            queries[i].type == 2 ||
            queries[i].type == 3) {

            cout << "Enter vertex: ";
            cin >> queries[i].u;

            if (!cin || queries[i].u < 1 ||
                queries[i].u > n) {
                cout << "Invalid vertex.\n";
                return 1;
            }

            queries[i].u--;

            if (queries[i].type == 1 ||
                queries[i].type == 2) {

                cout << "Enter second vertex: ";
                cin >> queries[i].v;

                if (!cin || queries[i].v < 1 ||
                    queries[i].v > n) {
                    cout << "Invalid vertex.\n";
                    return 1;
                }

                queries[i].v--;
            }
        }
    }

    dsu.initialize(n);

    cout << "\n--- Query Results ---\n";

    for (int i = 0; i < q; i++) {
        int type = queries[i].type;
        int u = queries[i].u;
        int v = queries[i].v;

        cout << "\nQuery " << i + 1 << ": ";

        if (type == 1) {
            if (dsu.unite(u, v)) {
                cout << "Vertices connected successfully.\n";
            } else {
                cout << "Vertices are already connected.\n";
            }
        }
        else if (type == 2) {
            if (dsu.connected(u, v)) {
                cout << "Vertices belong to the same component.\n";
            } else {
                cout << "Vertices belong to different components.\n";
            }
        }
        else if (type == 3) {
            cout << "Component size of vertex " << u + 1
                 << " = " << dsu.getComponentSize(u) << '\n';
        }
        else if (type == 4) {
            cout << "Number of components = "
                 << dsu.components << '\n';
        }
    }

    return 0;
}