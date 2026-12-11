#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];
    int n;
    int components;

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

        // Always attach the smaller component to the larger one.
        if (size[rootA] > size[rootB]) {
            swap(rootA, rootB);
        }

        parent[rootA] = rootB;
        size[rootB] += size[rootA];
        components--;

        return true;
    }

    int getComponentSize(int vertex) {
        return size[find(vertex)];
    }

    void displayComponents() {
        cout << "\nComponents:\n";

        for (int i = 0; i < n; i++) {
            if (find(i) == i) {
                cout << "Root: " << i + 1
                     << " | Size: " << size[i] << '\n';
            }
        }

        cout << "Total components: " << components << '\n';
    }

    void displayParents() {
        cout << "\nParent array:\n";

        for (int i = 0; i < n; i++) {
            cout << "Vertex " << i + 1
                 << " -> Parent " << parent[i] + 1 << '\n';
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
            cout << "Components merged using smaller-to-larger merging.\n";
        } else {
            cout << "Vertices already belong to the same component.\n";
        }
    }

    dsu.displayComponents();
    dsu.displayParents();

    int vertex;
    cout << "\nEnter a vertex to find its component size: ";
    cin >> vertex;

    if (!cin || vertex < 1 || vertex > n) {
        cout << "Invalid vertex.\n";
        return 1;
    }

    cout << "Component size: "
         << dsu.getComponentSize(vertex - 1) << '\n';

    return 0;
}