#include <iostream>
#include <vector>
using namespace std;

struct Change {
    int child;
    int parentRoot;
    int oldParentSize;
};

struct RollbackDSU {
    vector<int> parent;
    vector<int> size;
    vector<Change> history;
    int components;

    void initialize(int n) {
        parent.resize(n);
        size.assign(n, 1);
        components = n;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    // Find without path compression to support rollback.
    int find(int x) {
        while (parent[x] != x) {
            x = parent[x];
        }

        return x;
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

        history.push_back({
            rootB,
            rootA,
            size[rootA]
        });

        parent[rootB] = rootA;
        size[rootA] += size[rootB];
        components--;

        return true;
    }

    int snapshot() {
        return static_cast<int>(history.size());
    }

    void rollback() {
        if (history.empty()) {
            cout << "No successful union operation to undo.\n";
            return;
        }

        Change last = history.back();
        history.pop_back();

        parent[last.child] = last.child;
        size[last.parentRoot] = last.oldParentSize;
        components++;

        cout << "Last successful union operation undone.\n";
    }

    void rollbackTo(int snap) {
        if (snap < 0 || snap > static_cast<int>(history.size())) {
            cout << "Invalid snapshot.\n";
            return;
        }

        while (static_cast<int>(history.size()) > snap) {
            Change last = history.back();
            history.pop_back();

            parent[last.child] = last.child;
            size[last.parentRoot] = last.oldParentSize;
            components++;
        }

        cout << "Rolled back to snapshot " << snap << ".\n";
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    void display() {
        cout << "\nNumber of components: " << components << '\n';
        cout << "Current component sizes:\n";

        for (int i = 0; i < static_cast<int>(parent.size()); i++) {
            if (parent[i] == i) {
                cout << "Root " << i + 1
                     << " -> Size: " << size[i] << '\n';
            }
        }
    }
};

int main() {
    RollbackDSU dsu;
    int n;

    cout << "Enter number of vertices (1-100): ";
    cin >> n;

    if (!cin || n < 1 || n > 100) {
        cout << "Invalid number of vertices.\n";
        return 1;
    }

    dsu.initialize(n);

    int choice;

    do {
        cout << "\n--- Rollback DSU ---\n";
        cout << "1. Union two vertices\n";
        cout << "2. Check connectivity\n";
        cout << "3. Create snapshot\n";
        cout << "4. Undo last successful union\n";
        cout << "5. Rollback to snapshot\n";
        cout << "6. Display components\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (!cin) {
            cout << "Invalid input.\n";
            return 1;
        }

        int a, b;

        switch (choice) {
            case 1:
                cout << "Enter two vertices: ";
                cin >> a >> b;

                if (!cin || a < 1 || a > n || b < 1 || b > n) {
                    cout << "Invalid vertices.\n";
                    return 1;
                }

                if (dsu.unite(a - 1, b - 1)) {
                    cout << "Vertices connected successfully.\n";
                } else {
                    cout << "Vertices are already connected.\n";
                }
                break;

            case 2:
                cout << "Enter two vertices: ";
                cin >> a >> b;

                if (!cin || a < 1 || a > n || b < 1 || b > n) {
                    cout << "Invalid vertices.\n";
                    return 1;
                }

                if (dsu.connected(a - 1, b - 1)) {
                    cout << "Vertices are connected.\n";
                } else {
                    cout << "Vertices are not connected.\n";
                }
                break;

            case 3:
                cout << "Snapshot created. ID: "
                     << dsu.snapshot() << '\n';
                break;

            case 4:
                dsu.rollback();
                break;

            case 5: {
                int snap;
                cout << "Enter snapshot ID: ";
                cin >> snap;

                if (!cin) {
                    cout << "Invalid snapshot ID.\n";
                    return 1;
                }

                dsu.rollbackTo(snap);
                break;
            }

            case 6:
                dsu.display();
                break;

            case 0:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}