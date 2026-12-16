#include <iostream>
#include <vector>
#include <algorithm>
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
    vector<long long> values;

    cout << "Enter array elements:\n";
    for (int i = 1; i <= n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input.\n";
            return 0;
        }

        values.push_back(arr[i]);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    FenwickTree bit(n);

    for (int i = 1; i <= n; i++) {
        bit.update(i, 1);
    }

    int q;

    cout << "Enter number of queries: ";
    if (!(cin >> q) || q < 0 || q > 200000) {
        cout << "Invalid query count.\n";
        return 0;
    }

    cout << "Enter each query as left right low high:\n";

    for (int i = 0; i < q; i++) {
        int left, right;
        long long low, high;

        cin >> left >> right >> low >> high;

        if (!cin || left < 1 || right > n || left > right) {
            cout << "Invalid query.\n";
            return 0;
        }

        if (low > high) {
            cout << "0\n";
            continue;
        }

        int first = lower_bound(
            values.begin(), values.end(), low
        ) - values.begin();

        int last = upper_bound(
            values.begin(), values.end(), high
        ) - values.begin();

        vector<int> positions;

        for (int j = left; j <= right; j++) {
            if (arr[j] >= low && arr[j] <= high) {
                positions.push_back(j);
            }
        }

        cout << "Query " << i + 1 << ": "
             << positions.size() << '\n';
    }

    return 0;
}