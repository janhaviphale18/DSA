#include <iostream>
#include <vector>
using namespace std;

struct Fenwick2D {
    int n, m;
    vector<vector<long long>> b1, bx, by, bxy;

    Fenwick2D(int n, int m) : n(n), m(m),
        b1(n + 1, vector<long long>(m + 1, 0)),
        bx(n + 1, vector<long long>(m + 1, 0)),
        by(n + 1, vector<long long>(m + 1, 0)),
        bxy(n + 1, vector<long long>(m + 1, 0)) {}

    void updateTree(vector<vector<long long>> &tree,
                    int x, int y, long long value) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j)
                tree[i][j] += value;
    }

    long long queryTree(const vector<vector<long long>> &tree,
                        int x, int y) const {
        long long result = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                result += tree[i][j];
        return result;
    }

    void corner(int x, int y, long long value) {
        if (x < 1 || y < 1 || x > n || y > m)
            return;

        updateTree(b1, x, y, value);
        updateTree(bx, x, y, value * (x - 1));
        updateTree(by, x, y, value * (y - 1));
        updateTree(bxy, x, y, value * (x - 1) * (y - 1));
    }

    void rectangleAdd(int x1, int y1, int x2, int y2, long long value) {
        corner(x1, y1, value);
        corner(x1, y2 + 1, -value);
        corner(x2 + 1, y1, -value);
        corner(x2 + 1, y2 + 1, value);
    }

    long long prefixSum(int x, int y) const {
        if (x <= 0 || y <= 0)
            return 0;

        long long s1 = queryTree(b1, x, y);
        long long sx = queryTree(bx, x, y);
        long long sy = queryTree(by, x, y);
        long long sxy = queryTree(bxy, x, y);

        return s1 * x * y - sx * y - sy * x + sxy;
    }

    long long rectangleSum(int x1, int y1, int x2, int y2) const {
        return prefixSum(x2, y2)
             - prefixSum(x1 - 1, y2)
             - prefixSum(x2, y1 - 1)
             + prefixSum(x1 - 1, y1 - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cout << "Enter rows, columns and number of operations: ";
    if (!(cin >> n >> m >> q) || n < 1 || m < 1 || q < 0) {
        cout << "Invalid input.\n";
        return 1;
    }

    Fenwick2D bit(n, m);

    cout << "Operations:\n";
    cout << "1 x1 y1 x2 y2 value  (rectangle addition)\n";
    cout << "2 x1 y1 x2 y2        (rectangle sum)\n";

    while (q--) {
        int type;
        if (!(cin >> type)) {
            cout << "Invalid operation.\n";
            return 1;
        }

        int x1, y1, x2, y2;

        if (type == 1) {
            long long value;

            if (!(cin >> x1 >> y1 >> x2 >> y2 >> value) ||
                x1 < 1 || y1 < 1 || x2 > n || y2 > m ||
                x1 > x2 || y1 > y2) {
                cout << "Invalid rectangle update.\n";
                return 1;
            }

            bit.rectangleAdd(x1, y1, x2, y2, value);
        }
        else if (type == 2) {
            if (!(cin >> x1 >> y1 >> x2 >> y2) ||
                x1 < 1 || y1 < 1 || x2 > n || y2 > m ||
                x1 > x2 || y1 > y2) {
                cout << "Invalid rectangle query.\n";
                return 1;
            }

            cout << bit.rectangleSum(x1, y1, x2, y2) << '\n';
        }
        else {
            cout << "Unknown operation.\n";
            return 1;
        }
    }

    return 0;
}
