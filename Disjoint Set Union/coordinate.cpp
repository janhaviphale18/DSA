#include <iostream>
using namespace std;

const int MAX = 100;

struct DSU {
    int parent[MAX];
    int size[MAX];

    // Coordinates of each vertex relative to its parent.
    long long dx[MAX];
    long long dy[MAX];

    int n;

    void initialize(int vertices) {
        n = vertices;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
            dx[i] = 0;
            dy[i] = 0;
        }
    }

    // dx[x], dy[x] represent the displacement
    // from x to its parent.
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        int oldParent = parent[x];
        int root = find(oldParent);

        dx[x] += dx[oldParent];
        dy[x] += dy[oldParent];

        parent[x] = root;

        return root;
    }

    // Adds the constraint:
    // Position[b] - Position[a] = (x, y)
    bool unite(int a, int b, long long x, long long y) {
        int rootA = find(a);
        int rootB = find(b);

        long long ax = dx[a];
        long long ay = dy[a];
        long long bx = dx[b];
        long long by = dy[b];

        if (rootA == rootB) {
            return (bx - ax == x) && (by - ay == y);
        }

        if (size[rootA] >= size[rootB]) {
            parent[rootB] = rootA;

            dx[rootB] = x + ax - bx;
            dy[rootB] = y + ay - by;

            size[rootA] += size[rootB];
        } else {
            parent[rootA] = rootB;

            dx[rootA] = bx - ax - x;
            dy[rootA] = by - ay - y;

            size[rootB] += size[rootA];
        }

        return true;
    }

    // Returns the displacement from a to b.
    bool getDisplacement(
        int a,
        int b,
        long long &x,
        long long &y
    ) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB) {
            return false;
        }

        x = dx[b] - dx[a];
        y = dy[b] - dy[a];

        return true;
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

    cout << "Enter number of coordinate constraints: ";
    cin >> operations;

    if (!cin || operations < 0) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    bool consistent = true;

    for (int i = 0; i < operations; i++) {
        int a, b;
        long long x, y;

        cout << "\nEnter vertices a and b: ";
        cin >> a >> b;

        if (!cin || a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        cout << "Enter horizontal displacement (x): ";
        cin >> x;

        cout << "Enter vertical displacement (y): ";
        cin >> y;

        if (!cin) {
            cout << "Invalid displacement.\n";
            return 1;
        }

        if (dsu.unite(a - 1, b - 1, x, y)) {
            cout << "Coordinate constraint accepted.\n";
        } else {
            cout << "Contradiction detected!\n";
            consistent = false;
        }
    }

    cout << "\nConstraint system: "
         << (consistent ? "CONSISTENT" : "INCONSISTENT")
         << '\n';

    int queries;

    cout << "\nEnter number of coordinate queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int a, b;
        long long x, y;

        cout << "\nEnter vertices a and b: ";
        cin >> a >> b;

        if (!cin || a < 1 || a > n || b < 1 || b > n) {
            cout << "Invalid vertices.\n";
            return 1;
        }

        if (dsu.getDisplacement(a - 1, b - 1, x, y)) {
            cout << "Displacement from vertex " << a
                 << " to vertex " << b << ":\n";

            cout << "Horizontal: " << x << '\n';
            cout << "Vertical: " << y << '\n';
        } else {
            cout << "Displacement is unknown because vertices "
                 << "belong to different components.\n";
        }
    }

    return 0;
}