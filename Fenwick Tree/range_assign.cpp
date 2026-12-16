#include <iostream>
#include <vector>
using namespace std;

struct FenwickTree {
    int n;
    vector<long long> tree;

    FenwickTree(int size) {
        n = size;
        tree.assign(n + 1, 0);
    }

    void update(int index, long long value) {
        while (index <= n) {
            tree[index] += value;
            index += index & -index;
        }
    }

    long long query(int index) {
        long long sum = 0;

        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }

        return sum;
    }
};

int main() {
    int n;

    cout << "Enter array size: ";
    if (!(cin >> n) || n <= 0 || n > 200000) {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<long long> arr(n + 1);
    FenwickTree bit(n);

    cout << "Enter array elements:\n";

    for (int i = 1; i <= n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input.\n";
            return 0;
        }

        bit.update(i, arr[i] - arr[i - 1]);
    }

    int q;

    cout << "Enter number of operations: ";
    if (!(cin >> q) || q < 0 || q > 200000) {
        cout << "Invalid operation count.\n";
        return 0;
    }

    cout << "1 left right value - Assign value to a range\n";
    cout << "2 index - Get value at an index\n";

    while (q--) {
        int type;

        if (!(cin >> type)) {
            cout << "Invalid input.\n";
            return 0;
        }

        if (type == 1) {
            int left, right;
            long long value;

            if (!(cin >> left >> right >> value) ||
                left < 1 || right > n || left > right) {
                cout << "Invalid range.\n";
                return 0;
            }

            long long leftDifference = value - arr[left - 1];
            long long rightDifference = arr[right] - value;

            bit.update(left, leftDifference);

            if (right < n) {
                bit.update(right + 1, rightDifference);
            }

            for (int i = left; i <= right; i++) {
                arr[i] = value;
            }

            cout << "Range assigned successfully.\n";
        }
        else if (type == 2) {
            int index;

            if (!(cin >> index) || index < 1 || index > n) {
                cout << "Invalid index.\n";
                return 0;
            }

            cout << "Value at index " << index
                 << ": " << bit.query(index) << '\n';
        }
        else {
            cout << "Invalid operation type.\n";
            return 0;
        }
    }

    return 0;
}