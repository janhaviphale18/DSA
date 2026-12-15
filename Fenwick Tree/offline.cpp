#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Query {
    int left, right, index;
    long long k;
};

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
    if (!(cin >> n) || n <= 0 || n > 100000) {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<long long> arr(n + 1);

    cout << "Enter array elements:\n";
    for (int i = 1; i <= n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input.\n";
            return 0;
        }
    }

    int q;

    cout << "Enter number of queries: ";
    if (!(cin >> q) || q < 0 || q > 100000) {
        cout << "Invalid query count.\n";
        return 0;
    }

    vector<Query> queries(q);

    cout << "Enter each query as left right k:\n";
    for (int i = 0; i < q; i++) {
        cin >> queries[i].left >> queries[i].right >> queries[i].k;

        if (!cin || queries[i].left < 1 ||
            queries[i].right > n ||
            queries[i].left > queries[i].right) {
            cout << "Invalid query.\n";
            return 0;
        }

        queries[i].index = i;
    }

    vector<long long> values;
    for (int i = 1; i <= n; i++) {
        values.push_back(arr[i]);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        return a.k < b.k;
    });

    vector<int> order(n);
    for (int i = 0; i < n; i++) {
        order[i] = i + 1;
    }

    sort(order.begin(), order.end(), [&](int a, int b) {
        return arr[a] < arr[b];
    });

    FenwickTree bit(n);
    vector<long long> answers(q);

    int pointer = 0;

    for (const Query& query : queries) {
        while (pointer < n && arr[order[pointer]] <= query.k) {
            bit.update(order[pointer], 1);
            pointer++;
        }

        answers[query.index] =
            bit.rangeQuery(query.left, query.right);
    }

    cout << "\nNumber of elements less than or equal to k:\n";

    for (int i = 0; i < q; i++) {
        cout << "Query " << i + 1 << ": " << answers[i] << '\n';
    }

    return 0;
}