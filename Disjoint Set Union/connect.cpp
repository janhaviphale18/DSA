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

    bool isConnected(int a, int b) {
        return find(a) == find(b);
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
};

int main() {
    DisjointSet ds;
    int n, edges, queries;
    int u, v;

    cout << "DSU - CONNECTIVITY BETWEEN GRAPH VERTICES\n";
    cout << "-----------------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "Enter the number of edges (0-10000): ";

    if (!(cin >> edges) || edges < 0 || edges > 10000) {
        cout << "Invalid number of edges!\n";
        return 1;
    }

    for (int i = 0; i < edges; i++) {
        cout << "\nEnter edge " << i + 1 << " (u v): ";

        if (!(cin >> u >> v)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices!\n";
            return 1;
        }

        ds.unionSets(u - 1, v - 1);
    }

    ds.displayParentArray();

    cout << "\nEnter the number of connectivity queries: ";

    if (!(cin >> queries) || queries < 0 || queries > 10000) {
        cout << "Invalid number of queries!\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        cout << "\nEnter two vertices to check connectivity: ";

        if (!(cin >> u >> v)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Invalid vertices!\n";
            return 1;
        }

        if (ds.isConnected(u - 1, v - 1)) {
            cout << "Vertices " << u << " and " << v
                 << " are connected.\n";
        }
        else {
            cout << "Vertices " << u << " and " << v
                 << " are not connected.\n";
        }
    }

    cout << "\nTotal Connected Components: "
         << ds.componentCount << endl;

    return 0;
}
