#include <iostream>
#include <vector>
using namespace std;

struct FenwickTree2D {
    int n, m;
    vector<vector<long long>> tree;

    FenwickTree2D(int rows, int cols) {
        n = rows;
        m = cols;
        tree.assign(n + 1, vector<long long>(m + 1, 0));
    }

    void update(int x, int y, long long value) {
        for (int i = x; i <= n; i += i & -i) {
            for (int j = y; j <= m; j += j & -j) {
                tree[i][j] += value;
            }
        }
    }

    long long query(int x, int y) {
        long long sum = 0;

        for (int i = x; i > 0; i -= i & -i) {
            for (int j = y; j > 0; j -= j & -j) {
                sum += tree[i][j];
            }
        }

        return sum;
    }

    long long rectangleSum(int x1, int y1, int x2, int y2) {
        return query(x2, y2)
             - query(x1 - 1, y2)
             - query(x2, y1 - 1)
             + query(x1 - 1, y1 - 1);
    }

    void rangeAdd(int x1, int y1, int x2, int y2, long long value) {
        update(x1, y1, value);

        if (x2 + 1 <= n) update(x2 + 1, y1, -value);
        if (y2 + 1 <= m) update(x1, y2 + 1, -value);

        if (x2 + 1 <= n && y2 + 1 <= m) {
            update(x2 + 1, y2 + 1, value);
        }
    }

    long long pointQuery(int x, int y) {
        return query(x, y);
    }
};

int main() {
    int n, m;

    cout << "Enter matrix rows and columns: ";
    if (!(cin >> n >> m) || n <= 0 || m <= 0 ||
        n > 500 || m > 500) {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    FenwickTree2D bit(n, m);

    cout << "Enter matrix elements:\n";

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            long long value;

            if (!(cin >> value)) {
                cout << "Invalid input.\n";
                return 0;
            }

            bit.rangeAdd(i, j, i, j, value);
        }
    }

    int q;

    cout << "Enter number of operations: ";
    if (!(cin >> q) || q < 0 || q > 100000) {
        cout << "Invalid operation count.\n";
        return 0;
    }

    cout << "1 x1 y1 x2 y2 value - Add value to a rectangle\n";
    cout << "2 x y - Get value at a cell\n";

    while (q--) {
        int type;

        if (!(cin >> type)) {
            cout << "Invalid input.\n";
            return 0;
        }

        if (type == 1) {
            int x1, y1, x2, y2;
            long long value;

            if (!(cin >> x1 >> y1 >> x2 >> y2 >> value) ||
                x1 < 1 || y1 < 1 || x2 > n || y2 > m ||
                x1 > x2 || y1 > y2) {
                cout << "Invalid rectangle.\n";
                return 0;
            }

            bit.rangeAdd(x1, y1, x2, y2, value);
            cout << "Rectangle updated successfully.\n";
        }
        else if (type == 2) {
            int x, y;

            if (!(cin >> x >> y) ||
                x < 1 || x > n || y < 1 || y > m) {
                cout << "Invalid cell.\n";
                return 0;
            }

            cout << "Value at (" << x << ", " << y << "): "
                 << bit.pointQuery(x, y) << '\n';
        }
        else {
            cout << "Invalid operation type.\n";
            return 0;
        }
    }

    return 0;
}