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
    long long k;

    cout << "Enter array size: ";
    if (!(cin >> n) || n <= 0 || n > 200000) {
        cout << "Invalid array size.\n";
        return 0;
    }

    cout << "Enter maximum allowed subarray sum: ";
    if (!(cin >> k)) {
        cout << "Invalid input.\n";
        return 0;
    }

    vector<long long> prefix(n + 1, 0);

    cout << "Enter array elements:\n";

    for (int i = 1; i <= n; i++) {
        long long value;

        if (!(cin >> value)) {
            cout << "Invalid input.\n";
            return 0;
        }

        prefix[i] = prefix[i - 1] + value;
    }

    vector<long long> coordinates = prefix;

    sort(coordinates.begin(), coordinates.end());

    coordinates.erase(
        unique(coordinates.begin(), coordinates.end()),
        coordinates.end()
    );

    FenwickTree bit((int)coordinates.size());

    long long answer = 0;

    int firstRank = lower_bound(
        coordinates.begin(), coordinates.end(), prefix[0]
    ) - coordinates.begin() + 1;

    bit.update(firstRank, 1);

    for (int i = 1; i <= n; i++) {
        long long threshold = prefix[i] - k;

        int position = lower_bound(
            coordinates.begin(), coordinates.end(), threshold
        ) - coordinates.begin();

        long long previousPrefixes = i;
        long long smallerPrefixes = bit.query(position);

        answer += previousPrefixes - smallerPrefixes;

        int rank = lower_bound(
            coordinates.begin(), coordinates.end(), prefix[i]
        ) - coordinates.begin() + 1;

        bit.update(rank, 1);
    }

    cout << "\nNumber of subarrays with sum <= "
         << k << ": " << answer << '\n';

    return 0;
}