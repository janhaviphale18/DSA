#include <iostream>
#include <vector>
using namespace std;

class SegmentTree2D
{
private:
    int rows, cols;

    vector<vector<long long>> tree;

    // Build the column tree for a given row interval
    void buildY(int vx, int lx, int rx,
                int vy, int ly, int ry,
                const vector<vector<long long>>& matrix)
    {
        if (ly == ry)
        {
            if (lx == rx)
            {
                tree[vx][vy] = matrix[lx][ly];
            }
            else
            {
                tree[vx][vy] =
                    tree[vx * 2][vy] +
                    tree[vx * 2 + 1][vy];
            }

            return;
        }

        int mid = ly + (ry - ly) / 2;

        buildY(vx, lx, rx,
               vy * 2, ly, mid, matrix);

        buildY(vx, lx, rx,
               vy * 2 + 1, mid + 1, ry, matrix);

        tree[vx][vy] =
            tree[vx][vy * 2] +
            tree[vx][vy * 2 + 1];
    }

    // Build the row tree
    void buildX(int vx, int lx, int rx,
                const vector<vector<long long>>& matrix)
    {
        if (lx != rx)
        {
            int mid = lx + (rx - lx) / 2;

            buildX(vx * 2, lx, mid, matrix);

            buildX(vx * 2 + 1, mid + 1, rx, matrix);
        }

        buildY(vx, lx, rx,
               1, 0, cols - 1, matrix);
    }

    // Update the column tree of a row interval
    void updateY(int vx, int lx, int rx,
                 int vy, int ly, int ry,
                 int y, long long newValue)
    {
        if (ly == ry)
        {
            if (lx == rx)
            {
                tree[vx][vy] = newValue;
            }
            else
            {
                tree[vx][vy] =
                    tree[vx * 2][vy] +
                    tree[vx * 2 + 1][vy];
            }

            return;
        }

        int mid = ly + (ry - ly) / 2;

        if (y <= mid)
        {
            updateY(vx, lx, rx,
                    vy * 2, ly, mid,
                    y, newValue);
        }
        else
        {
            updateY(vx, lx, rx,
                    vy * 2 + 1, mid + 1, ry,
                    y, newValue);
        }

        tree[vx][vy] =
            tree[vx][vy * 2] +
            tree[vx][vy * 2 + 1];
    }

    // Update the row tree
    void updateX(int vx, int lx, int rx,
                 int x, int y, long long newValue)
    {
        if (lx != rx)
        {
            int mid = lx + (rx - lx) / 2;

            if (x <= mid)
            {
                updateX(vx * 2, lx, mid,
                        x, y, newValue);
            }
            else
            {
                updateX(vx * 2 + 1, mid + 1, rx,
                        x, y, newValue);
            }
        }

        updateY(vx, lx, rx,
                1, 0, cols - 1,
                y, newValue);
    }

    // Query the column tree
    long long queryY(int vx,
                     int vy,
                     int ly, int ry,
                     int queryLeft,
                     int queryRight)
    {
        // No overlap
        if (ry < queryLeft || ly > queryRight)
        {
            return 0;
        }

        // Complete overlap
        if (queryLeft <= ly && ry <= queryRight)
        {
            return tree[vx][vy];
        }

        int mid = ly + (ry - ly) / 2;

        long long leftSum = queryY(
            vx, vy * 2, ly, mid,
            queryLeft, queryRight
        );

        long long rightSum = queryY(
            vx, vy * 2 + 1, mid + 1, ry,
            queryLeft, queryRight
        );

        return leftSum + rightSum;
    }

    // Query the row tree
    long long queryX(int vx,
                     int lx, int rx,
                     int queryTop, int queryBottom,
                     int queryLeft, int queryRight)
    {
        // No overlap
        if (rx < queryTop || lx > queryBottom)
        {
            return 0;
        }

        // Complete row overlap
        if (queryTop <= lx && rx <= queryBottom)
        {
            return queryY(
                vx, 1, 0, cols - 1,
                queryLeft, queryRight
            );
        }

        int mid = lx + (rx - lx) / 2;

        long long upperSum = queryX(
            vx * 2, lx, mid,
            queryTop, queryBottom,
            queryLeft, queryRight
        );

        long long lowerSum = queryX(
            vx * 2 + 1, mid + 1, rx,
            queryTop, queryBottom,
            queryLeft, queryRight
        );

        return upperSum + lowerSum;
    }

public:

    // Constructor
    SegmentTree2D(
        const vector<vector<long long>>& matrix,
        int n, int m)
    {
        rows = n;
        cols = m;

        tree.assign(
            4 * rows,
            vector<long long>(4 * cols, 0)
        );

        buildX(1, 0, rows - 1, matrix);
    }

    // Public point update
    void update(int x, int y, long long newValue)
    {
        updateX(
            1, 0, rows - 1,
            x, y, newValue
        );
    }

    // Public rectangle sum query
    long long query(int x1, int y1,
                    int x2, int y2)
    {
        return queryX(
            1, 0, rows - 1,
            x1, x2, y1, y2
        );
    }
};

int main()
{
    int n, m;

    cout << "Enter number of rows and columns: ";
    cin >> n >> m;

    if (n <= 0 || m <= 0)
    {
        cout << "Invalid matrix dimensions!" << endl;
        return 0;
    }

    vector<vector<long long>> matrix(
        n, vector<long long>(m)
    );

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> matrix[i][j];
        }
    }

    SegmentTree2D segTree(matrix, n, m);

    int q;

    cout << "Enter number of operations: ";
    cin >> q;

    if (q < 0)
    {
        cout << "Invalid number of operations!" << endl;
        return 0;
    }

    while (q--)
    {
        int type;

        cout << "\n1. Point Update";
        cout << "\n2. Rectangle Sum Query";
        cout << "\nEnter operation type: ";

        cin >> type;

        if (type == 1)
        {
            int x, y;
            long long value;

            cout << "Enter row, column and new value: ";
            cin >> x >> y >> value;

            if (x < 0 || x >= n ||
                y < 0 || y >= m)
            {
                cout << "Invalid position!" << endl;
                continue;
            }

            segTree.update(x, y, value);

            cout << "Cell updated successfully." << endl;
        }
        else if (type == 2)
        {
            int x1, y1, x2, y2;

            cout << "Enter rectangle boundaries "
                 << "(x1 y1 x2 y2): ";

            cin >> x1 >> y1 >> x2 >> y2;

            if (x1 < 0 || x2 >= n ||
                y1 < 0 || y2 >= m ||
                x1 > x2 || y1 > y2)
            {
                cout << "Invalid rectangle!" << endl;
                continue;
            }

            long long answer = segTree.query(
                x1, y1, x2, y2
            );

            cout << "Rectangle sum: "
                 << answer << endl;
        }
        else
        {
            cout << "Invalid operation type!" << endl;
        }
    }

    return 0;
}
