#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];
    long long sum[MAX];
    int minimum[MAX];
    int maximum[MAX];
    int n;

    void initialize(int vertices) {
        n = vertices;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            sum[i] = i + 1;
            minimum[i] = i + 1;
            maximum[i] = i + 1;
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
        sum[rootA] += sum[rootB];

        if (minimum[rootB] < minimum[rootA]) {
            minimum[rootA] = minimum[rootB];
        }

        if (maximum[rootB] > maximum[rootA]) {
            maximum[rootA] = maximum[rootB];
        }

        return true;
    }

    void displayMetadata(int vertex) {
        int root = find(vertex);

        cout << "\nComponent Metadata\n";
        cout << "Representative: " << root + 1 << '\n';
        cout << "Component Size: " << size[root] << '\n';
        cout << "Component Sum: " << sum[root] << '\n';
        cout << "Minimum Vertex: " << minimum[root] << '\n';
        cout << "Maximum Vertex: " << maximum[root] << '\n';
    }

    void displayAllComponents() {
        cout << "\nAll Components:\n";

        for (int i = 0; i < n; i++) {
            if (find(i) == i) {
                cout << "Root: " << i + 1
                     << " | Size: " << size[i]
                     << " | Sum: " << sum[i]
                     << " | Min: " << minimum[i]
                     << " | Max: " << maximum[i] << '\n';
            }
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
            cout << "Components merged successfully.\n";
        } else {
            cout << "Vertices already belong to the same component.\n";
        }
    }

    dsu.displayAllComponents();

    int queries;
    cout << "\nEnter number of metadata queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int vertex;

        cout << "Enter vertex: ";
        cin >> vertex;

        if (!cin || vertex < 1 || vertex > n) {
            cout << "Invalid vertex.\n";
            return 1;
        }

        dsu.displayMetadata(vertex - 1);
    }

    return 0;
}