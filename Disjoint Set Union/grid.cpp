#include <iostream>
using namespace std;

const int MAX_ROWS = 100;
const int MAX_COLS = 100;
const int MAX_CELLS = MAX_ROWS * MAX_COLS;

struct DSU {
    int parent[MAX_CELLS];
    int size[MAX_CELLS];

    int rows;
    int cols;
    int components;

    void initialize(int r, int c) {
        rows = r;
        cols = c;
        components = 0;

        for (int i = 0; i < rows * cols; i++) {
            parent[i] = -1;
            size[i] = 0;
        }
    }

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        parent[x] = find(parent[x]);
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

    int getId(int r, int c) {
        return r * cols + c;
    }

    void activateCell(int r, int c) {
        int id = getId(r, c);

        if (parent[id] != -1) {
            return;
        }

        parent[id] = id;
        size[id] = 1;
        components++;

        // Check the four neighboring cells.
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nr >= rows ||
                nc < 0 || nc >= cols) {
                continue;
            }

            int neighbor = getId(nr, nc);

            if (parent[neighbor] != -1) {
                unite(id, neighbor);
            }
        }
    }

    bool isActive(int r, int c) {
        return parent[getId(r, c)] != -1;
    }

    int getComponentSize(int r, int c) {
        int id = getId(r, c);

        if (!isActive(r, c)) {
            return 0;
        }

        return size[find(id)];
    }

    void displayGrid() {
        cout << "\nGrid:\n";

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (isActive(r, c)) {
                    cout << "1 ";
                } else {
                    cout << "0 ";
                }
            }

            cout << '\n';
        }

        cout << "Connected components: " << components << '\n';
    }
};

int main() {
    DSU dsu;
    int rows, cols;

    cout << "Enter number of rows (1-" << MAX_ROWS << "): ";
    cin >> rows;

    cout << "Enter number of columns (1-" << MAX_COLS << "): ";
    cin >> cols;

    if (!cin || rows < 1 || rows > MAX_ROWS ||
        cols < 1 || cols > MAX_COLS) {
        cout << "Invalid grid dimensions.\n";
        return 1;
    }

    dsu.initialize(rows, cols);

    int operations;

    cout << "Enter number of cells to activate: ";
    cin >> operations;

    if (!cin || operations < 0 ||
        operations > rows * cols) {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++) {
        int r, c;

        cout << "\nEnter row and column to activate: ";
        cin >> r >> c;

        if (!cin || r < 1 || r > rows ||
            c < 1 || c > cols) {
            cout << "Invalid cell coordinates.\n";
            return 1;
        }

        if (dsu.isActive(r - 1, c - 1)) {
            cout << "Cell is already active.\n";
        } else {
            dsu.activateCell(r - 1, c - 1);
            cout << "Cell activated successfully.\n";
        }

        dsu.displayGrid();
    }

    int queries;

    cout << "\nEnter number of component size queries: ";
    cin >> queries;

    if (!cin || queries < 0) {
        cout << "Invalid number of queries.\n";
        return 1;
    }

    for (int i = 0; i < queries; i++) {
        int r, c;

        cout << "\nEnter cell coordinates: ";
        cin >> r >> c;

        if (!cin || r < 1 || r > rows ||
            c < 1 || c > cols) {
            cout << "Invalid cell coordinates.\n";
            return 1;
        }

        if (!dsu.isActive(r - 1, c - 1)) {
            cout << "Cell is not active.\n";
        } else {
            cout << "Connected component size: "
                 << dsu.getComponentSize(r - 1, c - 1)
                 << '\n';
        }
    }

    return 0;
}