#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long MOD = 1000000007LL;

struct Node {
    int length;
    long long count;
};

struct FenwickTree {
    int n;
    vector<Node> tree;

    FenwickTree(int size) {
        n = size;
        tree.assign(n + 1, {0, 0});
    }

    Node merge(Node a, Node b) {
        if (a.length > b.length) return a;
        if (b.length > a.length) return b;

        if (a.length == 0) return {0, 0};

        return {a.length, (a.count + b.count) % MOD};
    }

    void update(int index, Node value) {
        while (index <= n) {
            tree[index] = merge(tree[index], value);
            index += index & -index;
        }
    }

    Node query(int index) {
        Node result = {0, 0};

        while (index > 0) {
            result = merge(result, tree[index]);
            index -= index & -index;
        }

        return result;
    }
};

int main() {
    int n;

    cout << "Enter array size: ";
    if (!(cin >> n) || n <= 0 || n > 200000) {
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

    FenwickTree bit((int)compressed.size());

    for (int i = 0; i < n; i++) {
        int rank = lower_bound(
            compressed.begin(), compressed.end(), arr[i]
        ) - compressed.begin() + 1;

        Node previous = bit.query(rank - 1);

        Node current;

        if (previous.length == 0) {
            current = {1, 1};
        } else {
            current = {
                previous.length + 1,
                previous.count
            };
        }

        bit.update(rank, current);
    }

    Node answer = bit.query((int)compressed.size());

    cout << "\nLength of Longest Increasing Subsequence: "
         << answer.length << '\n';

    cout << "Number of Longest Increasing Subsequences: "
         << answer.count << '\n';

    return 0;
}