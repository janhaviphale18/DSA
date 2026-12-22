#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int length, index;
};

struct BIT {
    int n;
    vector<Node> tree;

    BIT(int n) : n(n), tree(n + 1, {0, 0}) {}

    Node merge(Node a, Node b) {
        if (a.length != b.length)
            return a.length > b.length ? a : b;
        if (a.index == 0) return b;
        if (b.index == 0) return a;
        return a.index < b.index ? a : b;
    }

    void update(int i, Node value) {
        for (; i <= n; i += i & -i)
            tree[i] = merge(tree[i], value);
    }

    Node query(int i) {
        Node result = {0, 0};
        for (; i > 0; i -= i & -i)
            result = merge(result, tree[i]);
        return result;
    }
};

int main() {
    int n;
    cin >> n;

    if (!cin || n <= 0 || n > 200000) return 0;

    vector<long long> a(n + 1), values;
    vector<int> parent(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        values.push_back(a[i]);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    BIT bit((int)values.size());

    int bestIndex = 0;

    for (int i = 1; i <= n; i++) {
        int rank = lower_bound(values.begin(), values.end(), a[i])
                   - values.begin() + 1;

        Node previous = bit.query(rank - 1);
        parent[i] = previous.index;

        Node current = {previous.length + 1, i};
        bit.update(rank, current);

        if (bestIndex == 0 ||
            current.length > bit.query((int)values.size()).length) {
            bestIndex = i;
        }
    }

    vector<long long> answer;

    while (bestIndex != 0) {
        answer.push_back(a[bestIndex]);
        bestIndex = parent[bestIndex];
    }

    reverse(answer.begin(), answer.end());

    cout << "LIS length: " << answer.size() << '\n';
    cout << "One longest increasing subsequence:\n";

    for (long long x : answer)
        cout << x << " ";

    cout << '\n';
    return 0;
}
