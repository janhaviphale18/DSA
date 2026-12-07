#include <iostream>
using namespace std;

const int MAX = 100;

struct DisjointSet {
    int parent[MAX];
    int n;
    int componentCount;

    void initialize(int count) {
        n = count;
        componentCount = count;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int element) {
        while (parent[element] != element) {
            element = parent[element];
        }

        return element;
    }

    bool unionSets(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return false;
        }

        parent[rootB] = rootA;
        componentCount--;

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

    void displayComponents() {
        cout << "\nConnected Components:\n";

        for (int i = 0; i < n; i++) {
            if (find(i) == i) {
                cout << "Component: ";

                for (int j = 0; j < n; j++) {
                    if (find(j) == i) {
                        cout << j + 1 << " ";
                    }
                }

                cout << "\n";
            }
        }

        cout << "\nTotal Connected Components: "
             << componentCount << endl;
    }
};

int main() {
    DisjointSet ds;
    int n, edges, a, b;

    cout << "DSU - COUNTING CONNECTED COMPONENTS\n";
    cout << "-----------------------------------\n";

    cout << "Enter the number of vertices (1-100): ";

    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Invalid number of vertices!\n";
        return 1;
    }

    ds.initialize(n);

    cout << "Enter the number of edges: ";

    if (!(cin >> edges) || edges < 0 || edges > 10000) {
        cout << "Invalid number of edges!\n";
        return 1;
    }

    for (int i = 0; i < edges; i++) {
        cout << "\nEnter edge " << i + 1 << " (u v): ";

        if (!(cin >> a >> b)) {
            cout << "Invalid input!\n";
            return 1;
        }

        if (a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid vertices!\n";
            return 1;
        }

        ds.unionSets(a - 1, b - 1);
    }

    ds.displayParentArray();
    ds.displayComponents();

    return 0;
}
