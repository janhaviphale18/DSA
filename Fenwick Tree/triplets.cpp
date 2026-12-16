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
    if (!(cin >> n) || n < 3 || n > 200000) {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<long long> arr(n);
    vector<long long> compressed;

    cout << "Enter array elements:\n";
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input.\n";
            return 0;
        }

        compressed.push_back(arr[i]);
    }

    sort(compressed.begin(), compressed.end());
    compressed.erase(
        unique(compressed.begin(), compressed.end()),
        compressed.end()
    );

    int m = (int)compressed.size();

    vector<long long> leftSmaller(n);
    vector<long long> rightGreater(n);

    FenwickTree leftBit(m);

    for (int i = 0; i < n; i++) {
        int rank = lower_bound(
            compressed.begin(), compressed.end(), arr[i]
        ) - compressed.begin() + 1;

        leftSmaller[i] = leftBit.query(rank - 1);
        leftBit.update(rank, 1);
    }

    FenwickTree rightBit(m);

    for (int i = n - 1; i >= 0; i--) {
        int rank = lower_bound(
            compressed.begin(), compressed.end(), arr[i]
        ) - compressed.begin() + 1;

        long long elementsRight = n - 1 - i;
        long long smallerOrEqual = rightBit.query(rank);

        rightGreater[i] = elementsRight - smallerOrEqual;
        rightBit.update(rank, 1);
    }

    long long answer = 0;

    for (int i = 0; i < n; i++) {
        answer += leftSmaller[i] * rightGreater[i];
    }

    cout << "\nNumber of Increasing Triplets: " << answer << '\n';

    return 0;
}