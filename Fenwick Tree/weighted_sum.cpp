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

    long long rangeQuery(int left, int right) {
        return query(right) - query(left - 1);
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
    FenwickTree bit1(n), bit2(n);

    cout << "Enter array elements:\n";

    for (int i = 1; i <= n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input.\n";
            return 0;
        }

        bit1.update(i, arr[i]);
        bit2.update(i, arr[i] * i);
    }

    int q;

    cout << "Enter number of queries: ";
    if (!(cin >> q) || q < 0 || q > 200000) {
        cout << "Invalid query count.\n";
        return 0;
    }

    cout << "Enter each query as left right:\n";

    for (int i = 0; i < q; i++) {
        int left, right;

        if (!(cin >> left >> right) ||
            left < 1 || right > n || left > right) {
            cout << "Invalid query.\n";
            return 0;
        }

        long long sum = bit1.rangeQuery(left, right);
        long long weighted = bit2.rangeQuery(left, right);

        long long answer = weighted - (left - 1) * sum;

        cout << "Query " << i + 1
             << ": " << answer << '\n';
    }

    return 0;
}