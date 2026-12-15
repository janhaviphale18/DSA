#include <iostream>
using namespace std;

const int MAX_SIZE = 505;

struct FenwickTree2D
{
    int rows, cols;
    long long tree[MAX_SIZE][MAX_SIZE];

    void initialize(int r, int c)
    {
        rows = r;
        cols = c;

        for (int i = 0; i <= rows; i++)
        {
            for (int j = 0; j <= cols; j++)
            {
                tree[i][j] = 0;
            }
        }
    }

    void update(int row, int col, long long value)
    {
        if (row < 1 || row > rows || col < 1 || col > cols)
            return;

        for (int i = row; i <= rows; i += i & (-i))
        {
            for (int j = col; j <= cols; j += j & (-j))
            {
                tree[i][j] += value;
            }
        }
    }

    long long query(int row, int col)
    {
        long long sum = 0;

        for (int i = row; i > 0; i -= i & (-i))
        {
            for (int j = col; j > 0; j -= j & (-j))
            {
                sum += tree[i][j];
            }
        }

        return sum;
    }

    long long rectangleSum(int r1, int c1, int r2, int c2)
    {
        return query(r2, c2)
             - query(r1 - 1, c2)
             - query(r2, c1 - 1)
             + query(r1 - 1, c1 - 1);
    }
};

int main()
{
    int rows, cols;

    cout << "Enter number of rows and columns: ";

    if (!(cin >> rows >> cols) ||
        rows <= 0 || cols <= 0 ||
        rows >= MAX_SIZE || cols >= MAX_SIZE)
    {
        cout << "Invalid matrix dimensions.\n";
        return 1;
    }

    FenwickTree2D bit;
    bit.initialize(rows, cols);

    cout << "Enter matrix elements:\n";

    for (int i = 1; i <= rows; i++)
    {
        for (int j = 1; j <= cols; j++)
        {
            long long value;

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            bit.update(i, j, value);
        }
    }

    int operations;

    cout << "\nEnter number of operations: ";

    if (!(cin >> operations) || operations < 0 || operations > 100000)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++)
    {
        int choice;

        cout << "\n1. Point Update\n";
        cout << "2. Prefix Sum Query\n";
        cout << "3. Rectangle Sum Query\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1)
        {
            int row, col;
            long long value;

            cout << "Enter row and column: ";

            if (!(cin >> row >> col))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            cout << "Enter value to add: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (row < 1 || row > rows || col < 1 || col > cols)
            {
                cout << "Invalid position.\n";
                continue;
            }

            bit.update(row, col, value);

            cout << "Point updated successfully.\n";
        }
        else if (choice == 2)
        {
            int row, col;

            cout << "Enter ending row and column: ";

            if (!(cin >> row >> col))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (row < 0 || row > rows || col < 0 || col > cols)
            {
                cout << "Invalid query boundaries.\n";
                continue;
            }

            cout << "2D Prefix Sum = "
                 << bit.query(row, col) << "\n";
        }
        else if (choice == 3)
        {
            int r1, c1, r2, c2;

            cout << "Enter top-left row and column: ";

            if (!(cin >> r1 >> c1))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            cout << "Enter bottom-right row and column: ";

            if (!(cin >> r2 >> c2))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (r1 < 1 || c1 < 1 ||
                r2 > rows || c2 > cols ||
                r1 > r2 || c1 > c2)
            {
                cout << "Invalid rectangle boundaries.\n";
                continue;
            }

            cout << "Rectangle Sum = "
                 << bit.rectangleSum(r1, c1, r2, c2) << "\n";
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}