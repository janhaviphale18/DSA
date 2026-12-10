#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];
    int components;
    int n;

    void initialize(int vertices) {
        n = vertices;
        components = vertices;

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

    void displayProperties() {
        int roots = 0;
        int totalSize = 0;

        for (int i = 0; i < n; i++) {
            if (find(i) == i) {
                roots++;
                totalSize += size[i];
            }
        }

        cout << "\nDSU Properties\n";
        cout << "Number of vertices: " << n << '\n';
        cout << "Number of components: " << components << '\n';
        cout << "Number of successful merges: " << n - components << '\n';
        cout << "Number of roots: " << roots << '\n';
        cout << "Total vertices across components: " << totalSize << '\n';
        cout << "Every vertex belongs to exactly one component.\n";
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

    cout << "Enter number of union operations: ";
    cin >> operations;

    if (!cin || operations < 0) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        int u, v;

        cout << "Enter two vertices to connect: ";
        cin >> u >> v;

        if (!cin || u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices. Try again.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            i--;
            continue;
        }

        if (dsu.unite(u - 1, v - 1)) {
            cout << "Components merged successfully.\n";
        } else {
            cout << "Vertices already belong to the same component.\n";
        }
    }

    dsu.displayProperties();

    int a, b;
    cout << "\nEnter two vertices to check connectivity: ";
    cin >> a >> b;

    if (!cin || a < 1 || a > n || b < 1 || b > n) {
        cout << "Invalid vertices.\n";
        return 1;
    }

    if (dsu.connected(a - 1, b - 1)) {
        cout << "Vertices belong to the same component.\n";
    } else {
        cout << "Vertices belong to different components.\n";
    }

    cout << "Component size of vertex " << a
         << ": " << dsu.getComponentSize(a - 1) << '\n';

    return 0;
}