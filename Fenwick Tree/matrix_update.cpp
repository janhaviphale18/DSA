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

    cout << "Enter rows and columns: ";

    if (!(cin >> rows >> cols) ||
        rows <= 0 || cols <= 0 ||
        rows >= MAX_SIZE || cols >= MAX_SIZE)
    {
        cout << "Invalid matrix dimensions.\n";
        return 1;
    }

    FenwickTree2D bit;
    bit.initialize(rows, cols);

    long long matrix[MAX_SIZE][MAX_SIZE] = {};

    cout << "Enter matrix elements:\n";

    for (int i = 1; i <= rows; i++)
    {
        for (int j = 1; j <= cols; j++)
        {
            if (!(cin >> matrix[i][j]))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            bit.update(i, j, matrix[i][j]);
        }
    }

    int operations;

    cout << "Enter number of operations: ";

    if (!(cin >> operations) || operations < 0 || operations > 100000)
    {
        cout << "Invalid number of operations.\n";
        return 1;
    }

    for (int i = 0; i < operations; i++)
    {
        int choice;

        cout << "\n1. Point Addition\n";
        cout << "2. Point Assignment\n";
        cout << "3. Display Matrix\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input.\n";
            return 1;
        }

        if (choice == 1 || choice == 2)
        {
            int row, col;
            long long value;

            cout << "Enter row and column: ";

            if (!(cin >> row >> col))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            cout << "Enter value: ";

            if (!(cin >> value))
            {
                cout << "Invalid input.\n";
                return 1;
            }

            if (row < 1 || row > rows ||
                col < 1 || col > cols)
            {
                cout << "Invalid position.\n";
                continue;
            }

            long long difference;

            if (choice == 1)
            {
                difference = value;
                matrix[row][col] += value;
            }
            else
            {
                difference = value - matrix[row][col];
                matrix[row][col] = value;
            }

            bit.update(row, col, difference);

            cout << "Matrix updated successfully.\n";
        }
        else if (choice == 3)
        {
            cout << "\nUpdated Matrix:\n";

            for (int r = 1; r <= rows; r++)
            {
                for (int c = 1; c <= cols; c++)
                {
                    cout << matrix[r][c] << " ";
                }

                cout << "\n";
            }
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    cout << "\nFinal Matrix:\n";

    for (int i = 1; i <= rows; i++)
    {
        for (int j = 1; j <= cols; j++)
        {
            cout << matrix[i][j] << " ";
        }

        cout << "\n";
    }

    cout << "\nFinal 2D Prefix Sum:\n";

    cout << bit.query(rows, cols) << "\n";

    return 0;
}